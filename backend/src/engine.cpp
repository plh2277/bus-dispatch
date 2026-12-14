#include "engine.hpp"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <ctime>
#include <iomanip>
#include <limits>
#include <sstream>
#include <unordered_set>

namespace bus {
namespace {
std::string jsonEscape(const std::string& s) {
    std::ostringstream o;
    for (unsigned char c : s) {
        switch (c) { case '"': o << "\\\""; break; case '\\': o << "\\\\"; break; case '\n': o << "\\n"; break; case '\r': o << "\\r"; break; case '\t': o << "\\t"; break;
            default: if (c < 0x20) { o << "\\u" << std::hex << std::setw(4) << std::setfill('0') << static_cast<int>(c) << std::dec; } else o << static_cast<char>(c); }
    }
    return o.str();
}
std::vector<std::string> splitCsvLine(const std::string& line) {
    std::vector<std::string> out; std::string cur; bool quoted = false;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') { if (quoted && i + 1 < line.size() && line[i + 1] == '"') { cur.push_back('"'); ++i; } else quoted = !quoted; }
        else if (c == ',' && !quoted) { out.push_back(cur); cur.clear(); }
        else cur.push_back(c);
    }
    out.push_back(cur); return out;
}
std::string trim(std::string s) {
    auto notSpace = [](unsigned char c) { return !std::isspace(c); };
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), notSpace));
    s.erase(std::find_if(s.rbegin(), s.rend(), notSpace).base(), s.end()); return s;
}
int departureSeconds(const std::string& time) {
    const auto pos = time.size() - 5;
    return std::stoi(time.substr(pos, 2)) * 3600 + std::stoi(time.substr(pos + 3, 2)) * 60;
}
std::uint64_t simClockTimeOfDaySeconds(std::uint64_t elapsed) {
    return (18000ULL + elapsed) % 86400ULL;
}
std::string simulationClockTime(std::uint64_t elapsed) {
    const auto total = 18000 + elapsed;
    std::ostringstream o;
    o << "Ngày " << total / 86400 + 1 << " · " << std::setfill('0')
      << std::setw(2) << total / 3600 % 24 << ":"
      << std::setw(2) << total / 60 % 60 << ":" << std::setw(2) << total % 60;
    return o.str();
}
struct QueueBefore {
    bool operator()(const QueueEntry& a, const QueueEntry& b) const {
        int pa = std::max(1, a.basePriority - a.boost), pb = std::max(1, b.basePriority - b.boost);
        return pa != pb ? pa < pb : a.registrationSeq < b.registrationSeq;
    }
};
}

Engine::Engine(std::uint32_t seed) : rng_(seed ? seed : std::random_device{}()) {}
Route* Engine::routeById(const std::string& id) { auto p = routeIndex_.get(id); return p && *p < routes_.size() ? &routes_[*p] : nullptr; }
const Route* Engine::routeById(const std::string& id) const { auto p = routeIndex_.get(id); return p && *p < routes_.size() ? &routes_[*p] : nullptr; }
Bus* Engine::busById(const std::string& id) { auto p = busIndex_.get(id); return p && *p < buses_.size() ? &buses_[*p] : nullptr; }
const Bus* Engine::busById(const std::string& id) const { auto p = busIndex_.get(id); return p && *p < buses_.size() ? &buses_[*p] : nullptr; }
Trip* Engine::tripById(const std::string& id) { auto p = tripIndex_.get(id); return p && *p < trips_.size() ? &trips_[*p] : nullptr; }
const Trip* Engine::tripById(const std::string& id) const { auto p = tripIndex_.get(id); return p && *p < trips_.size() ? &trips_[*p] : nullptr; }
Person* Engine::personById(const std::string& id) { auto p = personIndex_.get(id); return p && *p < people_.size() ? &people_[*p] : nullptr; }
const Person* Engine::personById(const std::string& id) const { auto p = personIndex_.get(id); return p && *p < people_.size() ? &people_[*p] : nullptr; }
void Engine::rebuildIndices() {
    tripIndex_.clear(); busIndex_.clear(); routeIndex_.clear(); personIndex_.clear();
    for (std::size_t i = 0; i < trips_.size(); ++i) tripIndex_.put(trips_[i].id, i);
    for (std::size_t i = 0; i < buses_.size(); ++i) busIndex_.put(buses_[i].id, i);
    for (std::size_t i = 0; i < routes_.size(); ++i) routeIndex_.put(routes_[i].id, i);
    for (std::size_t i = 0; i < people_.size(); ++i) personIndex_.put(people_[i].id, i);
}
void Engine::recordEvent(const std::string& type, const std::string& message,
                         const std::string& tripId, const std::string& busId,
                         const std::string& routeId, const std::string& stationId,
                         const std::string& status) {
    simEvents_.push_back({++logSeq_, simulationClockTime(simElapsedSeconds_), type, tripId, busId, routeId, stationId, message, status});
    if (simEvents_.size() > 300) {
        simEvents_.erase(simEvents_.begin(), simEvents_.begin() + static_cast<std::ptrdiff_t>(simEvents_.size() - 300));
    }
}
void Engine::setAutoRun(bool enabled) {
    if (autoRun_ == enabled) return;
    autoRun_ = enabled;
    recordEvent("AUTORUN_CHANGED",
                enabled ? "Đã bật chế độ tự động chạy mô phỏng." : "Đã tắt chế độ tự động chạy; giữ nguyên trạng thái hiện tại.",
                "", "", "", "", enabled ? "ON" : "OFF");
}
// Tinh muc uu tien co so cua hanh khach (1 = cao nhat, 4 = thap nhat):
// Giang vien/Can bo (1) > SV khuyet tat (2) > SV nam cuoi (3) > SV khac (4).
// Neu mot nguoi thuoc nhieu nhom (vd vua khuyet tat vua nam cuoi), lay bac cao hon.
// Do phuc tap: O(1).
int Engine::priorityFor(const Person& p) const {
    if (p.type == PersonType::FacultyStaff) return 1;
    if (p.type == PersonType::DisabledStudent || p.disabled) return 2;
    if (p.type == PersonType::FinalYearStudent || p.finalYear) return 3;
    return 4;
}

bool Engine::addStation(const Station& s, std::string* error) {
    if (s.id.empty() || s.name.empty()) { if (error) *error = "Mã và tên trạm không được để trống."; return false; }
    if (stations_.count(s.id)) { if (error) *error = "Mã trạm đã tồn tại."; return false; }
    stations_.emplace(s.id, s); return true;
}
bool Engine::addRoute(const std::string& id, const std::string& name, const std::vector<Stop>& stops, std::string* error) {
    if (id.empty() || name.empty() || stops.size() < 2) { if (error) *error = "Tuyến phải có mã, tên và ít nhất 2 trạm."; return false; }
    if (routeById(id)) { if (error) *error = "Mã tuyến đã tồn tại."; return false; }
    std::unordered_set<std::string> seen;
    Route route; route.id=id; route.name=name;
    for (const auto& stop : stops) {
        if (!stations_.count(stop.stationId) || stop.minutesToNext <= 0 || !seen.insert(stop.stationId).second) {
            if (error) *error = "Trạm không tồn tại, thời gian không hợp lệ hoặc trạm bị lặp trong tuyến.";
            return false;
        }
        Stop normalized = stop;
        if (normalized.secondsToNext <= 0) normalized.secondsToNext = normalized.minutesToNext * 60;
        route.stops.pushBack(normalized);
    }
    routes_.push_back(std::move(route)); routeIndex_.put(id, routes_.size() - 1); return true;
}

bool Engine::migrateLegacyDemoRoutes(std::string* error) {
    const std::vector<std::pair<std::string,std::vector<std::string>>> legacy={
        {"C01",{"A","B","C","D","E","F","G","H","I","J","L"}},
        {"C02",{"B","C","D","K","L"}},
        {"C03",{"C","D","E","K"}},
        {"C04",{"K","E","F","G"}},
        {"C05",{"L","K","G","H","I","J"}},
        {"C06",{"A","L","J","I"}},
        {"C07",{"B","K","G","H","L"}}
    };
    // Also recognize the immediately previous shortened V7 route layout so
    // existing SQLite installations receive the better-balanced route graph.
    const std::vector<std::pair<std::string,std::vector<std::string>>> previous={
        {"C01",{"A","B","C","D","K","L"}},
        {"C02",{"B","C","D","K"}},
        {"C03",{"B","C","D","E","K"}},
        {"C04",{"K","E","F","G"}},
        {"C05",{"L","K","G","H"}},
        {"C06",{"A","B","K","L"}},
        {"C07",{"B","A","L","J","I","H","G","K"}}
    };
    auto matchesLayout=[&](const auto& definitions){
        if(routes_.size()!=definitions.size())return false;
        for(const auto& expected:definitions){
            const Route* route=routeById(expected.first);
            if(!route||route->stops.size()!=expected.second.size())return false;
            for(std::size_t i=0;i<expected.second.size();++i)
                if(route->stops.at(i).stationId!=expected.second[i])return false;
        }
        return true;
    };
    if(!matchesLayout(legacy)&&!matchesLayout(previous))return false;

    struct TripPosition {
        std::string id,currentStation,startStation;
        std::vector<std::pair<std::string,int>> delays;
    };
    std::vector<TripPosition> positions;
    positions.reserve(trips_.size());
    for(const auto& trip:trips_){
        const Route* oldRoute=routeById(trip.routeId);
        if(!oldRoute||oldRoute->stops.empty()){
            if(error)*error="Không thể nâng cấp tuyến vì có chuyến tham chiếu tuyến không hợp lệ.";
            return false;
        }
        TripPosition position;position.id=trip.id;
        position.currentStation=oldRoute->stops.at(std::min(trip.currentIndex,oldRoute->stops.size()-1)).stationId;
        position.startStation=oldRoute->stops.at(std::min(trip.startIndex,oldRoute->stops.size()-1)).stationId;
        for(std::size_t i=0;i<oldRoute->stops.size();++i){
            const int delay=i<trip.delayByStop.size()?trip.delayByStop[i]:0;
            position.delays.push_back({oldRoute->stops.at(i).stationId,delay});
        }
        positions.push_back(std::move(position));
    }

    const std::vector<std::pair<std::string,std::vector<std::string>>> revised={
        {"C01",{"A","B","K","L"}},
        {"C02",{"B","C","D","K"}},
        {"C03",{"C","D","E","K"}},
        {"C04",{"K","E","F","G"}},
        {"C05",{"L","K","G","H"}},
        {"C06",{"A","L","J","I"}},
        {"C07",{"J","I","H","L"}}
    };
    std::vector<Route> replacement;
    replacement.reserve(revised.size());
    for(const auto& definition:revised){
        Route route;route.id=definition.first;
        static const std::vector<std::string> names={
            "Vòng Tây - Trung tâm","Vòng Bắc","Vòng Đông Bắc","Vòng Đông Nam",
            "Vòng Nam - Trung tâm","Vòng Tây Nam","Vòng Tây - Nam"
        };
        const auto nameIndex=static_cast<std::size_t>(std::distance(revised.begin(),std::find_if(revised.begin(),revised.end(),[&](const auto& item){return item.first==definition.first;})));
        route.name=names[nameIndex];
        for(std::size_t i=0;i<definition.second.size();++i){
            if(!stations_.count(definition.second[i])){if(error)*error="Không tìm thấy trạm khi nâng cấp tuyến: "+definition.second[i];return false;}
            route.stops.pushBack({definition.second[i],1,6+static_cast<int>(i%4)*2});
        }
        replacement.push_back(std::move(route));
    }
    routes_=std::move(replacement);
    rebuildIndices();

    const std::map<std::string,std::string> preferredByBus={
        {"CX01","C01"},{"CX02","C04"},{"CX03","C02"},{"CX04","C02"},
        {"CX05","C03"},{"CX06","C03"},{"CX07","C05"},{"CX08","C07"},
        {"CX09","C06"},{"CX10","C01"}
    };
    std::map<std::string,std::size_t> routeLoad;
    for(auto& trip:trips_){
        auto position=std::find_if(positions.begin(),positions.end(),[&](const TripPosition& item){return item.id==trip.id;});
        if(position==positions.end())continue;
        std::string selected;
        auto preferred=preferredByBus.find(trip.busId);
        if(preferred!=preferredByBus.end()){
            const Route* route=routeById(preferred->second);
            if(route&&route->stops.indexOf([&](const Stop& stop){return stop.stationId==position->currentStation;})>=0)
                selected=preferred->second;
        }
        if(selected.empty()){
            std::size_t bestLoad=std::numeric_limits<std::size_t>::max();
            for(const auto& route:routes_){
                if(route.stops.indexOf([&](const Stop& stop){return stop.stationId==position->currentStation;})<0)continue;
                const std::size_t load=routeLoad[route.id];
                if(load<bestLoad){bestLoad=load;selected=route.id;}
            }
        }
        Route* nextRoute=routeById(selected);
        if(!nextRoute){if(error)*error="Không tìm được tuyến mới phù hợp với vị trí hiện tại của xe "+trip.busId;return false;}
        trip.routeId=selected;
        const int currentIndex=nextRoute->stops.indexOf([&](const Stop& stop){return stop.stationId==position->currentStation;});
        const int startIndex=nextRoute->stops.indexOf([&](const Stop& stop){return stop.stationId==position->startStation;});
        trip.currentIndex=static_cast<std::size_t>(currentIndex);
        trip.startIndex=static_cast<std::size_t>(startIndex>=0?startIndex:currentIndex);
        trip.delayByStop.assign(nextRoute->stops.size(),0);
        for(std::size_t i=0;i<nextRoute->stops.size();++i){
            auto delay=std::find_if(position->delays.begin(),position->delays.end(),[&](const auto& item){return item.first==nextRoute->stops.at(i).stationId;});
            if(delay!=position->delays.end())trip.delayByStop[i]=delay->second;
        }
        ++routeLoad[selected];
    }

    // Keep every onboard passenger assigned to a future stop on the migrated route.
    for(auto& passenger:onboard_){
        const Trip* trip=tripById(passenger.tripId);
        const Route* route=trip?routeById(trip->routeId):nullptr;
        if(!trip||!route||route->stops.empty())continue;
        const int destination=route->stops.indexOf([&](const Stop& stop){return stop.stationId==passenger.destinationStationId;});
        const int count=static_cast<int>(route->stops.size());
        const int offset=destination<0?-1:(destination-static_cast<int>(trip->currentIndex)+count)%count;
        if(offset<=0)passenger.destinationStationId=route->stops.at((trip->currentIndex+1)%route->stops.size()).stationId;
    }
    for(auto& entry:waiting_){entry.assignedTripId.clear();}
    assignUnassignedWaiting();
    return true;
}
bool Engine::addBus(const Bus& b, std::string* error) {
    if (b.id.empty() || b.plate.empty() || b.capacity <= 0) { if (error) *error = "Thông tin xe không hợp lệ."; return false; }
    if (busById(b.id)) { if (error) *error = "Mã xe đã tồn tại."; return false; }
    Bus copy = b;
    if (copy.replacementPlates.empty()) copy.replacementPlates.push_back(copy.plate);
    if (std::find(copy.replacementPlates.begin(), copy.replacementPlates.end(), copy.plate) == copy.replacementPlates.end()) {
        copy.replacementPlates.insert(copy.replacementPlates.begin(), copy.plate);
        copy.plateCursor = 0;
    }
    if (copy.plateCursor >= copy.replacementPlates.size()) copy.plateCursor = 0;
    buses_.push_back(std::move(copy)); busIndex_.put(b.id, buses_.size()-1); return true;
}
const std::string& Engine::defaultSchoolCode() {
    static const std::string code = "DHQG-HCM";
    return code;
}
bool Engine::validSchoolCode(const std::string& value) {
    // The current demo models one institution: Đại học Quốc gia TP.HCM.
    // Keep this as a central validation point when additional school networks are added.
    return value == defaultSchoolCode();
}
bool Engine::validTime(const std::string& value) {
    auto digits = [](const std::string& s, std::size_t a, std::size_t n) { if (a+n>s.size()) return false; for (std::size_t i=a;i<a+n;++i) if (!std::isdigit(static_cast<unsigned char>(s[i]))) return false; return true; };
    std::size_t pos = value.size() == 5 ? 0 : (value.size() == 16 ? 11 : 99);
    if (pos == 99) return false;
    if (pos == 11 && (value[4] != '-' || value[7] != '-' || value[10] != ' ' || !digits(value,0,4) || !digits(value,5,2) || !digits(value,8,2))) return false;
    if (value[pos+2] != ':' || !digits(value,pos,2) || !digits(value,pos+3,2)) return false;
    int hh = std::stoi(value.substr(pos,2)), mm = std::stoi(value.substr(pos+3,2));
    if (hh > 23 || mm > 59) return false;
    if (pos == 11) { int month=std::stoi(value.substr(5,2)), day=std::stoi(value.substr(8,2)); if (month<1||month>12||day<1||day>31) return false; }
    return true;
}
std::string Engine::defaultEndTime(const std::string& departureTime) {
    if (!validTime(departureTime)) return "21:00";
    const int depMin = departureSeconds(departureTime) / 60;
    if (depMin < 21 * 60) return "21:00";
    const int endMin = std::min(23 * 60 + 59, depMin + 60);
    std::ostringstream o;
    o << std::setfill('0') << std::setw(2) << (endMin / 60) << ":" << std::setw(2) << (endMin % 60);
    return o.str();
}
bool Engine::addTrip(const Trip& t, std::string* error) {
    if (t.id.empty() || tripById(t.id)) { if (error) *error = "Mã chuyến trống hoặc đã tồn tại."; return false; }
    const Bus* b=busById(t.busId); const Route* r=routeById(t.routeId);
    if (!b || !r) { if (error) *error = "Xe hoặc tuyến không tồn tại."; return false; }
    if (!validTime(t.departureTime)) { if (error) *error = "Giờ khởi hành hoặc số ghế trống không hợp lệ."; return false; }
    const std::string resolvedEnd = t.endTime.empty() ? defaultEndTime(t.departureTime) : t.endTime;
    if (!validTime(resolvedEnd) || departureSeconds(resolvedEnd) <= departureSeconds(t.departureTime)) {
        if (error) *error = "Giờ kết thúc không hợp lệ hoặc phải sau giờ khởi hành.";
        return false;
    }
    for (const auto& existing : trips_) {
        if (existing.busId == t.busId || (existing.pendingAction == PendingAction::Update && existing.pendingBusId == t.busId)) {
            if(error)*error="Xe "+t.busId+" đã được phân công chuyến "+existing.id+".";
            return false;
        }
    }
    // Chuan hoa ghe trong bang suc chua thuc te khi chuyen moi chua co hanh khach,
    // giu bat bien (onboard + freeSeats == bus.capacity) va chan "khach ao" (khoa boi TC73).
    // Khi nhap CSV, cot free_seats da duoc kiem duyet nam trong [0, bus.capacity].
    Trip copy=t; copy.freeSeats=b->capacity; copy.endTime=resolvedEnd;
    copy.pendingAction=PendingAction::None;
    copy.pendingBusId.clear(); copy.pendingRouteId.clear(); copy.pendingDepartureTime.clear(); copy.pendingEndTime.clear();
    if (copy.schoolCode.empty()) copy.schoolCode=defaultSchoolCode();
    if (!validSchoolCode(copy.schoolCode)) { if (error) *error = "Mã trường không tồn tại: " + copy.schoolCode; return false; }
    copy.currentIndex=std::min(copy.currentIndex, r->stops.size()-1); copy.startIndex=copy.currentIndex;
    if (copy.delayByStop.size()!=r->stops.size()) copy.delayByStop.resize(r->stops.size(),0);
    trips_.push_back(std::move(copy)); tripIndex_.put(t.id,trips_.size()-1); assignUnassignedWaiting(); return true;
}
bool Engine::applyTripUpdateImmediate(const std::string& id, const Trip& u, std::string* error, bool recordReschedule) {
    Trip* t=tripById(id); if (!t) { if(error)*error="Không tìm thấy chuyến xe."; return false; }
    const Bus* b=busById(u.busId); const Route* r=routeById(u.routeId);
    if (!b||!r||!validTime(u.departureTime)) { if(error)*error="Dữ liệu cập nhật không hợp lệ."; return false; }
    const std::string resolvedEnd = u.endTime.empty()
        ? ((!t->endTime.empty() && validTime(t->endTime) && departureSeconds(t->endTime) > departureSeconds(u.departureTime)) ? t->endTime : defaultEndTime(u.departureTime))
        : u.endTime;
    if (!validTime(resolvedEnd) || departureSeconds(resolvedEnd) <= departureSeconds(u.departureTime)) {
        if (error) *error = "Giờ kết thúc không hợp lệ hoặc phải sau giờ khởi hành.";
        return false;
    }
    for (const auto& existing : trips_) {
        if (existing.id != id && (existing.busId == u.busId || (existing.pendingAction == PendingAction::Update && existing.pendingBusId == u.busId))) {
            if(error)*error="Xe "+u.busId+" đã được phân công chuyến "+existing.id+".";
            return false;
        }
    }

    const Route* oldRoute = routeById(t->routeId);
    const bool wasStarted = t->started;
    const bool routeChanged = (t->routeId != u.routeId);
    const std::uint64_t clockSec = simClockTimeOfDaySeconds(simElapsedSeconds_);
    const std::uint64_t depSec = static_cast<std::uint64_t>(departureSeconds(u.departureTime));
    const std::uint64_t endSec = static_cast<std::uint64_t>(departureSeconds(resolvedEnd));
    const bool outsideActiveWindow = (depSec > clockSec) || (clockSec >= endSec);

    const int onboardCount = static_cast<int>(passengersOn(id).size());
    if (!outsideActiveWindow && onboardCount > b->capacity) {
        if(error)*error="Sức chứa xe mới nhỏ hơn số hành khách đang trên xe.";
        return false;
    }

    std::string returnStation;
    if (oldRoute && !oldRoute->stops.empty()) {
        const std::size_t idx = std::min(t->currentIndex, oldRoute->stops.size() - 1);
        returnStation = oldRoute->stops.at(idx).stationId;
    } else if (!r->stops.empty()) {
        returnStation = r->stops.at(0).stationId;
    }

    t->busId=u.busId; t->routeId=u.routeId; t->departureTime=u.departureTime; t->endTime=resolvedEnd;
    t->pendingAction=PendingAction::None;
    t->pendingBusId.clear(); t->pendingRouteId.clear(); t->pendingDepartureTime.clear(); t->pendingEndTime.clear();

    if (outsideActiveWindow) {
        std::vector<Passenger> returned;
        for (auto it = onboard_.begin(); it != onboard_.end();) {
            if (it->tripId == id) {
                returned.push_back(*it);
                it = onboard_.erase(it);
            } else {
                ++it;
            }
        }
        std::vector<std::size_t> returnedQueueIndices;
        for (const auto& p : returned) {
            if (returnStation.empty() || p.destinationStationId == returnStation) continue;
            const Person* person = personById(p.personId);
            QueueEntry entry;
            entry.personId = p.personId;
            entry.stationId = returnStation;
            entry.destinationStationId = p.destinationStationId;
            entry.basePriority = person ? priorityFor(*person) : 4;
            entry.boost = 0;
            entry.registrationSeq = ++registrationSeq_;
            waiting_.push_back(entry);
            returnedQueueIndices.push_back(waiting_.size() - 1);
        }

        t->freeSeats = b->capacity;
        if (routeChanged || t->startIndex >= r->stops.size()) {
            t->startIndex = 0;
        }
        t->currentIndex = t->startIndex;
        t->status = TripStatus::Scheduled;
        t->started = false;
        t->secondsToNextStop = 0;
        t->segmentDurationSeconds = 0;
        t->dwellRemaining = 0;
        t->lastDwellSeconds = 0;
        t->rotationPending = false;
        t->completedLaps = 0;
        t->delayByStop.assign(r->stops.size(), 0);

        for (auto& q : waiting_) {
            if (q.assignedTripId == id) {
                q.assignedTripId.clear();
                assignEntry(q, id);
            }
        }
        for (std::size_t qIdx : returnedQueueIndices) {
            if (qIdx < waiting_.size() && waiting_[qIdx].assignedTripId.empty()) {
                assignEntry(waiting_[qIdx], id);
            }
        }
        assignUnassignedWaiting();

        if (wasStarted && recordReschedule) {
            const std::string originStation = !r->stops.empty() ? r->stops.at(t->currentIndex).stationId : returnStation;
            std::string msg = "Chuyến " + t->id + " đổi khung giờ sang " + t->departureTime + "–" + t->endTime +
                              " (ngoài giờ đồng hồ hệ thống): chuyển về CHỜ CHẠY";
            if (!returnedQueueIndices.empty()) {
                msg += " và đưa " + std::to_string(returnedQueueIndices.size()) +
                       " hành khách về hàng chờ tại trạm " + returnStation + ".";
            } else {
                msg += ".";
            }
            recordEvent("TRIP_RESCHEDULED", msg, t->id, t->busId, t->routeId,
                        !returnedQueueIndices.empty() ? returnStation : originStation, "SCHEDULED");
        }
        return true;
    }

    t->freeSeats = b->capacity - onboardCount;
    if (!wasStarted) {
        if (routeChanged || t->startIndex >= r->stops.size()) {
            t->startIndex = 0;
        }
        t->currentIndex = t->startIndex;
        t->status = TripStatus::Scheduled;
        t->started = false;
        t->secondsToNextStop = 0;
        t->segmentDurationSeconds = 0;
        t->dwellRemaining = 0;
        t->rotationPending = false;
        t->completedLaps = 0;
        t->delayByStop.assign(r->stops.size(), 0);

        for (auto& q : waiting_) {
            if (q.assignedTripId == id) {
                q.assignedTripId.clear();
                assignEntry(q, id);
            }
        }
        assignUnassignedWaiting();
        startTrip(id);
        return true;
    }

    if (routeChanged) {
        t->currentIndex=0; t->startIndex=0; t->rotationPending=false;
        t->delayByStop.assign(r->stops.size(),0);
        if (t->status == TripStatus::Moving || t->status == TripStatus::Congested) {
            const int segSec = std::max(1, r->stops.at(0).secondsToNext);
            t->status = TripStatus::Moving;
            t->secondsToNextStop = segSec;
            t->segmentDurationSeconds = segSec;
        }
        for (auto& p : onboard_) {
            if (p.tripId != id) continue;
            const int destIdx = r->stops.indexOf([&](const Stop& st){ return st.stationId == p.destinationStationId; });
            if (destIdx <= 0) p.destinationStationId = r->stops.at(1 % r->stops.size()).stationId;
        }
    }
    for (auto& q:waiting_) if(q.assignedTripId==id) { q.assignedTripId.clear();  assignEntry(q,id); }
    assignUnassignedWaiting();
    return true;
}
bool Engine::updateTrip(const std::string& id, const Trip& u, std::string* error) {
    Trip* t=tripById(id); if (!t) { if(error)*error="Không tìm thấy chuyến xe."; return false; }
    const Bus* b=busById(u.busId); const Route* r=routeById(u.routeId);
    if (!b||!r||!validTime(u.departureTime)) { if(error)*error="Dữ liệu cập nhật không hợp lệ."; return false; }
    const std::string resolvedEnd = u.endTime.empty()
        ? ((!t->endTime.empty() && validTime(t->endTime) && departureSeconds(t->endTime) > departureSeconds(u.departureTime)) ? t->endTime : defaultEndTime(u.departureTime))
        : u.endTime;
    if (!validTime(resolvedEnd) || departureSeconds(resolvedEnd) <= departureSeconds(u.departureTime)) {
        if (error) *error = "Giờ kết thúc không hợp lệ hoặc phải sau giờ khởi hành.";
        return false;
    }
    for (const auto& existing : trips_) {
        if (existing.id != id && (existing.busId == u.busId || (existing.pendingAction == PendingAction::Update && existing.pendingBusId == u.busId))) {
            if(error)*error="Xe "+u.busId+" đã được phân công chuyến "+existing.id+".";
            return false;
        }
    }

    const std::uint64_t clockSec = simClockTimeOfDaySeconds(simElapsedSeconds_);
    const std::uint64_t curDepSec = static_cast<std::uint64_t>(departureSeconds(t->departureTime));
    const bool atDepot = (t->currentIndex == t->startIndex) &&
                         (t->status == TripStatus::Stopped || t->status == TripStatus::Arrived);
    const bool deferUntilDepot = t->started && (clockSec >= curDepSec) && !atDepot;
    if (deferUntilDepot) {
        t->pendingAction = PendingAction::Update;
        t->pendingBusId = u.busId;
        t->pendingRouteId = u.routeId;
        t->pendingDepartureTime = u.departureTime;
        t->pendingEndTime = resolvedEnd;
        const Route* curRoute = routeById(t->routeId);
        const std::string depotStation = (curRoute && !curRoute->stops.empty())
            ? curRoute->stops.at(std::min(t->startIndex, curRoute->stops.size() - 1)).stationId
            : "";
        recordEvent("TRIP_CHANGE_QUEUED",
                    "Thay đổi chuyến " + t->id + " (xe " + u.busId + ", tuyến " + u.routeId + ", " +
                    u.departureTime + "–" + resolvedEnd + ") sẽ được áp dụng khi xe về bến" +
                    (depotStation.empty() ? "." : " (" + depotStation + ")."),
                    t->id, t->busId, t->routeId, depotStation, "PENDING_UPDATE");
        return true;
    }

    Trip resolved = u;
    resolved.endTime = resolvedEnd;
    return applyTripUpdateImmediate(id, resolved, error, true);
}
bool Engine::applyTripDeleteImmediate(const std::string& id, std::string* error, bool returnOnboardToQueue, const std::string& returnStation) {
    Trip* t=tripById(id); if(!t){if(error)*error="Không tìm thấy chuyến xe.";return false;}
    if (!returnOnboardToQueue && !passengersOn(id).empty()) {
        if(error)*error="Không thể xóa chuyến đang có hành khách trên xe.";
        return false;
    }
    if (returnOnboardToQueue) {
        std::vector<Passenger> returned;
        for (auto it = onboard_.begin(); it != onboard_.end();) {
            if (it->tripId == id) {
                returned.push_back(*it);
                it = onboard_.erase(it);
            } else {
                ++it;
            }
        }
        for (const auto& p : returned) {
            if (returnStation.empty() || p.destinationStationId == returnStation) continue;
            const Person* person = personById(p.personId);
            QueueEntry entry;
            entry.personId = p.personId;
            entry.stationId = returnStation;
            entry.destinationStationId = p.destinationStationId;
            entry.basePriority = person ? priorityFor(*person) : 4;
            entry.boost = 0;
            entry.registrationSeq = ++registrationSeq_;
            waiting_.push_back(entry);
        }
    }
    for(auto& q:waiting_) if(q.assignedTripId==id){q.assignedTripId.clear();assignEntry(q,id);}
    trips_.erase(std::remove_if(trips_.begin(),trips_.end(),[&](const Trip& x){return x.id==id;}),trips_.end());
    rebuildIndices();
    assignUnassignedWaiting();
    return true;
}
bool Engine::deleteTrip(const std::string& id, std::string* error) {
    Trip* t=tripById(id); if(!t){if(error)*error="Không tìm thấy chuyến xe.";return false;}
    const std::uint64_t clockSec = simClockTimeOfDaySeconds(simElapsedSeconds_);
    const std::uint64_t curDepSec = static_cast<std::uint64_t>(departureSeconds(t->departureTime));
    const bool atDepot = (t->currentIndex == t->startIndex) &&
                         (t->status == TripStatus::Stopped || t->status == TripStatus::Arrived);
    const bool deferUntilDepot = t->started && (clockSec >= curDepSec) && !atDepot;
    const Route* curRoute = routeById(t->routeId);
    const std::string depotStation = (curRoute && !curRoute->stops.empty())
        ? curRoute->stops.at(std::min(t->startIndex, curRoute->stops.size() - 1)).stationId
        : "";
    if (deferUntilDepot) {
        t->pendingAction = PendingAction::Delete;
        t->pendingBusId.clear();
        t->pendingRouteId.clear();
        t->pendingDepartureTime.clear();
        t->pendingEndTime.clear();
        for (auto& q : waiting_) {
            if (q.assignedTripId == id) {
                q.assignedTripId.clear();
                assignEntry(q, id);
            }
        }
        recordEvent("TRIP_CHANGE_QUEUED",
                    "Yêu cầu xóa chuyến " + t->id + " sẽ được áp dụng khi xe về bến" +
                    (depotStation.empty() ? "." : " (" + depotStation + ")."),
                    t->id, t->busId, t->routeId, depotStation, "PENDING_DELETE");
        return true;
    }
    const bool returnAtDepot = t->started && (clockSec >= curDepSec) && atDepot;
    return applyTripDeleteImmediate(id, error, returnAtDepot, depotStation);
}
bool Engine::addPerson(const Person& p, std::string* error) {
    if(p.id.empty()||p.name.empty()){if(error)*error="Mã và tên người dùng không được để trống.";return false;}
    if(personById(p.id)){if(error)*error="Mã người dùng đã tồn tại.";return false;}
    people_.push_back(p); personIndex_.put(p.id, people_.size()-1); return true;
}
std::vector<std::size_t> Engine::eligibleTripIndices(const std::string& stationId, const std::string& excludeTrip) const {
    std::vector<std::size_t> out;
    const std::uint64_t clockSec = simClockTimeOfDaySeconds(simElapsedSeconds_);
    for(std::size_t i=0;i<trips_.size();++i){const auto& t=trips_[i]; if(t.id==excludeTrip)continue;
        if(t.pendingAction==PendingAction::Delete)continue;
        const std::uint64_t endSec = static_cast<std::uint64_t>(departureSeconds(t.endTime.empty()?defaultEndTime(t.departureTime):t.endTime));
        if(clockSec>=endSec)continue;
        if(t.status!=TripStatus::Scheduled&&t.status!=TripStatus::Moving&&t.status!=TripStatus::Arrived&&t.status!=TripStatus::Stopped&&t.status!=TripStatus::Congested)continue;
        const Route* r=routeById(t.routeId); if(!r)continue;
        if(r->stops.indexOf([&](const Stop& s){return s.stationId==stationId;})>=0)out.push_back(i);
    }
    return out;
}
bool Engine::assignEntry(QueueEntry& e, const std::string& excludeTrip) {
    auto choices=eligibleTripIndices(e.stationId,excludeTrip);
    e.assignedTripId.clear();
    if(e.destinationStationId.empty()) {
        std::vector<std::string> destinations;
        for(auto i:choices){const auto* r=routeById(trips_[i].routeId);for(size_t k=0;k<r->stops.size();++k){auto d=r->stops.at(k).stationId;if(d!=e.stationId)destinations.push_back(d);}}
        if(destinations.empty())return false;
        e.destinationStationId=destinations[std::uniform_int_distribution<size_t>(0,destinations.size()-1)(rng_)];
    }
    const Trip* best=nullptr; int bestEta=0;
    for(auto i:choices){const auto& t=trips_[i];const auto* r=routeById(t.routeId);
        if(r->stops.indexOf([&](const Stop& st){return st.stationId==e.destinationStationId;})<0)continue;
        int eta=etaMinutes(t.id,e.stationId);if(eta<0)continue;
        if(!best || (t.freeSeats>0 && best->freeSeats<=0) || ((t.freeSeats>0)==(best->freeSeats>0) && (eta<bestEta || (eta==bestEta && t.freeSeats>best->freeSeats)))){best=&t;bestEta=eta;}
    }
    if(!best)return false;
    e.assignedTripId=best->id;return true;
}
void Engine::assignUnassignedWaiting(){for(auto& e:waiting_)if(e.assignedTripId.empty())assignEntry(e);}
bool Engine::registerWaiting(const std::string& personId,const std::string& stationId,std::string* error,const std::string& destination){
    if(!destination.empty() && (destination==stationId || !stations_.count(destination))){if(error)*error="Điểm đến không hợp lệ.";return false;}
    const Person* p=personById(personId); if(!p){if(error)*error="Không tìm thấy mã sinh viên/nhân sự.";return false;}
    if(!stations_.count(stationId)){if(error)*error="Trạm không tồn tại.";return false;}
    if(std::any_of(waiting_.begin(),waiting_.end(),[&](const QueueEntry& e){return e.personId==personId;})||std::any_of(onboard_.begin(),onboard_.end(),[&](const Passenger& x){return x.personId==personId;})){if(error)*error="Người này đã đăng ký chờ hoặc đang ở trên xe.";return false;}
    QueueEntry e; e.personId=personId;e.stationId=stationId;e.destinationStationId=destination;e.basePriority=priorityFor(*p);e.registrationSeq=++registrationSeq_;assignEntry(e);waiting_.push_back(e);return true;
}
bool Engine::cancelWaiting(const std::string& personId){auto n=waiting_.size();waiting_.erase(std::remove_if(waiting_.begin(),waiting_.end(),[&](const QueueEntry& e){return e.personId==personId;}),waiting_.end());return waiting_.size()!=n;}
bool Engine::preloadPassenger(const std::string& personId,const std::string& tripId,const std::string& destinationStationId,std::string* error){
    Trip* trip=tripById(tripId);const Person* person=personById(personId);
    if(!trip||!person){if(error)*error="Không tìm thấy chuyến xe hoặc hồ sơ hành khách.";return false;}
    if(!trip->started||trip->freeSeats<=0){if(error)*error="Xe chưa hoạt động hoặc đã hết chỗ.";return false;}
    if(std::any_of(waiting_.begin(),waiting_.end(),[&](const QueueEntry&q){return q.personId==personId;})||std::any_of(onboard_.begin(),onboard_.end(),[&](const Passenger&p){return p.personId==personId;})){if(error)*error="Hành khách đã có trạng thái chờ hoặc đang ở trên xe.";return false;}
    const Route* route=routeById(trip->routeId);if(!route||!stations_.count(destinationStationId)){if(error)*error="Tuyến hoặc điểm đến không hợp lệ.";return false;}
    int destination=route->stops.indexOf([&](const Stop& stop){return stop.stationId==destinationStationId;});
    int offset=destination<0?-1:(destination-static_cast<int>(trip->currentIndex)+static_cast<int>(route->stops.size()))%static_cast<int>(route->stops.size());
    if(offset<=0){if(error)*error="Điểm đến phải nằm phía trước vị trí hiện tại trên tuyến.";return false;}
    onboard_.push_back({personId,tripId,destinationStationId});--trip->freeSeats;return true;
}

// Xu ly tra khach va don khach khi xe den tram hien tai.
// Ky hieu: N = waiting_.size(), W = ung vien cho dung chuyen tai tram (W <= N), P = onboard_.size() (toan he thong, P <= T*C),
// C = bus.capacity, k = khach xuong tai tram (k <= C), L = khach bi sot (L <= W), T = trips_.size(), S = so tram tren tuyen.
// 1) Tra khach va giai phong ghe: quet onboard_ va erase k lan -> O((k + 1) * P).
// 2) Loc ung vien tu waiting_: O(N).
// 3) Sap xep ung vien: FIFO dung LinkedQueue O(W) (khong can sort vi waiting_ tang dan theo registrationSeq); Priority dung BinaryHeap O(W log W).
// 4) Don khach den khi het ghe: find_if + erase tren waiting_ -> O(min(W, C) * N).
// 5) Nguoi bi sot tang 1 bac uu tien (boost toi da 3 -> bac 1) va goi assignEntry -> O(N + L * T^2 * S^2).
// Tong quat: FIFO O((k + 1) * P + N + W + min(W, C) * N + L * T^2 * S^2); Priority thay W bang W log W.
// Khi C, T, S bi chan (C <= 25, S <= 5): FIFO O(N), Priority O(N + W log W) <= O(N log N).
void Engine::processCurrentStop(Trip& trip, bool allowBoarding, bool reassignWhenBlocked){
    const Route* route=routeById(trip.routeId);if(!route||route->stops.empty())return;
    const std::string stationId=route->stops.at(trip.currentIndex).stationId;
    int alightedCount=0;
    // Alight passengers first, then release seats.
    for(auto it=onboard_.begin();it!=onboard_.end();){if(it->tripId==trip.id&&it->destinationStationId==stationId){++trip.freeSeats;++alightedCount;it=onboard_.erase(it);}else ++it;}
    if(alightedCount>0){
        recordEvent("PASSENGER_ALIGHT","Xe "+trip.id+" trả "+std::to_string(alightedCount)+" hành khách tại trạm "+stationId+".",trip.id,trip.busId,trip.routeId,stationId,toString(trip.status));
    }
    if (!allowBoarding) {
        if (alightedCount > 0) {
            recordEvent("SEATS_UPDATED","Cập nhật ghế trống "+trip.id+": còn "+std::to_string(trip.freeSeats)+" ghế trống.",trip.id,trip.busId,trip.routeId,stationId,"FREE_"+std::to_string(trip.freeSeats));
        }
        if (reassignWhenBlocked) {
            for (auto& e : waiting_) {
                if (e.stationId == stationId && e.assignedTripId == trip.id) {
                    e.assignedTripId.clear();
                    assignEntry(e, trip.id);
                }
            }
        }
        return;
    }
    std::vector<QueueEntry> candidates;
    for(const auto& e:waiting_)if(e.stationId==stationId&&e.assignedTripId==trip.id)candidates.push_back(e);
    if(queueMode_==QueueMode::FIFO){
        // waiting_ luon tang dan nghiem ngat theo registrationSeq (them cuoi bang push_back va erase giu thu tu) -> khong can std::sort.
        LinkedQueue<QueueEntry> fifo;for(const auto& entry:candidates)fifo.push(entry);candidates.clear();QueueEntry item;while(fifo.pop(item))candidates.push_back(item);
    } else {
        BinaryHeap<QueueEntry,QueueBefore> heap;for(const auto&e:candidates)heap.push(e);candidates.clear();QueueEntry item;while(heap.pop(item))candidates.push_back(item);
    }
    std::vector<std::string> boarded;
    for(const auto& candidate:candidates){if(trip.freeSeats<=0)break;
        auto it=std::find_if(waiting_.begin(),waiting_.end(),[&](const QueueEntry& e){return e.personId==candidate.personId;});
        if(it==waiting_.end())continue;
        onboard_.push_back({it->personId,trip.id,it->destinationStationId});boarded.push_back(it->personId);waiting_.erase(it);--trip.freeSeats;
    }
    if(!boarded.empty()){
        std::string ids;for(const auto& id:boarded){if(!ids.empty())ids+=", ";ids+=id;}
        recordEvent("PASSENGER_BOARD","Xe "+trip.id+" đón "+std::to_string(boarded.size())+" hành khách tại trạm "+stationId+". Thứ tự lên xe: "+ids+".",trip.id,trip.busId,trip.routeId,stationId,toString(trip.status));
    }
    if(alightedCount>0||!boarded.empty()){
        recordEvent("SEATS_UPDATED","Cập nhật ghế trống "+trip.id+": còn "+std::to_string(trip.freeSeats)+" ghế trống.",trip.id,trip.busId,trip.routeId,stationId,"FREE_"+std::to_string(trip.freeSeats));
    }
    // Anyone assigned to this bus but left behind is promoted and re-assigned.
    for(auto& e:waiting_)if(e.stationId==stationId&&e.assignedTripId==trip.id){const int before=std::max(1,e.basePriority-e.boost);e.boost=std::min(3,e.boost+1);e.assignedTripId.clear();assignEntry(e,trip.id);recordEvent("PASSENGER_BOOST",e.personId+" lỡ chuyến "+trip.id+": ưu tiên "+std::to_string(before)+" → "+std::to_string(std::max(1,e.basePriority-e.boost))+"; "+(e.assignedTripId.empty()?"chờ phân công":e.assignedTripId),trip.id,trip.busId,trip.routeId,stationId,"WAITING");}
}

bool Engine::handleReturnToDepot(const std::string& tripId, const std::string& arrivedStation) {
    Trip* t = tripById(tripId);
    if (!t) return false;

    if (t->pendingAction == PendingAction::Delete) {
        const std::string oldBus = t->busId;
        const std::string oldRoute = t->routeId;
        applyTripDeleteImmediate(tripId, nullptr, true, arrivedStation);
        recordEvent("TRIP_CHANGE_APPLIED",
                    "Đã áp dụng xóa chuyến " + tripId + " khi xe về bến (" + arrivedStation + ").",
                    tripId, oldBus, oldRoute, arrivedStation, "DELETED");
        return true;
    }

    if (t->pendingAction == PendingAction::Update) {
        Trip pending;
        pending.busId = t->pendingBusId;
        pending.routeId = t->pendingRouteId;
        pending.departureTime = t->pendingDepartureTime;
        pending.endTime = t->pendingEndTime;
        t->pendingAction = PendingAction::None;
        t->pendingBusId.clear(); t->pendingRouteId.clear(); t->pendingDepartureTime.clear(); t->pendingEndTime.clear();
        std::string applyErr;
        if (applyTripUpdateImmediate(tripId, pending, &applyErr, false)) {
            t = tripById(tripId);
            if (t) {
                t->rotationPending = false;
                recordEvent("TRIP_CHANGE_APPLIED",
                            "Đã áp dụng thay đổi chuyến " + t->id + " (xe " + t->busId + ", tuyến " + t->routeId +
                            ", " + t->departureTime + "–" + t->endTime + ") khi xe về bến (" + arrivedStation + ").",
                            t->id, t->busId, t->routeId, arrivedStation, toString(t->status));
            }
        }
        return false;
    }

    const std::uint64_t clockSec = simClockTimeOfDaySeconds(simElapsedSeconds_);
    const std::uint64_t endSec = static_cast<std::uint64_t>(departureSeconds(t->endTime.empty() ? defaultEndTime(t->departureTime) : t->endTime));
    if (clockSec >= endSec) {
        const Bus* b = busById(t->busId);
        const Route* r = routeById(t->routeId);
        std::vector<Passenger> returned;
        for (auto it = onboard_.begin(); it != onboard_.end();) {
            if (it->tripId == tripId) {
                returned.push_back(*it);
                it = onboard_.erase(it);
            } else {
                ++it;
            }
        }
        for (const auto& p : returned) {
            if (arrivedStation.empty() || p.destinationStationId == arrivedStation) continue;
            const Person* person = personById(p.personId);
            QueueEntry entry;
            entry.personId = p.personId;
            entry.stationId = arrivedStation;
            entry.destinationStationId = p.destinationStationId;
            entry.basePriority = person ? priorityFor(*person) : 4;
            entry.boost = 0;
            entry.registrationSeq = ++registrationSeq_;
            waiting_.push_back(entry);
        }
        t->started = false;
        t->status = TripStatus::Scheduled;
        if (b) t->freeSeats = b->capacity;
        t->secondsToNextStop = 0;
        t->segmentDurationSeconds = 0;
        t->dwellRemaining = 0;
        t->lastDwellSeconds = 0;
        t->rotationPending = false;
        if (r) t->delayByStop.assign(r->stops.size(), 0);
        for (auto& q : waiting_) {
            if (q.assignedTripId == tripId) {
                q.assignedTripId.clear();
                assignEntry(q, tripId);
            }
        }
        assignUnassignedWaiting();
        recordEvent("TRIP_SHIFT_ENDED",
                    "Xe " + t->id + " đã về bến (" + arrivedStation + ") và kết thúc ca hoạt động (" + t->endTime + ").",
                    t->id, t->busId, t->routeId, arrivedStation, "SHIFT_END");
        return false;
    }

    t->rotationPending = true;
    return false;
}

bool Engine::startTrip(const std::string& tripId,std::string* error){Trip* t=tripById(tripId);if(!t){if(error)*error="Không tìm thấy chuyến xe.";return false;}if(t->started){if(error)*error="Chuyến xe đã khởi hành.";return false;}
    const Route* r=routeById(t->routeId);if(!r){if(error)*error="Không tìm thấy tuyến.";return false;}t->started=true;t->status=TripStatus::Arrived;
    const std::string st=r->stops.at(t->currentIndex).stationId;
    processCurrentStop(*t, true);t->status=TripStatus::Stopped;
    std::uniform_int_distribution<int> dwell(2,18);t->lastDwellSeconds=dwell(rng_);t->dwellRemaining=t->lastDwellSeconds;assignUnassignedWaiting();
    recordEvent("TRIP_STOPPED","Chuyến "+t->id+" khởi động tại trạm "+st+", dừng "+std::to_string(t->lastDwellSeconds)+"s.",t->id,t->busId,t->routeId,st,"STOPPED");
    return true;
}
int Engine::startAllScheduledTrips(){int started=0;std::vector<std::string> ids;const std::uint64_t clockSec=simClockTimeOfDaySeconds(simElapsedSeconds_);for(const auto& t:trips_){if(t.started||t.pendingAction==PendingAction::Delete)continue;const std::uint64_t depSec=static_cast<std::uint64_t>(departureSeconds(t.departureTime));const std::uint64_t endSec=static_cast<std::uint64_t>(departureSeconds(t.endTime.empty()?defaultEndTime(t.departureTime):t.endTime));if(depSec<=clockSec && clockSec<endSec)ids.push_back(t.id);}for(const auto& id:ids)if(startTrip(id))++started;return started;}
void Engine::rotateBusVehicle(const std::string& busId){Bus* b=busById(busId);if(!b||b->replacementPlates.size()<2)return;b->plateCursor=(b->plateCursor+1)%b->replacementPlates.size();b->plate=b->replacementPlates[b->plateCursor];++b->replacementCount;recordEvent("VEHICLE_ROTATE","Đổi biển số dự phòng cho xe "+busId+" → "+b->plate+".","",busId,"","","ROTATED");}
bool Engine::arriveAtNextStation(const std::string& tripId,std::string* error){Trip* t=tripById(tripId);if(!t){if(error)*error="Không tìm thấy chuyến xe.";return false;}if(!t->started||(t->status!=TripStatus::Moving&&t->status!=TripStatus::Congested)){if(error)*error="Xe chưa ở trạng thái đang di chuyển.";return false;}
    const Route* r=routeById(t->routeId);t->currentIndex=(t->currentIndex+1)%r->stops.size();t->segmentDurationSeconds=0;t->secondsToNextStop=0;t->status=TripStatus::Arrived;
    const std::string st=r->stops.at(t->currentIndex).stationId;
    const bool returnedToDepot=(t->currentIndex==t->startIndex);
    recordEvent("TRIP_ARRIVE","Xe "+t->id+" tiến đến trạm "+st+".",t->id,t->busId,t->routeId,st,"ARRIVED");
    if(returnedToDepot){
        ++t->completedLaps;
        recordEvent("LAP_COMPLETED","Xe "+t->id+" hoàn thành vòng #"+std::to_string(t->completedLaps)+" tại trạm "+st+".",t->id,t->busId,t->routeId,st,"LAP_DONE");
        // Tra khach truoc khi kiem tra ve ben nhung giu nguyen danh sach khach cho chuyen nay truoc khi handleReturnToDepot quyet dinh.
        processCurrentStop(*t, false, false);
        if(handleReturnToDepot(tripId, st)) return true;
        t = tripById(tripId);
        if(!t || !t->started) return true;
    }
    const std::uint64_t clockSec=simClockTimeOfDaySeconds(simElapsedSeconds_);
    const std::uint64_t endSec=static_cast<std::uint64_t>(departureSeconds(t->endTime.empty()?defaultEndTime(t->departureTime):t->endTime));
    const bool allowBoarding=(t->pendingAction!=PendingAction::Delete && clockSec<endSec);
    if(returnedToDepot){
        processCurrentStop(*t, allowBoarding, true);
    }else{
        processCurrentStop(*t, allowBoarding);
    }
    t->status=TripStatus::Stopped;
    std::uniform_int_distribution<int> dwell(2,18);t->lastDwellSeconds=dwell(rng_);t->dwellRemaining=t->lastDwellSeconds;assignUnassignedWaiting();
    const Route* stopRoute=routeById(t->routeId);
    const std::string stopStation=(stopRoute&&t->currentIndex<stopRoute->stops.size())?stopRoute->stops.at(t->currentIndex).stationId:st;
    recordEvent("TRIP_STOPPED","Xe "+t->id+" chuyển trạng thái dừng ("+std::to_string(t->lastDwellSeconds)+"s) tại trạm "+stopStation+".",t->id,t->busId,t->routeId,stopStation,"STOPPED");
    return true;
}
void Engine::tickSeconds(int seconds, bool reportStep){if(seconds<=0)return;
    startAllScheduledTrips();
    if(reportStep) ++simStepCount_;
    const std::size_t onboardBefore=onboard_.size();
    const std::uint64_t stepSeq=logSeq_+1;
    if(reportStep) recordEvent("STEP_START","Bước mô phỏng #"+std::to_string(simStepCount_)+" (+"+std::to_string(seconds)+"s).","","","","","STEP");
    int statusChanges=0;
    for(int second=0;second<seconds;++second){
    startAllScheduledTrips(); ++simElapsedSeconds_;
    const std::uint64_t clockSec=simClockTimeOfDaySeconds(simElapsedSeconds_);
    for(auto jamIt=activeStationJamSeconds_.begin();jamIt!=activeStationJamSeconds_.end();){
        if(jamIt->second>1){--jamIt->second;++jamIt;}
        else{
            const std::string clearedStation=jamIt->first;
            jamIt=activeStationJamSeconds_.erase(jamIt);
            for(auto& trip:trips_){
                const Route* rt=routeById(trip.routeId);
                if(!rt)continue;
                const int idx=rt->stops.indexOf([&](const Stop& s){return s.stationId==clearedStation;});
                if(idx>=0&&static_cast<std::size_t>(idx)<trip.delayByStop.size())trip.delayByStop[static_cast<std::size_t>(idx)]=0;
            }
        }
    }
    for(std::size_t ti=0;ti<trips_.size();){
        auto& t=trips_[ti];
        if(!t.started){++ti;continue;}
        const Route* r=routeById(t.routeId);
        if(!r||r->stops.empty()){++ti;continue;}
        if(t.status==TripStatus::Stopped){
            if(t.dwellRemaining>0)--t.dwellRemaining;
            if(t.dwellRemaining==0){
                if(t.rotationPending){rotateBusVehicle(t.busId);t.rotationPending=false;}
                const std::size_t next=(t.currentIndex+1)%r->stops.size();
                const std::string fromStop=r->stops.at(t.currentIndex).stationId;
                const std::string toStop=r->stops.at(next).stationId;
                t.secondsToNextStop=r->stops.at(t.currentIndex).secondsToNext;
                if(next<t.delayByStop.size()){t.delayByStop[next]=0;}
                const int appliedDelaySec=activeJamSecondsAt(toStop);
                t.secondsToNextStop+=appliedDelaySec;
                t.segmentDurationSeconds=t.secondsToNextStop;
                t.status=appliedDelaySec>0?TripStatus::Congested:TripStatus::Moving;
                ++statusChanges;
                if(appliedDelaySec>0){
                    const int delayMinsRounded=(appliedDelaySec+59)/60;
                    recordEvent("TRAFFIC_CONGESTED","Xe "+t.id+" đi vào đoạn kẹt "+fromStop+" → "+toStop+" (trễ +"+std::to_string(appliedDelaySec)+"s / ~"+std::to_string(delayMinsRounded)+" phút).",t.id,t.busId,t.routeId,toStop,"CONGESTED");
                }else{
                    recordEvent("TRIP_DEPART","Xe "+t.id+" tiếp tục di chuyển "+fromStop+" → "+toStop+" ("+std::to_string(t.secondsToNextStop)+"s).",t.id,t.busId,t.routeId,toStop,"MOVING");
                }
            }
            ++ti;
        } else if(t.status==TripStatus::Moving||t.status==TripStatus::Congested){
            if(t.secondsToNextStop>0)--t.secondsToNextStop;
            if(t.secondsToNextStop==0){
                const std::string tripId = t.id;
                t.currentIndex=(t.currentIndex+1)%r->stops.size();
                const std::string arrivedStation=r->stops.at(t.currentIndex).stationId;
                const bool returnedToDepot=(t.currentIndex==t.startIndex);
                if(t.currentIndex<t.delayByStop.size())t.delayByStop[t.currentIndex]=0;
                t.segmentDurationSeconds=0;
                t.status=TripStatus::Arrived;
                recordEvent("TRIP_ARRIVE","Xe "+t.id+" tiến đến trạm "+arrivedStation+".",t.id,t.busId,t.routeId,arrivedStation,"ARRIVED");
                if(returnedToDepot){
                    ++t.completedLaps;
                    recordEvent("LAP_COMPLETED","Xe "+t.id+" hoàn thành vòng #"+std::to_string(t.completedLaps)+" tại trạm "+arrivedStation+".",t.id,t.busId,t.routeId,arrivedStation,"LAP_DONE");
                    processCurrentStop(t, false, false);
                    if(handleReturnToDepot(tripId, arrivedStation)){
                        ++statusChanges;
                        continue; // Trip deleted at index ti; do not increment ti!
                    }
                    Trip* updatedTrip = tripById(tripId);
                    if(!updatedTrip || !updatedTrip->started){
                        ++statusChanges;
                        ++ti;
                        continue;
                    }
                    const std::uint64_t endSec=static_cast<std::uint64_t>(departureSeconds(updatedTrip->endTime.empty()?defaultEndTime(updatedTrip->departureTime):updatedTrip->endTime));
                    const bool allowBoarding=(updatedTrip->pendingAction!=PendingAction::Delete && clockSec<endSec);
                    processCurrentStop(*updatedTrip, allowBoarding, true);
                    updatedTrip->status=TripStatus::Stopped;
                    ++statusChanges;
                    std::uniform_int_distribution<int>dwell(2,18);updatedTrip->lastDwellSeconds=dwell(rng_);updatedTrip->dwellRemaining=updatedTrip->lastDwellSeconds;
                    const Route* stopRoute=routeById(updatedTrip->routeId);
                    const std::string stopStation=(stopRoute&&updatedTrip->currentIndex<stopRoute->stops.size())?stopRoute->stops.at(updatedTrip->currentIndex).stationId:arrivedStation;
                    recordEvent("TRIP_STOPPED","Xe "+updatedTrip->id+" dừng đón khách "+std::to_string(updatedTrip->lastDwellSeconds)+"s tại trạm "+stopStation+".",updatedTrip->id,updatedTrip->busId,updatedTrip->routeId,stopStation,"STOPPED");
                }else{
                    const std::uint64_t endSec=static_cast<std::uint64_t>(departureSeconds(t.endTime.empty()?defaultEndTime(t.departureTime):t.endTime));
                    const bool allowBoarding=(t.pendingAction!=PendingAction::Delete && clockSec<endSec);
                    processCurrentStop(t, allowBoarding);
                    t.status=TripStatus::Stopped;
                    ++statusChanges;
                    std::uniform_int_distribution<int>dwell(2,18);t.lastDwellSeconds=dwell(rng_);t.dwellRemaining=t.lastDwellSeconds;
                    recordEvent("TRIP_STOPPED","Xe "+t.id+" dừng đón khách "+std::to_string(t.lastDwellSeconds)+"s tại trạm "+arrivedStation+".",t.id,t.busId,t.routeId,arrivedStation,"STOPPED");
                }
            }
            ++ti;
        } else {
            ++ti;
        }
    }
    assignUnassignedWaiting();
    }
    int movingCount=0,stoppedCount=0,congestedCount=0;
    for(const auto& t:trips_){
        if(t.status==TripStatus::Moving)++movingCount;
        else if(t.status==TripStatus::Congested)++congestedCount;
        else if(t.status==TripStatus::Stopped||t.status==TripStatus::Arrived)++stoppedCount;
    }
    const long long onboardDelta=static_cast<long long>(onboard_.size())-static_cast<long long>(onboardBefore);
    std::ostringstream summary;
    summary<<"Bước #"<<simStepCount_<<" (+"<<seconds<<"s) · "<<movingCount<<" xe chạy, "<<stoppedCount<<" dừng";
    if(congestedCount>0)summary<<", "<<congestedCount<<" kẹt";
    summary<<" · "<<onboard_.size()<<" trên xe, "<<waiting_.size()<<" chờ";
    if(onboardDelta!=0)summary<<" ("<<(onboardDelta>0?"+":"")<<onboardDelta<<" khách)";
    if(statusChanges>0)summary<<" · "<<statusChanges<<" chuyển trạng thái";
    if(reportStep) for(auto it=simEvents_.rbegin();it!=simEvents_.rend();++it){
        if(it->seq==stepSeq){it->message=summary.str();break;}
    }
    startAllScheduledTrips();
}
int Engine::offsetToStop(const Trip& trip,std::size_t stopIndex)const{const Route*r=routeById(trip.routeId);if(!r||r->stops.empty())return -1;int n=static_cast<int>(r->stops.size());int d=(static_cast<int>(stopIndex)-static_cast<int>(trip.currentIndex)+n)%n;if(d==0&&(trip.status==TripStatus::Moving||trip.status==TripStatus::Congested||trip.status==TripStatus::Stopped||trip.status==TripStatus::Arrived))d=n;return d;}
int Engine::activeJamSecondsAt(const std::string& stationId)const{
    int remaining=0;
    auto it=activeStationJamSeconds_.find(stationId);
    if(it!=activeStationJamSeconds_.end()&&it->second>0)remaining=it->second;
    // Dong bo voi cac xe dang CONGESTED tren doan vao stationId de xe moi nhap/vong lai
    // khong the luot qua doan duong van dang co xe bi ket.
    for(const auto& other:trips_){
        if(!other.started||other.status!=TripStatus::Congested||other.secondsToNextStop<=0)continue;
        const Route* r=routeById(other.routeId);
        if(!r||r->stops.size()<2)continue;
        const std::size_t nextIdx=(other.currentIndex+1)%r->stops.size();
        if(r->stops.at(nextIdx).stationId==stationId){
            const int baseSeg=std::max(1,r->stops.at(other.currentIndex).secondsToNext);
            const int excessJam=std::max(0,other.secondsToNextStop-baseSeg);
            if(excessJam>remaining)remaining=excessJam;
        }
    }
    return remaining;
}
// Tinh ETA (phut) tu vi tri hien tai cua chuyen den stationId doc theo CircularLinkedList.
// Khoi tao bang dwellRemaining (Stopped/Arrived) hoac max(0, departureTime - clockSec) (Scheduled) hoac secondsToNextStop (Moving/Congested),
// sau do cong don thoi gian chay tung chang va do tre ket xe max(delayByStop, activeJamSecondsAt).
// Do phuc tap thuc te: O(T * S^2) voi T = trips_.size(), S = so tram tren tuyen
// (indexOf O(S); vong lap <= S buoc goi stops.at() O(S) va activeJamSecondsAt() duyet T chuyen x stops.at() O(S) = O(T * S)).
// Khi S bi chan (S <= 5): O(T). (Tra cuu trip/route O(1) trung binh qua ChainedHashMap).
int Engine::etaMinutes(const std::string& tripId,const std::string& stationId)const{
    const Trip*t=tripById(tripId);if(!t)return -1;const Route*r=routeById(t->routeId);if(!r)return -1;
    int target=r->stops.indexOf([&](const Stop&s){return s.stationId==stationId;});if(target<0)return -1;
    int offset=offsetToStop(*t,static_cast<std::size_t>(target));if(offset<0)return -1;
    
    const std::size_t n=r->stops.size();
    const long long clockSec=static_cast<long long>(simClockTimeOfDaySeconds(simElapsedSeconds_));
    long long total=t->started?0:std::max(0LL,static_cast<long long>(departureSeconds(t->departureTime))-clockSec);
    auto stopDelaySec=[&](std::size_t stopIdx,long long travelBeforeEntry,bool alreadyOnApproach)->long long{
        long long queued=(stopIdx<t->delayByStop.size())?static_cast<long long>(t->delayByStop[stopIdx])*60LL:0LL;
        if(alreadyOnApproach)return queued;
        const int activeSec=activeJamSecondsAt(r->stops.at(stopIdx).stationId);
        const long long expectedActive=activeSec>travelBeforeEntry?static_cast<long long>(activeSec)-travelBeforeEntry:0LL;
        return std::max(queued,expectedActive);
    };
    if(t->status==TripStatus::Moving||t->status==TripStatus::Congested){
        total+=t->secondsToNextStop;
        const std::size_t firstIdx=(t->currentIndex+1)%n;
        total+=stopDelaySec(firstIdx,0,true);
        for(int k=1;k<offset;++k){
            const std::size_t fromIdx=(t->currentIndex+static_cast<std::size_t>(k))%n;
            const std::size_t toIdx=(t->currentIndex+static_cast<std::size_t>(k)+1)%n;
            const long long delay=stopDelaySec(toIdx,total,false);
            total+=r->stops.at(fromIdx).secondsToNext+delay;
        }
    }else if(t->status==TripStatus::Stopped||t->status==TripStatus::Arrived){
        total+=t->dwellRemaining;
        for(int k=0;k<offset;++k){
            const std::size_t fromIdx=(t->currentIndex+static_cast<std::size_t>(k))%n;
            const std::size_t toIdx=(t->currentIndex+static_cast<std::size_t>(k)+1)%n;
            const long long delay=stopDelaySec(toIdx,total,false);
            total+=r->stops.at(fromIdx).secondsToNext+delay;
        }
    }else{
        total+=stopDelaySec(t->currentIndex,0,true);
        for(int k=0;k<offset;++k){
            const std::size_t fromIdx=(t->currentIndex+static_cast<std::size_t>(k))%n;
            const std::size_t toIdx=(t->currentIndex+static_cast<std::size_t>(k)+1)%n;
            const long long delay=stopDelaySec(toIdx,total,false);
            total+=r->stops.at(fromIdx).secondsToNext+delay;
        }
    }
    return static_cast<int>((total+59)/60);
}
// Gia lap su co ket xe tai stationId (+delayMinutes phut):
// - Bat bo dem ket xe dang hoat dong tai stationId (activeStationJamSeconds_) de MOI xe tien vao doan duong
//   huong ve tram su co (ke ca xe moi import CSV hoac xe vong lai khi su co chua ket thuc) deu bi ket dong bo.
// - Cap nhat ETA cho MOI chuyen co tuyen di qua tram su co trong vong hien tai (tru xe dang dung/vua roi khoi tram do).
// - Xe dang chay tren doan truc tiep di vao tram su co bi cong tre ngay va chuyen trang thai CONGESTED.
// - Luu lai ban ghi TrafficEvent (thoi diem, tram, so phut cham, danh sach chuyen anh huong) de luu SQLite & Nhat ky su co.
// Do phuc tap thuc te: O(T^2 * S^2) voi T = trips_.size(), S = so tram moi tuyen
// (duyet T chuyen; moi chuyen goi indexOf O(S) va etaMinutes O(T * S^2); khi S bi chan S <= 5: O(T^2)).
std::vector<EtaResult> Engine::reportTraffic(const std::string& stationId,int delayMinutes,std::string* error){
    if(!stations_.count(stationId)||delayMinutes<=0){if(error)*error="Trạm không tồn tại hoặc số phút chậm không hợp lệ.";return {};}
    activeStationJamSeconds_[stationId]=activeJamSecondsAt(stationId)+delayMinutes*60;
    std::vector<EtaResult> affected;
    std::vector<std::string> affectedTripIds;
    for(auto& t:trips_){
        const Route* r=routeById(t.routeId);
        if(!r||r->stops.size()<2)continue;
        if(t.delayByStop.size()!=r->stops.size())t.delayByStop.resize(r->stops.size(),0);

        // Every vehicle whose route serves this station at all is "heading
        // toward" it on the current lap -- one stop away or several -- so its
        // ETA must update now, not only once it reaches the final approach
        // segment. The one case we leave untouched is a vehicle that is
        // standing exactly at (or has just departed from) the incident
        // station itself: that visit already happened, and queuing a delay
        // onto it would only ever apply the next time it laps back around,
        // which is not something this report should claim credit for yet.
        const int target=r->stops.indexOf([&](const Stop& s){return s.stationId==stationId;});
        if(target<0)continue;
        if(t.currentIndex==static_cast<std::size_t>(target))continue;

        const std::size_t next=(t.currentIndex+1)%r->stops.size();
        if(next==static_cast<std::size_t>(target)&&t.started&&(t.status==TripStatus::Moving||t.status==TripStatus::Congested)){
            // The vehicle is already travelling on the incoming segment right
            // now. Extend this segment's remaining travel time and keep its
            // current progress, so it visibly slows down on the correct
            // approach to the node instead of jumping ahead unrealistically.
            if(t.segmentDurationSeconds<=0)t.segmentDurationSeconds=std::max(1,t.secondsToNextStop);
            t.secondsToNextStop+=delayMinutes*60;
            t.segmentDurationSeconds+=delayMinutes*60;
            t.status=TripStatus::Congested;
            recordEvent("TRAFFIC_CONGESTED","Xe "+t.id+" chuyển ĐANG KẸT trên đoạn vào trạm "+stationId+" (+"+std::to_string(delayMinutes)+" phút).",t.id,t.busId,t.routeId,stationId,"CONGESTED");
        }else{
            // Not there yet this lap, whether one stop away or several: queue
            // the delay against the station's own slot so it applies the
            // moment the vehicle eventually departs for it. etaMinutes()
            // already walks this same slot for every station on the path, so
            // the ETA to (and past) this station reflects the delay immediately.
            t.delayByStop[static_cast<std::size_t>(target)]+=delayMinutes;
        }
        affected.push_back({t.id,etaMinutes(t.id,stationId)});
        affectedTripIds.push_back(t.id);
    }
    traffic_.push_back({stationId,delayMinutes,++eventSeq_,simulationClockTime(simElapsedSeconds_),affectedTripIds});
    recordEvent("TRAFFIC_REPORTED","Ghi nhận kẹt xe tại trạm "+stationId+" (+"+std::to_string(delayMinutes)+" phút), cập nhật ETA cho "+std::to_string(affected.size())+" chuyến.","","","",stationId,"TRAFFIC");
    return affected;
}

// Doc va kiem duyet file CSV 6 cot (trip_id,bus_id,route_id,school_code,departure_time,free_seats).
// Kiem tra tung dong: du cot, khong trong, ma truong DHQG-HCM, dinh dang gio, ma xe/tuyen ton tai, ghe hop le [0, capacity], khong trung ma chuyen;
// addTrip() chuan hoa freeSeats ve bus.capacity de giu bat bien khong sinh khach ao (TC73).
// Dong loi duoc bo qua va ghi nhan vao importErrors_ (khong crash).
// Do phuc tap thuc te: O(L_csv * (T + N + U * T^2 * S^2)) voi L_csv la so dong CSV va U <= N la so khach cho chua gan chuyen
// (moi dong hop le goi addTrip() duyet trips_ O(T) va assignUnassignedWaiting() ton O(N + U * T^2 * S^2)).
ImportResult Engine::importCsv(const std::string& csvText){
    ImportResult result;
    std::istringstream in(csvText);
    std::string line;
    int lineNo=0;
    bool first=true;
    while(std::getline(in,line)){
        ++lineNo;
        if(!line.empty()&&line.back()=='\r')line.pop_back();
        if(trim(line).empty())continue;
        auto fields=splitCsvLine(line);
        if(first){
            first=false;
            if(fields.size()==6&&trim(fields[0])=="trip_id"&&trim(fields[3])=="school_code")continue;
        }
        std::string reason;
        if(fields.size()!=6)reason="Thiếu hoặc thừa trường (yêu cầu 6 cột: trip_id,bus_id,route_id,school_code,departure_time,free_seats).";
        else {
            for(auto&f:fields)f=trim(f);
            if(fields[0].empty()||fields[1].empty()||fields[2].empty()||fields[3].empty()||fields[4].empty()||fields[5].empty())
                reason="Có trường dữ liệu bị trống (bao gồm mã trường).";
            else if(!validSchoolCode(fields[3])) reason="Mã trường không tồn tại: "+fields[3]+".";
            else if(!validTime(fields[4])) reason="Sai định dạng thời gian (dùng HH:MM hoặc YYYY-MM-DD HH:MM).";
            else if(!busById(fields[1])) reason="Mã xe không tồn tại.";
            else if(!routeById(fields[2])) reason="Mã tuyến không tồn tại.";
            else {
                try{
                    std::size_t used=0;
                    int seats=std::stoi(fields[5],&used);
                    if(used!=fields[5].size()) reason="Số ghế trống không phải số nguyên.";
                    else {
                        const Bus*b=busById(fields[1]);
                        if(seats<0||seats>b->capacity)reason="Số ghế trống vượt giới hạn.";
                        else {
                            Trip t;t.id=fields[0];t.busId=fields[1];t.routeId=fields[2];t.schoolCode=fields[3];t.departureTime=fields[4];t.freeSeats=seats;
                            if(!addTrip(t,&reason)){}else ++result.imported;
                        }
                    }
                }catch(...){reason="Số ghế trống không phải số nguyên.";}
            }
        }
        if(!reason.empty()){
            ++result.skipped;
            ImportError e{lineNo,line,reason};
            result.errors.push_back(e);
            importErrors_.push_back(e);
        }
    }
    return result;
}
std::vector<QueueEntry> Engine::waitingAt(const std::string& stationId)const{std::vector<QueueEntry> v;for(const auto&e:waiting_)if(e.stationId==stationId)v.push_back(e);
    // waiting_ luon tang dan nghiem ngat theo registrationSeq -> FIFO da dung thu tu, chi can sort cho Priority.
    if(queueMode_==QueueMode::Priority)std::sort(v.begin(),v.end(),[](const auto&a,const auto&b){int pa=std::max(1,a.basePriority-a.boost),pb=std::max(1,b.basePriority-b.boost);return pa!=pb?pa<pb:a.registrationSeq<b.registrationSeq;});
    return v;}
std::vector<Passenger> Engine::passengersOn(const std::string& tripId)const{std::vector<Passenger> v;for(const auto&p:onboard_)if(p.tripId==tripId)v.push_back(p);return v;}
std::string toString(TripStatus s){switch(s){case TripStatus::Scheduled:return"SCHEDULED";case TripStatus::Moving:return"MOVING";case TripStatus::Arrived:return"ARRIVED";case TripStatus::Stopped:return"STOPPED";case TripStatus::Congested:return"CONGESTED";}return"UNKNOWN";}
std::string toString(PersonType t){switch(t){case PersonType::FacultyStaff:return"FACULTY";case PersonType::DisabledStudent:return"DISABLED";case PersonType::FinalYearStudent:return"FINAL_YEAR";case PersonType::OtherStudent:return"STUDENT";}return"UNKNOWN";}
std::string toString(QueueMode m){return m==QueueMode::FIFO?"FIFO":"PRIORITY";}
std::string Engine::stationsJson()const{
    std::ostringstream o;o<<"[";bool first=true;for(const auto&[id,s]:stations_){if(!first)o<<",";first=false;o<<"{\"id\":\""<<jsonEscape(id)<<"\",\"name\":\""<<jsonEscape(s.name)<<"\",\"campus\":\""<<jsonEscape(s.campus)<<"\",\"x\":"<<s.x<<",\"y\":"<<s.y<<",\"waiting\":[";auto q=waitingAt(id);for(std::size_t i=0;i<q.size();++i){if(i)o<<",";const Person*p=personById(q[i].personId);o<<"{\"personId\":\""<<jsonEscape(q[i].personId)<<"\",\"name\":\""<<jsonEscape(p?p->name:"")<<"\",\"assignedTripId\":\""<<jsonEscape(q[i].assignedTripId)<<"\",\"destination\":\""<<jsonEscape(q[i].destinationStationId)<<"\",\"priority\":"<<std::max(1,q[i].basePriority-q[i].boost)<<",\"basePriority\":"<<q[i].basePriority<<",\"boost\":"<<q[i].boost<<"}";}o<<"]}";}o<<"]";return o.str();
}
std::string Engine::dashboardJson()const{
    std::ostringstream o;o<<"{\"mode\":\""<<toString(queueMode_)<<"\",\"automatic\":"<<(autoRun_?"true":"false")<<",\"latestLogSeq\":"<<logSeq_<<",\"simStepCount\":"<<simStepCount_<<",\"simElapsedSeconds\":"<<simElapsedSeconds_<<",\"stations\":"<<stationsJson()<<",\"trips\":[";
    for(std::size_t i=0;i<trips_.size();++i){if(i)o<<",";const auto&t=trips_[i];const Bus*b=busById(t.busId);const Route*r=routeById(t.routeId);std::string current="",next="",startSt="";int nextEta=-1;double progress=0.0;int segmentTotal=0;
        if(r&&!r->stops.empty()){current=r->stops.at(t.currentIndex).stationId;startSt=r->stops.at(std::min(t.startIndex,r->stops.size()-1)).stationId;std::size_t nextIndex=t.currentIndex;if(t.started)nextIndex=(t.currentIndex+1)%r->stops.size();next=r->stops.at(nextIndex).stationId;nextEta=etaMinutes(t.id,next);segmentTotal=t.segmentDurationSeconds>0?t.segmentDurationSeconds:r->stops.at(t.currentIndex).secondsToNext;if((t.status==TripStatus::Moving||t.status==TripStatus::Congested)&&segmentTotal>0)progress=std::clamp(1.0-static_cast<double>(t.secondsToNextStop)/std::max(1,segmentTotal),0.0,1.0);}
        const std::string resolvedEnd=t.endTime.empty()?defaultEndTime(t.departureTime):t.endTime;
        const std::string pendingStr=t.pendingAction==PendingAction::Update?"UPDATE":(t.pendingAction==PendingAction::Delete?"DELETE":"NONE");
        o<<"{\"id\":\""<<jsonEscape(t.id)<<"\",\"busId\":\""<<jsonEscape(t.busId)<<"\",\"fleetNumber\":\""<<jsonEscape(t.busId)<<"\",\"plate\":\""<<jsonEscape(b?b->plate:"")<<"\",\"routeId\":\""<<jsonEscape(t.routeId)<<"\",\"schoolCode\":\""<<jsonEscape(t.schoolCode)<<"\",\"departureTime\":\""<<jsonEscape(t.departureTime)<<"\",\"endTime\":\""<<jsonEscape(resolvedEnd)<<"\",\"startStation\":\""<<jsonEscape(startSt)<<"\",\"pendingAction\":\""<<pendingStr<<"\",\"pendingBusId\":\""<<jsonEscape(t.pendingBusId)<<"\",\"pendingRouteId\":\""<<jsonEscape(t.pendingRouteId)<<"\",\"pendingDepartureTime\":\""<<jsonEscape(t.pendingDepartureTime)<<"\",\"pendingEndTime\":\""<<jsonEscape(t.pendingEndTime)<<"\",\"freeSeats\":"<<t.freeSeats<<",\"capacity\":"<<(b?b->capacity:0)<<",\"status\":\""<<toString(t.status)<<"\",\"currentStation\":\""<<jsonEscape(current)<<"\",\"nextStation\":\""<<jsonEscape(next)<<"\",\"nextEtaMinutes\":"<<nextEta<<",\"dwellRemaining\":"<<t.dwellRemaining<<",\"secondsToNextStop\":"<<t.secondsToNextStop<<",\"segmentDurationSeconds\":"<<segmentTotal<<",\"trafficAffected\":"<<((t.status==TripStatus::Congested||std::any_of(t.delayByStop.begin(),t.delayByStop.end(),[](int delay){return delay>0;}))?"true":"false")<<",\"segmentProgress\":"<<progress<<",\"passengers\":"<<passengersOn(t.id).size()<<",\"completedLaps\":"<<t.completedLaps<<",\"rotationPending\":"<<(t.rotationPending?"true":"false")<<",\"vehicleReplacements\":"<<(b?b->replacementCount:0)<<",\"congestedSegments\":[";
        if(r&&r->stops.size()>=2){
            bool firstSeg=true;
            std::unordered_set<std::string> emittedSegs;
            auto emitSeg=[&](const std::string& fromId,const std::string& toId){
                if(fromId.empty()||toId.empty())return;
                if(!emittedSegs.insert(fromId+"->"+toId).second)return;
                if(!firstSeg)o<<",";
                firstSeg=false;
                o<<"{\"from\":\""<<jsonEscape(fromId)<<"\",\"to\":\""<<jsonEscape(toId)<<"\"}";
            };
            if(t.status==TripStatus::Congested)emitSeg(current,next);
            for(std::size_t k=0;k<r->stops.size();++k){
                const std::string tId=r->stops.at(k).stationId;
                const bool hasQueued=(k<t.delayByStop.size()&&t.delayByStop[k]>0);
                const bool hasActive=activeJamSecondsAt(tId)>0;
                if(hasQueued||hasActive){
                    const std::size_t prevIdx=(k+r->stops.size()-1)%r->stops.size();
                    const std::string fId=r->stops.at(prevIdx).stationId;
                    emitSeg(fId,tId);
                }
            }
        }
        o<<"],\"etas\":[";
        if(r){for(std::size_t k=0;k<r->stops.size();++k){if(k)o<<",";const auto&st=r->stops.at(k);o<<"{\"stationId\":\""<<jsonEscape(st.stationId)<<"\",\"minutes\":"<<etaMinutes(t.id,st.stationId)<<"}";}}
        o<<"]}";
    }
    o<<"],\"buses\":[";for(std::size_t i=0;i<buses_.size();++i){if(i)o<<",";const auto&b=buses_[i];o<<"{\"id\":\""<<jsonEscape(b.id)<<"\",\"plate\":\""<<jsonEscape(b.plate)<<"\",\"capacity\":"<<b.capacity<<",\"replacementCount\":"<<b.replacementCount<<",\"platePool\":[";for(std::size_t k=0;k<b.replacementPlates.size();++k){if(k)o<<",";o<<"\""<<jsonEscape(b.replacementPlates[k])<<"\"";}o<<"]}";}
    o<<"],\"routes\":[";for(std::size_t i=0;i<routes_.size();++i){if(i)o<<",";const auto&r=routes_[i];o<<"{\"id\":\""<<jsonEscape(r.id)<<"\",\"name\":\""<<jsonEscape(r.name)<<"\",\"stops\":[";for(std::size_t k=0;k<r.stops.size();++k){if(k)o<<",";o<<"\""<<jsonEscape(r.stops.at(k).stationId)<<"\"";}o<<"]}";}
    o<<"],\"people\":[";for(std::size_t i=0;i<people_.size();++i){if(i)o<<",";const auto&p=people_[i];o<<"{\"id\":\""<<jsonEscape(p.id)<<"\",\"name\":\""<<jsonEscape(p.name)<<"\",\"type\":\""<<toString(p.type)<<"\"}";}
    o<<"],\"waitingCount\":"<<waiting_.size()<<",\"onboardCount\":"<<onboard_.size()<<",\"trafficCount\":"<<traffic_.size()<<",\"importErrors\":"<<importErrors_.size()<<"}";return o.str();
}

std::string Engine::logsJson(std::uint64_t sinceSeq)const{
    std::ostringstream o;
    o<<"{\"latestSeq\":"<<logSeq_<<",\"autoRun\":"<<(autoRun_?"true":"false")<<",\"simStepCount\":"<<simStepCount_<<",\"events\":[";
    bool firstEvent=true;
    for(const auto& ev:simEvents_){
        if(ev.seq<=sinceSeq)continue;
        if(!firstEvent)o<<",";
        firstEvent=false;
        o<<"{\"seq\":"<<ev.seq
         <<",\"timestamp\":\""<<jsonEscape(ev.timestamp)<<"\""
         <<",\"type\":\""<<jsonEscape(ev.type)<<"\""
         <<",\"tripId\":\""<<jsonEscape(ev.tripId)<<"\""
         <<",\"busId\":\""<<jsonEscape(ev.busId)<<"\""
         <<",\"routeId\":\""<<jsonEscape(ev.routeId)<<"\""
         <<",\"stationId\":\""<<jsonEscape(ev.stationId)<<"\""
         <<",\"message\":\""<<jsonEscape(ev.message)<<"\""
         <<",\"status\":\""<<jsonEscape(ev.status)<<"\"}";
    }
    o<<"],\"traffic\":[";
    for(std::size_t i=0;i<traffic_.size();++i){
        if(i)o<<",";
        o<<"{\"seq\":"<<traffic_[i].eventSeq
         <<",\"timestamp\":\""<<jsonEscape(traffic_[i].timestamp)<<"\""
         <<",\"stationId\":\""<<jsonEscape(traffic_[i].stationId)<<"\""
         <<",\"delayMinutes\":"<<traffic_[i].delayMinutes
         <<",\"affectedCount\":"<<traffic_[i].affectedTrips.size()
         <<",\"affectedTrips\":[";
        for(std::size_t k=0;k<traffic_[i].affectedTrips.size();++k){
            if(k)o<<",";
            o<<"\""<<jsonEscape(traffic_[i].affectedTrips[k])<<"\"";
        }
        o<<"]}";
    }
    o<<"],\"importErrors\":[";
    for(std::size_t i=0;i<importErrors_.size();++i){if(i)o<<",";o<<"{\"line\":"<<importErrors_[i].line<<",\"raw\":\""<<jsonEscape(importErrors_[i].raw)<<"\",\"reason\":\""<<jsonEscape(importErrors_[i].reason)<<"\"}";}
    o<<"]}";
    return o.str();
}

std::string Engine::trafficLogJson()const{
    std::ostringstream o;
    o<<"{\"count\":"<<traffic_.size()<<",\"incidents\":[";
    for(std::size_t i=0;i<traffic_.size();++i){
        if(i)o<<",";
        const auto& ev=traffic_[i];
        o<<"{\"seq\":"<<ev.eventSeq
         <<",\"timestamp\":\""<<jsonEscape(ev.timestamp)<<"\""
         <<",\"stationId\":\""<<jsonEscape(ev.stationId)<<"\""
         <<",\"delayMinutes\":"<<ev.delayMinutes
         <<",\"affectedCount\":"<<ev.affectedTrips.size()
         <<",\"affectedTrips\":[";
        for(std::size_t k=0;k<ev.affectedTrips.size();++k){
            if(k)o<<",";
            o<<"\""<<jsonEscape(ev.affectedTrips[k])<<"\"";
        }
        o<<"]}";
    }
    o<<"]}";
    return o.str();
}

bool seedDemoData(Engine& e,std::string* error,const std::string& scenario){
    if(scenario!="normal" && scenario!="priority" && scenario!="starvation"){if(error)*error="Kịch bản không hợp lệ.";return false;}
    auto ok=[&](bool b,const std::string& what){if(!b&&error&&error->empty())*error=what;return b;};
    struct S { const char* id; const char* name; double x; double y; const char* campus; };
    // Five campus buildings arranged as a clean closed loop (A-B-C-D-E).
    const std::vector<S> stations={
        {"A","Giảng đường A",160,110,"Khuôn viên phía Tây"},
        {"B","Giảng đường B",490,55,"Khuôn viên phía Bắc"},
        {"C","Tòa nhà C",820,130,"Khuôn viên phía Đông"},
        {"D","Giảng đường D",680,345,"Khuôn viên Đông Nam"},
        {"E","Tòa nhà E",260,335,"Khuôn viên Tây Nam"}
    };
    for(const auto& s:stations)if(!ok(e.addStation({s.id,s.name,s.campus,s.x,s.y},error),s.id))return false;

    auto stops=[](std::initializer_list<const char*> ids){std::vector<Stop> out;int n=0;for(const char* id:ids){const int seconds=6+(n%4)*2;out.push_back({id,1,seconds});++n;}return out;};
    // Three closed routes covering the 5-building loop.
    const std::vector<std::pair<std::string,std::vector<Stop>>> routes={
        {"C01",stops({"A","B","C","D","E"})},
        {"C02",stops({"B","C","D","E"})},
        {"C03",stops({"A","B","E"})}
    };
    const std::vector<std::string> routeNames={
        "Vòng Toàn Khuôn Viên","Vòng Đông - Trung tâm","Vòng Tây - Bắc"
    };
    for(std::size_t i=0;i<routes.size();++i)
        if(!ok(e.addRoute(routes[i].first,routeNames[i],routes[i].second,error),routes[i].first))return false;

    struct TripSeed { const char* trip; const char* bus; const char* route; std::size_t start; const char* plate; };
    // Five active buses/trips distributed cleanly across the three routes (2 + 2 + 1).
    const std::vector<TripSeed> fleet={
        {"CX-01","CX01","C01",0,"60B-100.01"},
        {"CX-02","CX02","C01",2,"60B-100.02"},
        {"CX-03","CX03","C02",1,"60B-100.03"},
        {"CX-04","CX04","C02",3,"60B-100.04"},
        {"CX-05","CX05","C03",1,"60B-100.05"}
    };
    for(const auto& item:fleet){
        Bus b;b.id=item.bus;b.plate=item.plate;b.capacity=25;
        const std::string plate=item.plate;
        const std::string suffix=plate.substr(plate.size()-2);
        b.replacementPlates={item.plate,std::string("60B-400.")+suffix,std::string("60B-500.")+suffix,std::string("60B-600.")+suffix};
        if(!ok(e.addBus(b,error),item.bus))return false;
        if(scenario!="normal" && std::string(item.trip)!="CX-01" && !(scenario=="starvation" && std::string(item.trip)=="CX-02"))continue;
        Trip t;t.id=item.trip;t.busId=item.bus;t.routeId=item.route;t.departureTime="05:00";t.endTime="21:00";t.freeSeats=25;t.currentIndex=(scenario=="starvation" && std::string(item.trip)=="CX-02")?4:item.start;
        if(!ok(e.addTrip(t,error),item.trip))return false;
    }
    // Spare vehicles remain available for CSV imports and manual expansion.
    for(int i=11;i<=13;++i){
        Bus spare;spare.id="CX"+std::to_string(i);spare.plate="60B-100."+std::to_string(i);spare.capacity=25;spare.replacementPlates={spare.plate,"60B-200."+std::to_string(i),"60B-300."+std::to_string(i)};
        if(!ok(e.addBus(spare,error),spare.id))return false;
    }

    // Dedicated fixtures: real passengers occupy seats; no artificial free-seat edits.
    if(scenario!="normal"){
        e.setQueueMode(QueueMode::Priority);
        e.startAllScheduledTrips();
        for(const auto& trip:e.trips()){
            int count=trip.id=="CX-01"?23:24;
            for(int i=1;i<=count;++i){
                Person p;p.id="ON-"+trip.id+"-"+std::to_string(i);p.name="Khách trên xe "+std::to_string(i);
                if(!e.addPerson(p,error)||!e.preloadPassenger(p.id,trip.id,"C",error))return false;
            }
        }
        const std::vector<Person> demo={
            {"DEMO-01","SV thường đến trước",PersonType::OtherStudent},
            {"DEMO-02","SV thường đến sau",PersonType::OtherStudent},
            {"DEMO-03","SV khuyết tật",PersonType::DisabledStudent},
            {"DEMO-04","Giảng viên",PersonType::FacultyStaff}
        };
        for(const auto& p:demo)if(!e.addPerson(p,error)||!e.registerWaiting(p.id,"B",error,"C"))return false;
        e.setAutoRun(false);
        return true;
    }

    const std::vector<std::string> firstNames={"An","Bình","Chi","Dũng","Giang","Hà","Khánh","Linh","Minh","Nam","Phúc","Quân","Trang","Uyên","Việt","Yến"};
    const std::vector<std::string> lastNames={"Nguyễn","Trần","Lê","Phạm","Hoàng","Vũ","Đặng","Bùi","Đỗ","Hồ"};
    for(std::size_t i=0;i<25;++i){
        Person p;p.id="SV-ON-"+std::to_string(i+1);p.name=lastNames[i%lastNames.size()] + " " + firstNames[i%firstNames.size()];
        if(i%17==0)p.type=PersonType::FacultyStaff;else if(i%13==0){p.type=PersonType::DisabledStudent;p.disabled=true;}else if(i%7==0){p.type=PersonType::FinalYearStudent;p.finalYear=true;}else p.type=PersonType::OtherStudent;
        if(!ok(e.addPerson(p,error),p.id))return false;
    }
    for(std::size_t i=0;i<30;++i){
        Person p;p.id="SV-WAIT-"+std::to_string(i+1);p.name=lastNames[(i+3)%lastNames.size()] + " " + firstNames[(i+5)%firstNames.size()];
        if(i%19==0)p.type=PersonType::FacultyStaff;else if(i%15==0){p.type=PersonType::DisabledStudent;p.disabled=true;}else if(i%8==0){p.type=PersonType::FinalYearStudent;p.finalYear=true;}else p.type=PersonType::OtherStudent;
        if(!ok(e.addPerson(p,error),p.id))return false;
    }

    if(e.startAllScheduledTrips()!=static_cast<int>(fleet.size())){if(error)*error="Không thể khởi động toàn bộ đội xe mẫu.";return false;}
    // Preload five passengers on each vehicle (25 onboard total, 100 free seats across 5 buses).
    for(std::size_t busIndex=0;busIndex<fleet.size();++busIndex){
        const auto& item=fleet[busIndex];const Route* route=nullptr;for(const auto& candidate:e.routes())if(candidate.id==item.route){route=&candidate;break;}
        if(!route||route->stops.size()<3)return false;
        for(std::size_t p=0;p<5;++p){
            const std::size_t offset=1+(p%(route->stops.size()-1));
            const std::size_t dest=(item.start+offset)%route->stops.size();
            const std::string personId="SV-ON-"+std::to_string(busIndex*5+p+1);
            if(!ok(e.preloadPassenger(personId,item.trip,route->stops.at(dest).stationId,error),personId))return false;
        }
    }

    const std::vector<std::string> stationOrder={"A","B","C","D","E"};
    for(std::size_t i=0;i<30;++i){
        const std::string personId="SV-WAIT-"+std::to_string(i+1);
        const std::string stationId=stationOrder[i%stationOrder.size()];
        if(!ok(e.registerWaiting(personId,stationId,error),personId))return false;
    }
    return true;
}

} // namespace bus

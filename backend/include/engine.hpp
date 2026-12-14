#pragma once
#include "structures.hpp"
#include <cstdint>
#include <map>
#include <random>
#include <string>
#include <vector>

namespace bus {

enum class QueueMode { FIFO, Priority };
enum class TripStatus { Scheduled, Moving, Arrived, Stopped, Congested };
enum class PendingAction { None = 0, Update = 1, Delete = 2 };
enum class PersonType { FacultyStaff, DisabledStudent, FinalYearStudent, OtherStudent };

struct Station { std::string id, name, campus; double x = 0.0, y = 0.0; };
struct Stop { std::string stationId; int minutesToNext = 1; int secondsToNext = 0; };
struct Route { std::string id, name; CircularLinkedList<Stop> stops; };
struct Bus {
    std::string id, plate;
    int capacity = 25;
    std::vector<std::string> replacementPlates;
    std::size_t plateCursor = 0;
    int replacementCount = 0;
};
struct Trip {
    std::string id, busId, routeId, departureTime, endTime, schoolCode;
    int freeSeats = 0;
    TripStatus status = TripStatus::Scheduled;
    std::size_t currentIndex = 0;
    std::size_t startIndex = 0;
    int secondsToNextStop = 0;
    int segmentDurationSeconds = 0;
    int dwellRemaining = 0;
    int lastDwellSeconds = 0;
    bool started = false;
    bool rotationPending = false;
    int completedLaps = 0;
    std::vector<int> delayByStop;
    PendingAction pendingAction = PendingAction::None;
    std::string pendingBusId, pendingRouteId, pendingDepartureTime, pendingEndTime;
};
struct Person { std::string id, name; PersonType type = PersonType::OtherStudent; bool disabled = false, finalYear = false; };
struct QueueEntry { std::string personId, stationId, assignedTripId, destinationStationId; int basePriority = 4, boost = 0; std::uint64_t registrationSeq = 0; };
struct Passenger { std::string personId, tripId, destinationStationId; };
struct TrafficEvent {
    std::string stationId;
    int delayMinutes = 0;
    std::uint64_t eventSeq = 0;
    std::string timestamp;
    std::vector<std::string> affectedTrips;
};
struct SimEvent {
    std::uint64_t seq = 0;
    std::string timestamp;
    std::string type;
    std::string tripId;
    std::string busId;
    std::string routeId;
    std::string stationId;
    std::string message;
    std::string status;
};
struct ImportError { int line = 0; std::string raw, reason; };
struct ImportResult { int imported = 0, skipped = 0; std::vector<ImportError> errors; };
struct EtaResult { std::string tripId; int minutes = 0; };

class SqliteStore;
class Engine {
    friend class SqliteStore;
    std::map<std::string, Station> stations_;
    std::vector<Route> routes_;
    std::vector<Bus> buses_;
    std::vector<Trip> trips_;
    std::vector<Person> people_;
    std::vector<QueueEntry> waiting_;
    std::vector<Passenger> onboard_;
    std::vector<TrafficEvent> traffic_;
    std::map<std::string, int> activeStationJamSeconds_;
    std::vector<SimEvent> simEvents_;
    std::vector<ImportError> importErrors_;
    ChainedHashMap<std::string, std::size_t> tripIndex_{127};
    ChainedHashMap<std::string, std::size_t> busIndex_{127};
    ChainedHashMap<std::string, std::size_t> routeIndex_{31};
    ChainedHashMap<std::string, std::size_t> personIndex_{127};
    QueueMode queueMode_ = QueueMode::Priority;
    bool autoRun_ = false;
    std::uint64_t simElapsedSeconds_ = 0;
    std::uint64_t registrationSeq_ = 0, eventSeq_ = 0, logSeq_ = 0, simStepCount_ = 0;
    std::mt19937 rng_;

    Route* routeById(const std::string& id);
    const Route* routeById(const std::string& id) const;
    Bus* busById(const std::string& id);
    const Bus* busById(const std::string& id) const;
    Trip* tripById(const std::string& id);
    const Trip* tripById(const std::string& id) const;
    Person* personById(const std::string& id);
    const Person* personById(const std::string& id) const;
    int priorityFor(const Person& p) const;
    std::vector<std::size_t> eligibleTripIndices(const std::string& stationId, const std::string& excludeTrip = "") const;
    bool assignEntry(QueueEntry& entry, const std::string& excludeTrip = "");
    void assignUnassignedWaiting();
    void processCurrentStop(Trip& trip, bool allowBoarding = true, bool reassignWhenBlocked = true);
    bool applyTripUpdateImmediate(const std::string& id, const Trip& updated, std::string* error = nullptr, bool recordReschedule = true);
    bool applyTripDeleteImmediate(const std::string& id, std::string* error = nullptr, bool returnOnboardToQueue = false, const std::string& returnStation = "");
    bool handleReturnToDepot(const std::string& tripId, const std::string& arrivedStation);
    void rebuildIndices();
    void rotateBusVehicle(const std::string& busId);
    int offsetToStop(const Trip& trip, std::size_t stopIndex) const;
    int activeJamSecondsAt(const std::string& stationId) const;
    void recordEvent(const std::string& type, const std::string& message,
                     const std::string& tripId = "", const std::string& busId = "",
                     const std::string& routeId = "", const std::string& stationId = "",
                     const std::string& status = "");
public:
    explicit Engine(std::uint32_t seed = 20261109);
    bool addStation(const Station& station, std::string* error = nullptr);
    bool addRoute(const std::string& id, const std::string& name, const std::vector<Stop>& stops, std::string* error = nullptr);
    // Migrate the known V7 demo route topology in-place while preserving trips/passengers.
    // Returns true only when the legacy built-in route set was migrated.
    bool migrateLegacyDemoRoutes(std::string* error = nullptr);
    bool addBus(const Bus& bus, std::string* error = nullptr);
    bool addTrip(const Trip& trip, std::string* error = nullptr);
    bool updateTrip(const std::string& id, const Trip& updated, std::string* error = nullptr);
    bool deleteTrip(const std::string& id, std::string* error = nullptr);
    bool addPerson(const Person& person, std::string* error = nullptr);
    bool registerWaiting(const std::string& personId, const std::string& stationId, std::string* error = nullptr, const std::string& destination = "");
    bool preloadPassenger(const std::string& personId, const std::string& tripId, const std::string& destinationStationId, std::string* error = nullptr);
    bool cancelWaiting(const std::string& personId);
    void setQueueMode(QueueMode mode) { queueMode_ = mode; }
    QueueMode queueMode() const { return queueMode_; }
    void setAutoRun(bool enabled);
    bool autoRun() const { return autoRun_; }
    std::uint64_t latestLogSeq() const { return logSeq_; }
    std::uint64_t simStepCount() const { return simStepCount_; }
    bool startTrip(const std::string& tripId, std::string* error = nullptr);
    int startAllScheduledTrips();
    bool arriveAtNextStation(const std::string& tripId, std::string* error = nullptr);
    void tickSeconds(int seconds, bool reportStep = true);
    std::vector<EtaResult> reportTraffic(const std::string& stationId, int delayMinutes, std::string* error = nullptr);
    int etaMinutes(const std::string& tripId, const std::string& stationId) const;
    ImportResult importCsv(const std::string& csvText);
    std::vector<QueueEntry> waitingAt(const std::string& stationId) const;
    std::vector<Passenger> passengersOn(const std::string& tripId) const;
    const Trip* findTrip(const std::string& id) const { return tripById(id); }
    const Person* findPerson(const std::string& id) const { return personById(id); }
    const std::map<std::string, Station>& stations() const { return stations_; }
    const std::vector<Route>& routes() const { return routes_; }
    const std::vector<Bus>& buses() const { return buses_; }
    const std::vector<Trip>& trips() const { return trips_; }
    const std::vector<Person>& people() const { return people_; }
    const std::vector<QueueEntry>& waiting() const { return waiting_; }
    const std::vector<Passenger>& onboard() const { return onboard_; }
    const std::vector<TrafficEvent>& trafficEvents() const { return traffic_; }
    const std::vector<SimEvent>& simEvents() const { return simEvents_; }
    const std::vector<ImportError>& importErrors() const { return importErrors_; }
    std::string dashboardJson() const;
    std::string stationsJson() const;
    std::string logsJson(std::uint64_t sinceSeq = 0) const;
    std::string trafficLogJson() const;
    static bool validTime(const std::string& value);
    static std::string defaultEndTime(const std::string& departureTime);
    static const std::string& defaultSchoolCode();
    static bool validSchoolCode(const std::string& value);
};

class SqliteStore {
public:
    static bool save(const Engine& engine, const std::string& path, std::string* error = nullptr);
    static bool load(Engine& engine, const std::string& path, std::string* error = nullptr);
};

bool seedDemoData(Engine& engine, std::string* error = nullptr, const std::string& scenario = "normal");
std::string toString(TripStatus status);
std::string toString(PersonType type);
std::string toString(QueueMode mode);

} // namespace bus

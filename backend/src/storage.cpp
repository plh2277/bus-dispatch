#include "engine.hpp"
#include <sqlite3.h>
#include <memory>
#include <sstream>

namespace bus {
namespace {
struct Db { sqlite3* p=nullptr; ~Db(){if(p)sqlite3_close(p);} };
struct Stmt { sqlite3_stmt* p=nullptr; ~Stmt(){if(p)sqlite3_finalize(p);} };
bool exec(sqlite3* db,const char* sql,std::string* error){char* msg=nullptr;int rc=sqlite3_exec(db,sql,nullptr,nullptr,&msg);if(rc!=SQLITE_OK){if(error)*error=msg?msg:sqlite3_errmsg(db);sqlite3_free(msg);return false;}return true;}
bool prepare(sqlite3* db,const char* sql,Stmt& s,std::string* error){int rc=sqlite3_prepare_v2(db,sql,-1,&s.p,nullptr);if(rc!=SQLITE_OK){if(error)*error=sqlite3_errmsg(db);return false;}return true;}
void text(sqlite3_stmt*s,int i,const std::string&v){sqlite3_bind_text(s,i,v.c_str(),static_cast<int>(v.size()),SQLITE_TRANSIENT);}
void integer(sqlite3_stmt*s,int i,int v){sqlite3_bind_int(s,i,v);}
void int64(sqlite3_stmt*s,int i,sqlite3_int64 v){sqlite3_bind_int64(s,i,v);}
std::string col(sqlite3_stmt*s,int i){const unsigned char*p=sqlite3_column_text(s,i);return p?reinterpret_cast<const char*>(p):"";}
std::string join(const std::vector<std::string>& values){std::ostringstream out;for(std::size_t i=0;i<values.size();++i){if(i)out<<"|";out<<values[i];}return out.str();}
std::vector<std::string> split(const std::string& value){std::vector<std::string> out;std::istringstream in(value);std::string item;while(std::getline(in,item,'|'))if(!item.empty())out.push_back(item);return out;}
bool hasColumn(sqlite3* db,const char* table,const char* column){std::string sql=std::string("PRAGMA table_info(")+table+")";Stmt q;if(sqlite3_prepare_v2(db,sql.c_str(),-1,&q.p,nullptr)!=SQLITE_OK)return false;while(sqlite3_step(q.p)==SQLITE_ROW)if(col(q.p,1)==column)return true;return false;}
bool hasTable(sqlite3* db,const char* table){Stmt q;if(sqlite3_prepare_v2(db,"SELECT name FROM sqlite_master WHERE type='table' AND name=?",-1,&q.p,nullptr)!=SQLITE_OK)return false;text(q.p,1,table);return sqlite3_step(q.p)==SQLITE_ROW;}
bool ensureColumn(sqlite3* db,const char* table,const char* column,const char* declaration,std::string* error){if(hasColumn(db,table,column))return true;std::string sql=std::string("ALTER TABLE ")+table+" ADD COLUMN "+declaration;return exec(db,sql.c_str(),error);}
}

bool SqliteStore::save(const Engine& e,const std::string& path,std::string* error){
    Db db; if(sqlite3_open(path.c_str(),&db.p)!=SQLITE_OK){if(error)*error=db.p?sqlite3_errmsg(db.p):"Không mở được SQLite.";return false;}
    sqlite3_busy_timeout(db.p,5000);
    if(!exec(db.p,"PRAGMA journal_mode=WAL;PRAGMA synchronous=NORMAL;PRAGMA foreign_keys=ON;",error))return false;
    const char* schema=R"SQL(
CREATE TABLE IF NOT EXISTS stations(id TEXT PRIMARY KEY,name TEXT NOT NULL,campus TEXT,x REAL NOT NULL DEFAULT 0,y REAL NOT NULL DEFAULT 0);
CREATE TABLE IF NOT EXISTS routes(id TEXT PRIMARY KEY,name TEXT NOT NULL);
CREATE TABLE IF NOT EXISTS route_stops(route_id TEXT NOT NULL,seq INTEGER NOT NULL,station_id TEXT NOT NULL,minutes_to_next INTEGER NOT NULL CHECK(minutes_to_next>0),seconds_to_next INTEGER NOT NULL DEFAULT 60 CHECK(seconds_to_next>0),PRIMARY KEY(route_id,seq),FOREIGN KEY(route_id) REFERENCES routes(id) ON DELETE CASCADE,FOREIGN KEY(station_id) REFERENCES stations(id));
CREATE TABLE IF NOT EXISTS buses(id TEXT PRIMARY KEY,plate TEXT NOT NULL,capacity INTEGER NOT NULL CHECK(capacity>0),plate_pool TEXT NOT NULL DEFAULT '',plate_cursor INTEGER NOT NULL DEFAULT 0,replacement_count INTEGER NOT NULL DEFAULT 0);
CREATE TABLE IF NOT EXISTS trips(id TEXT PRIMARY KEY,bus_id TEXT NOT NULL,route_id TEXT NOT NULL,departure_time TEXT NOT NULL,end_time TEXT NOT NULL DEFAULT '',free_seats INTEGER NOT NULL CHECK(free_seats>=0),status INTEGER NOT NULL,current_index INTEGER NOT NULL,seconds_to_next INTEGER NOT NULL,segment_duration INTEGER NOT NULL DEFAULT 0,dwell_remaining INTEGER NOT NULL,last_dwell INTEGER NOT NULL,started INTEGER NOT NULL,rotation_pending INTEGER NOT NULL DEFAULT 0,completed_laps INTEGER NOT NULL DEFAULT 0,start_index INTEGER NOT NULL DEFAULT 0,school_code TEXT NOT NULL DEFAULT 'DHQG-HCM',pending_action INTEGER NOT NULL DEFAULT 0,pending_bus_id TEXT NOT NULL DEFAULT '',pending_route_id TEXT NOT NULL DEFAULT '',pending_departure_time TEXT NOT NULL DEFAULT '',pending_end_time TEXT NOT NULL DEFAULT '',FOREIGN KEY(bus_id) REFERENCES buses(id),FOREIGN KEY(route_id) REFERENCES routes(id));
CREATE TABLE IF NOT EXISTS trip_delays(trip_id TEXT NOT NULL,stop_index INTEGER NOT NULL,minutes INTEGER NOT NULL CHECK(minutes>=0),PRIMARY KEY(trip_id,stop_index),FOREIGN KEY(trip_id) REFERENCES trips(id) ON DELETE CASCADE);
CREATE TABLE IF NOT EXISTS persons(id TEXT PRIMARY KEY,name TEXT NOT NULL,type INTEGER NOT NULL,disabled INTEGER NOT NULL,final_year INTEGER NOT NULL);
CREATE TABLE IF NOT EXISTS waiting(person_id TEXT PRIMARY KEY,station_id TEXT NOT NULL,assigned_trip_id TEXT,destination_id TEXT,base_priority INTEGER NOT NULL,boost INTEGER NOT NULL,registration_seq INTEGER NOT NULL UNIQUE,FOREIGN KEY(person_id) REFERENCES persons(id),FOREIGN KEY(station_id) REFERENCES stations(id));
CREATE TABLE IF NOT EXISTS onboard(person_id TEXT PRIMARY KEY,trip_id TEXT NOT NULL,destination_id TEXT NOT NULL,FOREIGN KEY(person_id) REFERENCES persons(id),FOREIGN KEY(trip_id) REFERENCES trips(id),FOREIGN KEY(destination_id) REFERENCES stations(id));
CREATE TABLE IF NOT EXISTS traffic(seq INTEGER PRIMARY KEY,station_id TEXT NOT NULL,delay_minutes INTEGER NOT NULL CHECK(delay_minutes>0),timestamp TEXT NOT NULL DEFAULT '',affected_trips TEXT NOT NULL DEFAULT '',FOREIGN KEY(station_id) REFERENCES stations(id));
CREATE TABLE IF NOT EXISTS active_jams(station_id TEXT PRIMARY KEY,remaining_seconds INTEGER NOT NULL CHECK(remaining_seconds>0),FOREIGN KEY(station_id) REFERENCES stations(id));
CREATE TABLE IF NOT EXISTS import_errors(seq INTEGER PRIMARY KEY,line INTEGER NOT NULL,raw TEXT NOT NULL,reason TEXT NOT NULL);
CREATE TABLE IF NOT EXISTS settings(id INTEGER PRIMARY KEY CHECK(id=1),queue_mode INTEGER NOT NULL,registration_seq INTEGER NOT NULL,event_seq INTEGER NOT NULL,auto_run INTEGER NOT NULL DEFAULT 1,sim_step INTEGER NOT NULL DEFAULT 0,sim_elapsed INTEGER NOT NULL DEFAULT 0);
)SQL";
    if(!exec(db.p,schema,error))return false;
    if(!ensureColumn(db.p,"stations","x","x REAL NOT NULL DEFAULT 0",error)||!ensureColumn(db.p,"stations","y","y REAL NOT NULL DEFAULT 0",error)||
       !ensureColumn(db.p,"route_stops","seconds_to_next","seconds_to_next INTEGER NOT NULL DEFAULT 60",error)||
       !ensureColumn(db.p,"buses","plate_pool","plate_pool TEXT NOT NULL DEFAULT ''",error)||!ensureColumn(db.p,"buses","plate_cursor","plate_cursor INTEGER NOT NULL DEFAULT 0",error)||!ensureColumn(db.p,"buses","replacement_count","replacement_count INTEGER NOT NULL DEFAULT 0",error)||
       !ensureColumn(db.p,"trips","segment_duration","segment_duration INTEGER NOT NULL DEFAULT 0",error)||
       !ensureColumn(db.p,"trips","rotation_pending","rotation_pending INTEGER NOT NULL DEFAULT 0",error)||!ensureColumn(db.p,"trips","completed_laps","completed_laps INTEGER NOT NULL DEFAULT 0",error)||
       !ensureColumn(db.p,"trips","start_index","start_index INTEGER NOT NULL DEFAULT 0",error)||
       !ensureColumn(db.p,"trips","school_code","school_code TEXT NOT NULL DEFAULT 'DHQG-HCM'",error)||
       !ensureColumn(db.p,"trips","end_time","end_time TEXT NOT NULL DEFAULT ''",error)||
       !ensureColumn(db.p,"trips","pending_action","pending_action INTEGER NOT NULL DEFAULT 0",error)||
       !ensureColumn(db.p,"trips","pending_bus_id","pending_bus_id TEXT NOT NULL DEFAULT ''",error)||
       !ensureColumn(db.p,"trips","pending_route_id","pending_route_id TEXT NOT NULL DEFAULT ''",error)||
       !ensureColumn(db.p,"trips","pending_departure_time","pending_departure_time TEXT NOT NULL DEFAULT ''",error)||
       !ensureColumn(db.p,"trips","pending_end_time","pending_end_time TEXT NOT NULL DEFAULT ''",error)||
       !ensureColumn(db.p,"settings","auto_run","auto_run INTEGER NOT NULL DEFAULT 1",error)||
       !ensureColumn(db.p,"settings","sim_step","sim_step INTEGER NOT NULL DEFAULT 0",error)||
       !ensureColumn(db.p,"settings","sim_elapsed","sim_elapsed INTEGER NOT NULL DEFAULT 0",error)||
       !ensureColumn(db.p,"traffic","timestamp","timestamp TEXT NOT NULL DEFAULT ''",error)||
       !ensureColumn(db.p,"traffic","affected_trips","affected_trips TEXT NOT NULL DEFAULT ''",error))return false;
    if(!exec(db.p,"BEGIN IMMEDIATE;",error))return false;
    if(!exec(db.p,"DELETE FROM onboard;DELETE FROM waiting;DELETE FROM trip_delays;DELETE FROM active_jams;DELETE FROM traffic;DELETE FROM import_errors;DELETE FROM trips;DELETE FROM route_stops;DELETE FROM routes;DELETE FROM buses;DELETE FROM persons;DELETE FROM stations;DELETE FROM settings;",error)){exec(db.p,"ROLLBACK;",nullptr);return false;}
    auto fail=[&](){exec(db.p,"ROLLBACK;",nullptr);return false;};
    auto runText=[&](const char*sql,const std::vector<std::string>& vals){Stmt s;if(!prepare(db.p,sql,s,error))return false;for(std::size_t i=0;i<vals.size();++i)text(s.p,static_cast<int>(i+1),vals[i]);if(sqlite3_step(s.p)!=SQLITE_DONE){if(error)*error=sqlite3_errmsg(db.p);return false;}return true;};
    for(const auto&[id,s]:e.stations_){Stmt q;if(!prepare(db.p,"INSERT INTO stations(id,name,campus,x,y) VALUES(?,?,?,?,?)",q,error))return fail();text(q.p,1,s.id);text(q.p,2,s.name);text(q.p,3,s.campus);sqlite3_bind_double(q.p,4,s.x);sqlite3_bind_double(q.p,5,s.y);if(sqlite3_step(q.p)!=SQLITE_DONE){if(error)*error=sqlite3_errmsg(db.p);return fail();}}
    for(const auto&r:e.routes_){if(!runText("INSERT INTO routes VALUES(?,?)",{r.id,r.name}))return fail();auto stops=r.stops.toVector();for(std::size_t i=0;i<stops.size();++i){Stmt q;if(!prepare(db.p,"INSERT INTO route_stops(route_id,seq,station_id,minutes_to_next,seconds_to_next) VALUES(?,?,?,?,?)",q,error))return fail();text(q.p,1,r.id);integer(q.p,2,static_cast<int>(i));text(q.p,3,stops[i].stationId);integer(q.p,4,stops[i].minutesToNext);integer(q.p,5,stops[i].secondsToNext);if(sqlite3_step(q.p)!=SQLITE_DONE){if(error)*error=sqlite3_errmsg(db.p);return fail();}}}
    for(const auto&b:e.buses_){Stmt s;if(!prepare(db.p,"INSERT INTO buses(id,plate,capacity,plate_pool,plate_cursor,replacement_count) VALUES(?,?,?,?,?,?)",s,error))return fail();text(s.p,1,b.id);text(s.p,2,b.plate);integer(s.p,3,b.capacity);text(s.p,4,join(b.replacementPlates));integer(s.p,5,static_cast<int>(b.plateCursor));integer(s.p,6,b.replacementCount);if(sqlite3_step(s.p)!=SQLITE_DONE){if(error)*error=sqlite3_errmsg(db.p);return fail();}}
    for(const auto&t:e.trips_){Stmt s;if(!prepare(db.p,"INSERT INTO trips(id,bus_id,route_id,departure_time,end_time,free_seats,status,current_index,seconds_to_next,segment_duration,dwell_remaining,last_dwell,started,rotation_pending,completed_laps,start_index,school_code,pending_action,pending_bus_id,pending_route_id,pending_departure_time,pending_end_time) VALUES(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",s,error))return fail();text(s.p,1,t.id);text(s.p,2,t.busId);text(s.p,3,t.routeId);text(s.p,4,t.departureTime);text(s.p,5,t.endTime.empty()?Engine::defaultEndTime(t.departureTime):t.endTime);integer(s.p,6,t.freeSeats);integer(s.p,7,static_cast<int>(t.status));integer(s.p,8,static_cast<int>(t.currentIndex));integer(s.p,9,t.secondsToNextStop);integer(s.p,10,t.segmentDurationSeconds);integer(s.p,11,t.dwellRemaining);integer(s.p,12,t.lastDwellSeconds);integer(s.p,13,t.started?1:0);integer(s.p,14,t.rotationPending?1:0);integer(s.p,15,t.completedLaps);integer(s.p,16,static_cast<int>(t.startIndex));text(s.p,17,t.schoolCode.empty()?Engine::defaultSchoolCode():t.schoolCode);integer(s.p,18,static_cast<int>(t.pendingAction));text(s.p,19,t.pendingBusId);text(s.p,20,t.pendingRouteId);text(s.p,21,t.pendingDepartureTime);text(s.p,22,t.pendingEndTime);if(sqlite3_step(s.p)!=SQLITE_DONE){if(error)*error=sqlite3_errmsg(db.p);return fail();}
        for(std::size_t i=0;i<t.delayByStop.size();++i)if(t.delayByStop[i]){Stmt d;if(!prepare(db.p,"INSERT INTO trip_delays VALUES(?,?,?)",d,error))return fail();text(d.p,1,t.id);integer(d.p,2,static_cast<int>(i));integer(d.p,3,t.delayByStop[i]);if(sqlite3_step(d.p)!=SQLITE_DONE){if(error)*error=sqlite3_errmsg(db.p);return fail();}}
    }
    for(const auto&p:e.people_){Stmt s;if(!prepare(db.p,"INSERT INTO persons VALUES(?,?,?,?,?)",s,error))return fail();text(s.p,1,p.id);text(s.p,2,p.name);integer(s.p,3,static_cast<int>(p.type));integer(s.p,4,p.disabled);integer(s.p,5,p.finalYear);if(sqlite3_step(s.p)!=SQLITE_DONE){if(error)*error=sqlite3_errmsg(db.p);return fail();}}
    for(const auto&q:e.waiting_){Stmt s;if(!prepare(db.p,"INSERT INTO waiting VALUES(?,?,?,?,?,?,?)",s,error))return fail();text(s.p,1,q.personId);text(s.p,2,q.stationId);if(q.assignedTripId.empty())sqlite3_bind_null(s.p,3);else text(s.p,3,q.assignedTripId);if(q.destinationStationId.empty())sqlite3_bind_null(s.p,4);else text(s.p,4,q.destinationStationId);integer(s.p,5,q.basePriority);integer(s.p,6,q.boost);int64(s.p,7,static_cast<sqlite3_int64>(q.registrationSeq));if(sqlite3_step(s.p)!=SQLITE_DONE){if(error)*error=sqlite3_errmsg(db.p);return fail();}}
    for(const auto&p:e.onboard_){Stmt s;if(!prepare(db.p,"INSERT INTO onboard VALUES(?,?,?)",s,error))return fail();text(s.p,1,p.personId);text(s.p,2,p.tripId);text(s.p,3,p.destinationStationId);if(sqlite3_step(s.p)!=SQLITE_DONE){if(error)*error=sqlite3_errmsg(db.p);return fail();}}
    for(const auto&t:e.traffic_){Stmt s;if(!prepare(db.p,"INSERT INTO traffic(seq,station_id,delay_minutes,timestamp,affected_trips) VALUES(?,?,?,?,?)",s,error))return fail();int64(s.p,1,static_cast<sqlite3_int64>(t.eventSeq));text(s.p,2,t.stationId);integer(s.p,3,t.delayMinutes);text(s.p,4,t.timestamp);text(s.p,5,join(t.affectedTrips));if(sqlite3_step(s.p)!=SQLITE_DONE){if(error)*error=sqlite3_errmsg(db.p);return fail();}}
    for(const auto&[stId,remSec]:e.activeStationJamSeconds_){if(remSec<=0)continue;Stmt s;if(!prepare(db.p,"INSERT INTO active_jams(station_id,remaining_seconds) VALUES(?,?)",s,error))return fail();text(s.p,1,stId);integer(s.p,2,remSec);if(sqlite3_step(s.p)!=SQLITE_DONE){if(error)*error=sqlite3_errmsg(db.p);return fail();}}
    for(std::size_t i=0;i<e.importErrors_.size();++i){const auto&x=e.importErrors_[i];Stmt s;if(!prepare(db.p,"INSERT INTO import_errors VALUES(?,?,?,?)",s,error))return fail();integer(s.p,1,static_cast<int>(i+1));integer(s.p,2,x.line);text(s.p,3,x.raw);text(s.p,4,x.reason);if(sqlite3_step(s.p)!=SQLITE_DONE){if(error)*error=sqlite3_errmsg(db.p);return fail();}}
    {Stmt s;if(!prepare(db.p,"INSERT INTO settings(id,queue_mode,registration_seq,event_seq,auto_run,sim_step,sim_elapsed) VALUES(1,?,?,?,?,?,?)",s,error))return fail();integer(s.p,1,e.queueMode_==QueueMode::FIFO?0:1);int64(s.p,2,static_cast<sqlite3_int64>(e.registrationSeq_));int64(s.p,3,static_cast<sqlite3_int64>(e.eventSeq_));integer(s.p,4,e.autoRun_?1:0);int64(s.p,5,static_cast<sqlite3_int64>(e.simStepCount_));int64(s.p,6,static_cast<sqlite3_int64>(e.simElapsedSeconds_));if(sqlite3_step(s.p)!=SQLITE_DONE){if(error)*error=sqlite3_errmsg(db.p);return fail();}}
    if(!exec(db.p,"COMMIT;",error))return fail();
    return true;
}

bool SqliteStore::load(Engine& e,const std::string& path,std::string* error){
    Db db;if(sqlite3_open(path.c_str(),&db.p)!=SQLITE_OK){if(error)*error=db.p?sqlite3_errmsg(db.p):"Không mở được SQLite.";return false;}
    sqlite3_busy_timeout(db.p,5000);
    sqlite3_stmt* exists=nullptr;if(sqlite3_prepare_v2(db.p,"SELECT name FROM sqlite_master WHERE type='table' AND name='stations'",-1,&exists,nullptr)!=SQLITE_OK){if(error)*error=sqlite3_errmsg(db.p);return false;}bool has=sqlite3_step(exists)==SQLITE_ROW;sqlite3_finalize(exists);if(!has){if(error)*error="Cơ sở dữ liệu chưa được khởi tạo.";return false;}
    if(!ensureColumn(db.p,"trips","school_code","school_code TEXT NOT NULL DEFAULT 'DHQG-HCM'",error)||
       !ensureColumn(db.p,"trips","end_time","end_time TEXT NOT NULL DEFAULT ''",error)||
       !ensureColumn(db.p,"trips","pending_action","pending_action INTEGER NOT NULL DEFAULT 0",error)||
       !ensureColumn(db.p,"trips","pending_bus_id","pending_bus_id TEXT NOT NULL DEFAULT ''",error)||
       !ensureColumn(db.p,"trips","pending_route_id","pending_route_id TEXT NOT NULL DEFAULT ''",error)||
       !ensureColumn(db.p,"trips","pending_departure_time","pending_departure_time TEXT NOT NULL DEFAULT ''",error)||
       !ensureColumn(db.p,"trips","pending_end_time","pending_end_time TEXT NOT NULL DEFAULT ''",error)||
       !ensureColumn(db.p,"settings","auto_run","auto_run INTEGER NOT NULL DEFAULT 1",error)||
       !ensureColumn(db.p,"settings","sim_step","sim_step INTEGER NOT NULL DEFAULT 0",error)||
       !ensureColumn(db.p,"settings","sim_elapsed","sim_elapsed INTEGER NOT NULL DEFAULT 0",error)||
       !ensureColumn(db.p,"traffic","timestamp","timestamp TEXT NOT NULL DEFAULT ''",error)||
       !ensureColumn(db.p,"traffic","affected_trips","affected_trips TEXT NOT NULL DEFAULT ''",error))return false;
    e.stations_.clear();e.routes_.clear();e.buses_.clear();e.trips_.clear();e.people_.clear();e.waiting_.clear();e.onboard_.clear();e.traffic_.clear();e.activeStationJamSeconds_.clear();e.simEvents_.clear();e.importErrors_.clear();e.tripIndex_.clear();e.busIndex_.clear();e.routeIndex_.clear();e.personIndex_.clear();e.registrationSeq_=0;e.eventSeq_=0;e.logSeq_=0;e.simStepCount_=0;e.simElapsedSeconds_=0;e.autoRun_=false;
    auto query=[&](const char*sql,auto fn){Stmt s;if(!prepare(db.p,sql,s,error))return false;while(sqlite3_step(s.p)==SQLITE_ROW)fn(s.p);return true;};
    if(!query("SELECT id,name,campus,x,y FROM stations ORDER BY id",[&](sqlite3_stmt*s){Station x{col(s,0),col(s,1),col(s,2),sqlite3_column_double(s,3),sqlite3_column_double(s,4)};e.stations_[x.id]=x;}))return false;
    struct RRow{std::string id,name;};std::vector<RRow> rs;if(!query("SELECT id,name FROM routes ORDER BY id",[&](sqlite3_stmt*s){rs.push_back({col(s,0),col(s,1)});} ))return false;
    for(const auto&r:rs){Route route;route.id=r.id;route.name=r.name;Stmt s;if(!prepare(db.p,"SELECT station_id,minutes_to_next,seconds_to_next FROM route_stops WHERE route_id=? ORDER BY seq",s,error))return false;text(s.p,1,r.id);while(sqlite3_step(s.p)==SQLITE_ROW)route.stops.pushBack(Stop{col(s.p,0),sqlite3_column_int(s.p,1),sqlite3_column_int(s.p,2)});e.routes_.push_back(std::move(route));}
    for(std::size_t i=0;i<e.routes_.size();++i)e.routeIndex_.put(e.routes_[i].id,i);
    if(!query("SELECT id,plate,capacity,plate_pool,plate_cursor,replacement_count FROM buses ORDER BY id",[&](sqlite3_stmt*s){Bus b;b.id=col(s,0);b.plate=col(s,1);b.capacity=sqlite3_column_int(s,2);b.replacementPlates=split(col(s,3));b.plateCursor=static_cast<std::size_t>(sqlite3_column_int(s,4));b.replacementCount=sqlite3_column_int(s,5);if(b.replacementPlates.empty())b.replacementPlates.push_back(b.plate);e.buses_.push_back(std::move(b));} ))return false;
    for(std::size_t i=0;i<e.buses_.size();++i)e.busIndex_.put(e.buses_[i].id,i);
    if(!query("SELECT id,bus_id,route_id,departure_time,end_time,free_seats,status,current_index,seconds_to_next,segment_duration,dwell_remaining,last_dwell,started,rotation_pending,completed_laps,start_index,school_code,pending_action,pending_bus_id,pending_route_id,pending_departure_time,pending_end_time FROM trips ORDER BY id",[&](sqlite3_stmt*s){Trip t;t.id=col(s,0);t.busId=col(s,1);t.routeId=col(s,2);t.departureTime=col(s,3);t.endTime=col(s,4);if(t.endTime.empty())t.endTime=Engine::defaultEndTime(t.departureTime);t.freeSeats=sqlite3_column_int(s,5);t.status=static_cast<TripStatus>(sqlite3_column_int(s,6));t.currentIndex=static_cast<std::size_t>(sqlite3_column_int(s,7));t.secondsToNextStop=sqlite3_column_int(s,8);t.segmentDurationSeconds=sqlite3_column_int(s,9);if(t.segmentDurationSeconds<=0&&(t.status==TripStatus::Moving||t.status==TripStatus::Congested))t.segmentDurationSeconds=t.secondsToNextStop;t.dwellRemaining=sqlite3_column_int(s,10);t.lastDwellSeconds=sqlite3_column_int(s,11);t.started=sqlite3_column_int(s,12)!=0;t.rotationPending=sqlite3_column_int(s,13)!=0;t.completedLaps=sqlite3_column_int(s,14);t.startIndex=static_cast<std::size_t>(sqlite3_column_int(s,15));t.schoolCode=col(s,16);if(t.schoolCode.empty())t.schoolCode=Engine::defaultSchoolCode();int pa=sqlite3_column_int(s,17);t.pendingAction=(pa==1?PendingAction::Update:(pa==2?PendingAction::Delete:PendingAction::None));t.pendingBusId=col(s,18);t.pendingRouteId=col(s,19);t.pendingDepartureTime=col(s,20);t.pendingEndTime=col(s,21);const Route*r=e.routeById(t.routeId);if(r)t.delayByStop.resize(r->stops.size(),0);e.trips_.push_back(std::move(t));} ))return false;
    for(std::size_t i=0;i<e.trips_.size();++i) for(std::size_t k=0;k<i;++k) if(e.trips_[i].busId==e.trips_[k].busId){if(error)*error="DUPLICATE_BUS: "+e.trips_[i].busId;return false;}
    e.rebuildIndices();
    if(!query("SELECT trip_id,stop_index,minutes FROM trip_delays",[&](sqlite3_stmt*s){Trip*t=e.tripById(col(s,0));int idx=sqlite3_column_int(s,1);if(t&&idx>=0&&static_cast<std::size_t>(idx)<t->delayByStop.size())t->delayByStop[static_cast<std::size_t>(idx)]=sqlite3_column_int(s,2);} ))return false;
    if(!query("SELECT id,name,type,disabled,final_year FROM persons ORDER BY id",[&](sqlite3_stmt*s){Person p;p.id=col(s,0);p.name=col(s,1);p.type=static_cast<PersonType>(sqlite3_column_int(s,2));p.disabled=sqlite3_column_int(s,3)!=0;p.finalYear=sqlite3_column_int(s,4)!=0;e.people_.push_back(p);e.personIndex_.put(p.id,e.people_.size()-1);} ))return false;
    if(!query("SELECT person_id,station_id,assigned_trip_id,destination_id,base_priority,boost,registration_seq FROM waiting ORDER BY registration_seq",[&](sqlite3_stmt*s){QueueEntry q;q.personId=col(s,0);q.stationId=col(s,1);q.assignedTripId=col(s,2);q.destinationStationId=col(s,3);q.basePriority=sqlite3_column_int(s,4);q.boost=sqlite3_column_int(s,5);q.registrationSeq=static_cast<std::uint64_t>(sqlite3_column_int64(s,6));e.waiting_.push_back(q);if(q.registrationSeq>e.registrationSeq_)e.registrationSeq_=q.registrationSeq;} ))return false;
    if(!query("SELECT person_id,trip_id,destination_id FROM onboard",[&](sqlite3_stmt*s){e.onboard_.push_back({col(s,0),col(s,1),col(s,2)});} ))return false;
    for(auto& t:e.trips_){const auto* b=e.busById(t.busId);if(b)t.freeSeats=b->capacity-static_cast<int>(e.passengersOn(t.id).size());}
    if(!query("SELECT seq,station_id,delay_minutes,timestamp,affected_trips FROM traffic ORDER BY seq",[&](sqlite3_stmt*s){auto seq=static_cast<std::uint64_t>(sqlite3_column_int64(s,0));e.traffic_.push_back({col(s,1),sqlite3_column_int(s,2),seq,(col(s,3).empty()||col(s,3).rfind("Ngày ",0)==0||col(s,3).rfind("Giờ thực cũ",0)==0)?col(s,3):"Giờ thực cũ · "+col(s,3),split(col(s,4))});e.eventSeq_=std::max(e.eventSeq_,seq);} ))return false;
    if(hasTable(db.p,"active_jams")){
        if(!query("SELECT station_id,remaining_seconds FROM active_jams",[&](sqlite3_stmt*s){int sec=sqlite3_column_int(s,1);if(sec>0)e.activeStationJamSeconds_[col(s,0)]=sec;} ))return false;
    }else{
        for(const auto& t:e.trips_){
            const Route* r=e.routeById(t.routeId);
            if(!r)continue;
            for(std::size_t idx=0;idx<t.delayByStop.size()&&idx<r->stops.size();++idx){
                if(t.delayByStop[idx]>0){
                    const std::string st=r->stops.at(idx).stationId;
                    e.activeStationJamSeconds_[st]=std::max(e.activeStationJamSeconds_[st],t.delayByStop[idx]*60);
                }
            }
        }
    }
    if(!query("SELECT line,raw,reason FROM import_errors ORDER BY seq",[&](sqlite3_stmt*s){e.importErrors_.push_back({sqlite3_column_int(s,0),col(s,1),col(s,2)});} ))return false;
    if(!query("SELECT queue_mode,registration_seq,event_seq,auto_run,sim_step,sim_elapsed FROM settings WHERE id=1",[&](sqlite3_stmt*s){e.queueMode_=sqlite3_column_int(s,0)==0?QueueMode::FIFO:QueueMode::Priority;e.registrationSeq_=static_cast<std::uint64_t>(sqlite3_column_int64(s,1));e.eventSeq_=static_cast<std::uint64_t>(sqlite3_column_int64(s,2));e.autoRun_=sqlite3_column_int(s,3)!=0;e.simStepCount_=static_cast<std::uint64_t>(sqlite3_column_int64(s,4));e.simElapsedSeconds_=static_cast<std::uint64_t>(sqlite3_column_int64(s,5));} ))return false;
    return true;
}
} // namespace bus

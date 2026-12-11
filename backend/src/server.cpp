#include "server.hpp"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <chrono>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
using SocketHandle = SOCKET;
constexpr SocketHandle INVALID_SOCK = INVALID_SOCKET;
inline void closeSocket(SocketHandle s) { closesocket(s); }
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <unistd.h>
using SocketHandle = int;
constexpr SocketHandle INVALID_SOCK = -1;
inline void closeSocket(SocketHandle s) { ::close(s); }
#endif

namespace bus {
namespace {
std::string decode(const std::string& s){std::string o;for(std::size_t i=0;i<s.size();++i){if(s[i]=='+')o.push_back(' ');else if(s[i]=='%'&&i+2<s.size()){auto hex=[](char c)->int{if(c>='0'&&c<='9')return c-'0';if(c>='a'&&c<='f')return c-'a'+10;if(c>='A'&&c<='F')return c-'A'+10;return -1;};int a=hex(s[i+1]),b=hex(s[i+2]);if(a>=0&&b>=0){o.push_back(static_cast<char>(a*16+b));i+=2;}else o.push_back(s[i]);}else o.push_back(s[i]);}return o;}
std::map<std::string,std::string> parseForm(const std::string& body){std::map<std::string,std::string> m;std::size_t p=0;while(p<body.size()){auto e=body.find('&',p);if(e==std::string::npos)e=body.size();auto eq=body.find('=',p);if(eq==std::string::npos||eq>e)eq=e;m[decode(body.substr(p,eq-p))]=eq<e?decode(body.substr(eq+1,e-eq-1)):"";p=e+1;}return m;}
std::string json(const std::string& s){std::ostringstream o;for(unsigned char c:s){switch(c){case '"':o<<"\\\"";break;case '\\':o<<"\\\\";break;case '\n':o<<"\\n";break;case '\r':o<<"\\r";break;case '\t':o<<"\\t";break;default:if(c<32)o<<' ';else o<<static_cast<char>(c);}}return o.str();}
std::string response(int code,const std::string& type,const std::string& body,const std::string& extraHeaders=""){std::string reason=code==200?"OK":code==400?"Bad Request":code==404?"Not Found":code==500?"Internal Server Error":"OK";std::ostringstream o;o<<"HTTP/1.1 "<<code<<" "<<reason<<"\r\nContent-Type: "<<type<<"; charset=utf-8\r\n"<<extraHeaders<<"Content-Length: "<<body.size()<<"\r\nConnection: close\r\nCache-Control: no-store\r\nAccess-Control-Allow-Origin: *\r\n\r\n"<<body;return o.str();}
std::string readFile(const std::string& path){std::ifstream in(path,std::ios::binary);if(!in)return{};std::ostringstream o;o<<in.rdbuf();return o.str();}
std::string field(const std::map<std::string,std::string>& m,const std::string& k,const std::string& d=""){auto it=m.find(k);return it==m.end()?d:it->second;}
int intField(const std::map<std::string,std::string>&m,const std::string&k,int d=0){try{return std::stoi(field(m,k));}catch(...){return d;}}
std::uint64_t uint64Field(const std::map<std::string,std::string>&m,const std::string&k,std::uint64_t d=0){try{return static_cast<std::uint64_t>(std::stoull(field(m,k)));}catch(...){return d;}}
PersonType parsePersonType(const std::string&s){if(s=="FACULTY")return PersonType::FacultyStaff;if(s=="DISABLED")return PersonType::DisabledStudent;if(s=="FINAL_YEAR")return PersonType::FinalYearStudent;return PersonType::OtherStudent;}
}
HttpServer::HttpServer(Engine& e,std::string db,std::string frontend,int port):engine_(e),dbPath_(std::move(db)),frontendDir_(std::move(frontend)),port_(port){}
int HttpServer::run(){
#ifdef _WIN32
    WSADATA wsaData{};
    if(WSAStartup(MAKEWORD(2,2),&wsaData)!=0){std::cerr<<"WSAStartup() failed\n";return 1;}
    struct WsaGuard { ~WsaGuard(){ WSACleanup(); } } wsaGuard;
#endif
    SocketHandle server=::socket(AF_INET,SOCK_STREAM,0);if(server==INVALID_SOCK){std::cerr<<"socket() failed\n";return 1;}
    int opt=1;setsockopt(server,SOL_SOCKET,SO_REUSEADDR,reinterpret_cast<const char*>(&opt),sizeof(opt));
    sockaddr_in addr{};addr.sin_family=AF_INET;addr.sin_addr.s_addr=htonl(INADDR_LOOPBACK);addr.sin_port=htons(static_cast<uint16_t>(port_));
    if(bind(server,reinterpret_cast<sockaddr*>(&addr),sizeof(addr))<0){std::cerr<<"Cannot bind port "<<port_<<".\n";closeSocket(server);return 1;}
    if(listen(server,32)<0){std::cerr<<"listen() failed\n";closeSocket(server);return 1;}
    std::cout<<"Bus Dispatch đang chạy tại http://127.0.0.1:"<<port_<<"\nNhấn Ctrl+C để dừng.\n";
    int speed=20; auto lastTick=std::chrono::steady_clock::now();auto lastSave=lastTick; double pendingSeconds=0; auto lastSummary=lastTick;
    auto advance = [&] {
        auto now=std::chrono::steady_clock::now();
        double elapsed=std::chrono::duration<double>(now-lastTick).count(); lastTick=now;
        if(!engine_.autoRun()){pendingSeconds=0;return;}
        pendingSeconds += elapsed*speed;
        int whole=static_cast<int>(std::min(pendingSeconds,86400.0));
        if(whole>0){bool summary=now-lastSummary>=std::chrono::seconds(1); engine_.tickSeconds(whole,summary); pendingSeconds-=whole; if(summary)lastSummary=now;}
    };
    for(;;){
        fd_set readSet;FD_ZERO(&readSet);FD_SET(server,&readSet);timeval timeout{0,100000};
        int ready=select(static_cast<int>(server)+1,&readSet,nullptr,nullptr,&timeout);
        advance();
        if(ready>0&&FD_ISSET(server,&readSet)){SocketHandle client=accept(server,nullptr,nullptr);if(client!=INVALID_SOCK){std::string request;char buf[8192];std::size_t headerEnd=std::string::npos;std::size_t contentLength=0;
        while((headerEnd=request.find("\r\n\r\n"))==std::string::npos){auto n=recv(client,buf,static_cast<int>(sizeof(buf)),0);if(n<=0)break;request.append(buf,static_cast<std::size_t>(n));if(request.size()>1024*1024)break;}
        std::string out;
        if(headerEnd!=std::string::npos){std::string headers=request.substr(0,headerEnd);auto pos=headers.find("Content-Length:");if(pos==std::string::npos)pos=headers.find("content-length:");if(pos!=std::string::npos){pos+=15;while(pos<headers.size()&&headers[pos]==' ')++pos;try{contentLength=std::stoul(headers.substr(pos));}catch(...){contentLength=0;}}
            while(request.size()<headerEnd+4+contentLength){auto n=recv(client,buf,static_cast<int>(sizeof(buf)),0);if(n<=0)break;request.append(buf,static_cast<std::size_t>(n));}
            std::istringstream hs(headers);std::string method,target,version;hs>>method>>target>>version;std::string body=request.substr(headerEnd+4,contentLength);auto qpos=target.find('?');std::string path=qpos==std::string::npos?target:target.substr(0,qpos);std::string queryStr=qpos==std::string::npos?"":target.substr(qpos+1);auto queryParams=parseForm(queryStr);auto form=parseForm(body);int code=200;
            if(method=="OPTIONS"){out="HTTP/1.1 204 No Content\r\nAccess-Control-Allow-Origin: *\r\nAccess-Control-Allow-Methods: GET, POST, OPTIONS\r\nAccess-Control-Allow-Headers: Content-Type\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";}
            else if(method=="GET"&&path=="/api/dashboard"){out=response(200,"application/json",engine_.dashboardJson());}
            else if(method=="GET"&&path=="/api/stations"){out=response(200,"application/json",engine_.stationsJson());}
            else if(method=="GET"&&path=="/api/logs"){std::uint64_t sinceSeq=uint64Field(queryParams,"since",0);out=response(200,"application/json",engine_.logsJson(sinceSeq));}
            else if(method=="GET"&&path=="/api/traffic/log"){out=response(200,"application/json",engine_.trafficLogJson());}
            else if(method=="GET"&&(path=="/"||path=="/index.html"||path=="/data/trips_sample.csv"||
                    (path.rfind("/css/",0)==0&&path.find("..")==std::string::npos&&path.find('\\')==std::string::npos&&path.size()>9&&path.substr(path.size()-4)==".css")||
                    (path.rfind("/js/",0)==0&&path.find("..")==std::string::npos&&path.find('\\')==std::string::npos&&path.size()>7&&path.substr(path.size()-3)==".js"))){
                std::string fp=path=="/"||path=="/index.html"?frontendDir_+"/index.html":(path=="/data/trips_sample.csv"?"data/trips_sample.csv":frontendDir_+"/"+path.substr(1));
                std::string data=readFile(fp);
                if(data.empty()){code=404;out=response(code,"text/plain","Không tìm thấy tài nguyên: "+path);}
                else if(path=="/data/trips_sample.csv"){out=response(200,"text/csv",data,"Content-Disposition: attachment; filename=\"trips_sample.csv\"\r\n");}
                else out=response(200,path.find(".css")!=std::string::npos?"text/css":path.find(".js")!=std::string::npos?"application/javascript":"text/html",data);
            }
            else if(method=="POST"){
                std::string err;bool ok=false;std::string message="Thao tác thất bại.";std::string extraJson;
                if(path=="/api/scenario"){
                    Engine next;
                    if(seedDemoData(next,&err,field(form,"scenario")) && SqliteStore::save(next,dbPath_,&err)){
                        engine_=std::move(next);speed=20;pendingSeconds=0;lastTick=lastSummary=std::chrono::steady_clock::now();ok=true;message="Đã nạp kịch bản; mô phỏng đang tạm dừng.";
                    }else message=err;
                }else if(path=="/api/register"){
                    Person p;p.id=field(form,"personId");p.name=field(form,"name");p.type=parsePersonType(field(form,"type"));p.disabled=p.type==PersonType::DisabledStudent;p.finalYear=p.type==PersonType::FinalYearStudent;
                    auto existing=std::find_if(engine_.people().begin(),engine_.people().end(),[&](const Person&x){return x.id==p.id;});if(existing==engine_.people().end())ok=engine_.addPerson(p,&err);else ok=true;
                    if(ok) {if(field(form,"destinationStationId").empty()){ok=false;err="Hãy chọn điểm đến.";}else ok=engine_.registerWaiting(p.id,field(form,"stationId"),&err,field(form,"destinationStationId"));}
                    message=ok?"Đã đăng ký chờ xe và phân công nếu có chuyến phù hợp.":err;
                }else if(path=="/api/trip/create"){
                    Trip t;t.id=field(form,"tripId");t.busId=field(form,"busId");t.routeId=field(form,"routeId");t.departureTime=field(form,"departureTime");t.endTime=field(form,"endTime");t.freeSeats=intField(form,"freeSeats");ok=engine_.addTrip(t,&err);if(ok){if(engine_.autoRun()){engine_.startAllScheduledTrips();message="Đã thêm chuyến; xe khởi hành theo lịch.";}else{message="Đã thêm chuyến mới ở trạng thái chờ khởi hành.";}}else message=err;
                }else if(path=="/api/trip/update"){
                    const std::string tid=field(form,"tripId");
                    bool hadStarted=false;
                    const std::size_t prevOnboard=engine_.passengersOn(tid).size();
                    for(const auto& existing:engine_.trips()) if(existing.id==tid){hadStarted=existing.started;break;}
                    Trip t;t.busId=field(form,"busId");t.routeId=field(form,"routeId");t.departureTime=field(form,"departureTime");t.endTime=field(form,"endTime");t.freeSeats=intField(form,"freeSeats");
                    ok=engine_.updateTrip(tid,t,&err);
                    if(ok){
                        const Trip* after=nullptr;
                        for(const auto& existing:engine_.trips()) if(existing.id==tid){after=&existing;break;}
                        if(after && after->pendingAction==PendingAction::Update){
                            extraJson=",\"deferred\":true";
                            message="Thay đổi chuyến "+tid+" (xe "+after->pendingBusId+", tuyến "+after->pendingRouteId+", "+after->pendingDepartureTime+"–"+after->pendingEndTime+") sẽ được áp dụng khi xe về bến.";
                        }else if(hadStarted && after && !after->started){
                            message="Đã cập nhật chuyến "+tid+": khung giờ "+after->departureTime+"–"+after->endTime+" ngoài đồng hồ hệ thống nên chuyển về CHỜ CHẠY";
                            if(prevOnboard>0) message+=" và đưa "+std::to_string(prevOnboard)+" hành khách về hàng chờ.";
                            else message+=".";
                        }else if(!hadStarted && after && after->started){
                            message="Đã cập nhật chuyến "+tid+": đã tới giờ khởi hành "+after->departureTime+" theo đồng hồ hệ thống nên xe tự động khởi hành.";
                        }else{
                            message="Đã cập nhật chuyến xe.";
                        }
                    }else message=err;
                }else if(path=="/api/trip/delete"){
                    const std::string tid=field(form,"tripId");
                    ok=engine_.deleteTrip(tid,&err);
                    if(ok){
                        const Trip* after=nullptr;
                        for(const auto& existing:engine_.trips()) if(existing.id==tid){after=&existing;break;}
                        if(after && after->pendingAction==PendingAction::Delete){
                            extraJson=",\"deferred\":true";
                            message="Yêu cầu xóa chuyến "+tid+" sẽ được áp dụng khi xe về bến.";
                        }else{
                            message="Đã xóa chuyến xe.";
                        }
                    }else message=err;
                }else if(path=="/api/start"){ok=engine_.startTrip(field(form,"tripId"),&err);message=ok?"Đã khởi động chuyến. Xe xử lý trạm hiện tại và bắt đầu thời gian dừng.":err;
                }else if(path=="/api/arrive-next"){ok=engine_.arriveAtNextStation(field(form,"tripId"),&err);message=ok?"Đã mô phỏng xe đến trạm kế tiếp.":err;
                }else if(path=="/api/tick"){int sec=intField(form,"seconds",1);if(sec<1||sec>86400){err="Thời gian mô phỏng phải từ 1 đến 86400 giây.";}else{engine_.startAllScheduledTrips();engine_.tickSeconds(sec);lastTick=std::chrono::steady_clock::now();ok=true;message="Đã tiến thời gian mô phỏng "+std::to_string(sec)+" giây.";}
                }else if(path=="/api/speed"){int v=intField(form,"speed",20);if(v==1||v==5||v==10||v==20||v==30||v==60){advance();speed=v;ok=true;message="Đã đổi tốc độ mô phỏng.";}else message="Tốc độ không hợp lệ.";
                }else if(path=="/api/autorun"){std::string val=field(form,"enabled");bool next=val.empty()?!engine_.autoRun():(val=="true"||val=="1"||val=="on");engine_.setAutoRun(next);if(next)engine_.startAllScheduledTrips();lastTick=std::chrono::steady_clock::now();pendingSeconds=0;ok=true;message=next?"Đã bật tự động chạy mô phỏng.":"Đã tắt tự động chạy mô phỏng (giữ nguyên trạng thái).";
                }else if(path=="/api/traffic"){int delay=intField(form,"delayMinutes");auto res=engine_.reportTraffic(field(form,"stationId"),delay,&err);ok=err.empty();if(ok&&!res.empty()){std::ostringstream m;m<<"Đã ghi nhận kẹt xe. ETA được cập nhật cho ";for(std::size_t i=0;i<res.size();++i){if(i)m<<", ";m<<res[i].tripId<<" ("<<res[i].minutes<<" phút)";}message=m.str();}else if(ok)message="Đã ghi nhận sự cố; hiện không có chuyến đang hướng đến trạm này.";else message=err;
                }else if(path=="/api/mode"){std::string mode=field(form,"mode");engine_.setQueueMode(mode=="FIFO"?QueueMode::FIFO:QueueMode::Priority);ok=true;message="Đã đổi chế độ hàng đợi thành "+toString(engine_.queueMode())+".";
                }else if(path=="/api/cancel"){ok=engine_.cancelWaiting(field(form,"personId"));message=ok?"Đã hủy đăng ký chờ.":"Không tìm thấy đăng ký chờ.";
                }else if(path=="/api/import") {auto r=engine_.importCsv(field(form,"csv"));if(engine_.autoRun())engine_.startAllScheduledTrips();ok=true;message="Đã nhập "+std::to_string(r.imported)+" chuyến; bỏ qua "+std::to_string(r.skipped)+" dòng lỗi.";message+=engine_.autoRun()?" Xe hợp lệ khởi hành theo lịch.":" Chuyến mới chờ khởi hành.";if(r.imported==0)message+=" Không có dòng hợp lệ.";std::ostringstream rep;rep<<",\"importReport\":{\"imported\":"<<r.imported<<",\"skipped\":"<<r.skipped<<",\"errors\":[";for(std::size_t i=0;i<r.errors.size();++i){if(i)rep<<",";rep<<"{\"line\":"<<r.errors[i].line<<",\"raw\":\""<<json(r.errors[i].raw)<<"\",\"reason\":\""<<json(r.errors[i].reason)<<"\"}";}rep<<"]}";extraJson=rep.str();
                }else if(path=="/api/save"){ok=SqliteStore::save(engine_,dbPath_,&err);message=ok?"Đã lưu dữ liệu SQLite.":err;
                }
                if(ok){std::string saveErr;if(!SqliteStore::save(engine_,dbPath_,&saveErr)){ok=false;message+=" Tuy nhiên lưu SQLite thất bại: "+saveErr;}}
                out=response(ok?200:400,"application/json",std::string("{\"success\":")+(ok?"true":"false")+",\"message\":\""+json(message)+"\""+extraJson+",\"dashboard\":"+engine_.dashboardJson()+"}");
            }else{code=404;out=response(404,"application/json","{\"error\":\"Not found\"}");}
            if(out.empty())out=response(500,"text/plain","Internal error");
        }else out=response(400,"text/plain","Bad request");
        if(!out.empty()) send(client,out.data(),static_cast<int>(out.size()),0);
        closeSocket(client);
        }}
        auto now=std::chrono::steady_clock::now();
        advance();
        if(std::chrono::duration_cast<std::chrono::seconds>(now-lastSave).count()>=5){std::string persistError;if(!SqliteStore::save(engine_,dbPath_,&persistError))std::cerr<<"Không thể tự lưu trạng thái mô phỏng: "<<persistError<<"\n";lastSave=now;}
    }
    closeSocket(server);return 0;
}
} // namespace bus

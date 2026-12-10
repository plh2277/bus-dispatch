#include "engine.hpp"
#include "server.hpp"
#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

int main(int argc,char**argv){
    int port=8080;std::string dbPath="data/bus_dispatch.db";std::string frontend="frontend";bool resumeFromDb=false;
    for(int i=1;i<argc;++i){std::string a=argv[i];if(a=="--port"&&i+1<argc)port=std::stoi(argv[++i]);else if(a=="--db"&&i+1<argc)dbPath=argv[++i];else if(a=="--frontend"&&i+1<argc)frontend=argv[++i];else if(a=="--resume")resumeFromDb=true;else if(a=="--fresh")resumeFromDb=false;else if(a=="--help"){std::cout<<"Usage: bus_dispatch [--port 8080] [--db path] [--frontend path] [--resume]\n  Mac dinh khoi tao phien moi sach se moi lan mo; dung --resume de nap lai du lieu SQLite cu.\n";return 0;}}
    std::filesystem::path dbFile(dbPath);if(dbFile.has_parent_path())std::filesystem::create_directories(dbFile.parent_path());
    bus::Engine engine;std::string error;
    bool loaded=false;
    if(resumeFromDb){
        loaded=bus::SqliteStore::load(engine,dbPath,&error);
        if(!loaded && error.rfind("DUPLICATE_BUS:",0)==0){std::cerr<<error<<" - CSDL cu co xe trung; khong ghi de du lieu.\n";return 1;}
        if(loaded){
            error.clear();
            if(engine.migrateLegacyDemoRoutes(&error)){
                std::error_code ec;
                if(std::filesystem::exists(dbPath))
                    std::filesystem::copy_file(dbPath,dbPath+".backup-before-route-update",std::filesystem::copy_options::overwrite_existing,ec);
                if(!bus::SqliteStore::save(engine,dbPath,&error)){
                    std::cerr<<"Không lưu được cập nhật phân tuyến: "<<error<<"\n";return 1;
                }
                std::cout<<"Đã cập nhật 7 vòng tuyến mẫu và giữ lại dữ liệu chuyến/hành khách hiện có.\n";
            }else if(!error.empty()){
                std::cerr<<"Không thể cập nhật dữ liệu tuyến: "<<error<<"\n";return 1;
            }
        }
    }
    bool hasCurrentLayout=false;
    if(loaded){
        bool namesOk=engine.stations().size()==5;
        for(const auto& [id,station]:engine.stations()){
            (void)id;
            if(station.name.rfind("Giảng đường ",0)!=0 && station.name.rfind("Tòa nhà ",0)!=0) namesOk=false;
        }
        bool capacitiesOk=engine.buses().size()>=5 && std::all_of(engine.buses().begin(),engine.buses().end(),[](const bus::Bus& b){return b.capacity==25;});
        bool routesOk=engine.routes().size()>=3;
        hasCurrentLayout=namesOk&&capacitiesOk&&routesOk;
    }
    if(!resumeFromDb||!loaded||!hasCurrentLayout){
        if(resumeFromDb&&std::filesystem::exists(dbPath)){std::error_code ec;std::filesystem::copy_file(dbPath,dbPath+".backup-legacy",std::filesystem::copy_options::overwrite_existing,ec);if(!ec)std::cout<<"Đã sao lưu CSDL cũ tại "<<dbPath<<".backup-legacy.\n";}
        engine=bus::Engine();error.clear();
        if(!bus::seedDemoData(engine,&error)){std::cerr<<"Không tạo được dữ liệu mẫu: "<<error<<"\n";return 1;}
        if(!bus::SqliteStore::save(engine,dbPath,&error)){std::cerr<<"Không khởi tạo được SQLite: "<<error<<"\n";return 1;}
        std::cout<<"Đã khởi tạo phiên mô phỏng mới (5 công trình vòng kín, 3 tuyến, 5 xe tạm dừng) và dữ liệu hành khách mẫu.\n";
    }else std::cout<<"Đã khôi phục dữ liệu từ SQLite (--resume).\n";
    engine.setAutoRun(false);
    if(!bus::SqliteStore::save(engine,dbPath,&error)){std::cerr<<error<<"\n";return 1;}
    bus::HttpServer server(engine,dbPath,frontend,port);return server.run();
}

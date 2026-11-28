#pragma once
#include "engine.hpp"
#include <string>
namespace bus {
class HttpServer {
    Engine& engine_;
    std::string dbPath_;
    std::string frontendDir_;
    int port_;
public:
    HttpServer(Engine& engine, std::string dbPath, std::string frontendDir, int port);
    int run();
};
}

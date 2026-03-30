#pragma once
#include <string>

class Server {
public:
    int port;
    Server(int p) : port(p) {}
    static void start(int port, const std::string& publicDir);
    bool start() { start(port, "public"); return true; }
    void stop() {}
    static bool isProtectionEnabled();
};

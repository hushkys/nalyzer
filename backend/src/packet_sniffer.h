#pragma once
#include <string>
#include <vector>
#include <atomic>
#include <thread>
#include <winsock2.h>

struct PacketInfo {
    std::string sourceIp;
    std::string destIp;
    std::string protocol;
    int length;
};

class PacketSniffer {
public:
    static void start();
    static void stop();
    static std::vector<PacketInfo> getLatestPackets();

private:
    static void snifferThread();
    static std::atomic<bool> m_running;
    static std::vector<PacketInfo> m_packets;
};

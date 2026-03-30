#pragma once
#include <string>
#include <vector>
#include <mutex>
#include <thread>
#include <atomic>

struct ThreatFeedEntry {
    std::string ip;
    std::string label;
    int severity;
    std::string timestamp;
    std::string source;
};

class ThreatIntelManager {
public:
    static void start();
    static void stop();
    static std::vector<ThreatFeedEntry> getGreylist();
    static bool isIpBlocked(const std::string& ip);

private:
    static void updateLoop();
    static void fetchTurrisGreylist(std::vector<ThreatFeedEntry>& out);
    static void fetchTextIpList(const char* host, const char* path, const char* sourceLabel, int severity, std::vector<ThreatFeedEntry>& out, int maxLines);
    
    static std::vector<ThreatFeedEntry> m_greylist;
    static std::mutex m_mutex;
    static std::atomic<bool> m_running;
    static std::unique_ptr<std::thread> m_thread;
};

#include "threat_intel_manager.h"
#include "firewall_manager.h"
#include "db_manager.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include "../third_party/httplib.h"
#include <iostream>
#include <chrono>
#include <sstream>
#include <algorithm>
#include <map>
#include <cctype>

std::vector<ThreatFeedEntry> ThreatIntelManager::m_greylist;
std::mutex ThreatIntelManager::m_mutex;
std::atomic<bool> ThreatIntelManager::m_running(false);
std::unique_ptr<std::thread> ThreatIntelManager::m_thread;

namespace {

void trim(std::string& s) {
    while (!s.empty() && std::isspace((unsigned char)s.back())) s.pop_back();
    size_t i = 0;
    while (i < s.size() && std::isspace((unsigned char)s[i])) i++;
    if (i) s.erase(0, i);
}

bool looksLikeIpv4(const std::string& ip) {
    sockaddr_in a{};
    return inet_pton(AF_INET, ip.c_str(), &a.sin_addr) == 1;
}

} // namespace

void ThreatIntelManager::start() {
    if (m_running) return;
    m_running = true;
    m_thread = std::make_unique<std::thread>(&ThreatIntelManager::updateLoop);
}

void ThreatIntelManager::stop() {
    m_running = false;
    if (m_thread && m_thread->joinable()) m_thread->join();
}

void ThreatIntelManager::fetchTurrisGreylist(std::vector<ThreatFeedEntry>& out) {
    try {
        httplib::Client cli("http://view.sentinel.turris.cz");
        cli.set_connection_timeout(5, 0);
        cli.set_read_timeout(15, 0);

        auto res = cli.Get("/dynfw/greylist-data/");
        if (!res || res->status != 200) return;

        std::stringstream ss(res->body);
        std::string line;
        int count = 0;
        while (std::getline(ss, line) && count < 600) {
            trim(line);
            if (line.empty() || line[0] == '#') continue;
            if (line.size() < 7) continue;
            if (!looksLikeIpv4(line)) continue;

            ThreatFeedEntry entry;
            entry.ip = line;
            entry.label = "Turris Sentinel greylist";
            entry.severity = 2;
            entry.timestamp = "LIVE";
            entry.source = "Turris Sentinel";
            out.push_back(std::move(entry));
            count++;
        }
    } catch (...) {
    }
}

void ThreatIntelManager::fetchTextIpList(const char* host, const char* path, const char* sourceLabel, int severity,
                                         std::vector<ThreatFeedEntry>& out, int maxLines) {
    try {
        httplib::Client cli(host);
        cli.set_connection_timeout(4, 0);
        cli.set_read_timeout(20, 0);
        auto res = cli.Get(path);
        if (!res || res->status != 200) return;

        std::stringstream ss(res->body);
        std::string line;
        int n = 0;
        while (std::getline(ss, line) && n < maxLines) {
            trim(line);
            if (line.empty() || line[0] == '#') continue;
            size_t semi = line.find(';');
            if (semi != std::string::npos) line = line.substr(0, semi);
            size_t sp = line.find(' ');
            if (sp != std::string::npos) line = line.substr(0, sp);
            size_t slash = line.find('/');
            if (slash != std::string::npos) line = line.substr(0, slash);
            trim(line);
            if (!looksLikeIpv4(line)) continue;

            ThreatFeedEntry e;
            e.ip = line;
            e.label = std::string("Listed — ") + sourceLabel;
            e.severity = severity;
            e.timestamp = "LIVE";
            e.source = sourceLabel;
            out.push_back(std::move(e));
            n++;
        }
    } catch (...) {
    }
}

void ThreatIntelManager::updateLoop() {
    while (m_running) {
        std::vector<ThreatFeedEntry> merged;
        fetchTurrisGreylist(merged);
        fetchTextIpList("lists.blocklist.de", "/lists/all.txt", "Blocklist.de", 2, merged, 500);
        fetchTextIpList("www.spamhaus.org", "/drop/drop.txt", "Spamhaus DROP", 3, merged, 150);

        std::map<std::string, ThreatFeedEntry> uniq;
        for (auto& e : merged) {
            if (uniq.size() >= 2000) break;
            uniq[e.ip] = std::move(e);
        }
        std::vector<ThreatFeedEntry> finalList;
        finalList.reserve(uniq.size());
        for (auto& kv : uniq) finalList.push_back(std::move(kv.second));

        {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_greylist = finalList; // copy
        }

        if (DBManager::getSetting("dynfw_enabled", "true") == "true") {
            for (const auto& entry : finalList) {
                FirewallManager::blockIP(entry.ip, entry.source);
            }
        }

        for (int i = 0; i < 15 * 60 && m_running; i++)
            std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

std::vector<ThreatFeedEntry> ThreatIntelManager::getGreylist() {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_greylist;
}

bool ThreatIntelManager::isIpBlocked(const std::string& ip) {
    std::lock_guard<std::mutex> lock(m_mutex);
    for (const auto& entry : m_greylist) {
        if (entry.ip == ip) return true;
    }
    return false;
}

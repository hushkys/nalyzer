#include "domain_blocker.h"
#include "dns_server.h"
#include <fstream>
#include <windows.h>
#include <thread>
#include <chrono>
#include <atomic>
#include <vector>
#include <string>

std::string DomainBlocker::getHostsFilePath() {
    return "C:\\Windows\\System32\\drivers\\etc\\hosts";
}

void DomainBlocker::removeReadOnly(const std::string& path) {
    DWORD attrs = GetFileAttributesA(path.c_str());
    if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_READONLY)) {
        SetFileAttributesA(path.c_str(), attrs & ~FILE_ATTRIBUTE_READONLY);
    }
}

void DomainBlocker::syncFromDB() {
    // In a real implementation, this would query DBManager::getBlockedDomains()
    // and rebuild the hosts file segment for Nalyzer+
    system("ipconfig /flushdns > nul 2>&1");
}

bool DomainBlocker::init() {
    std::string path = getHostsFilePath();
    removeReadOnly(path);
    syncFromDB();

    // Allow incoming DNS requests for the Network Sinkhole feature
    system("netsh advfirewall firewall add rule name=\"Nalyzer+ DNS Sinkhole\" dir=in action=allow protocol=UDP localport=53 > nul 2>&1");
    
    DnsServer::start();
    return true;
}

bool DomainBlocker::isBlocked(const std::string& domain) {
    std::ifstream file(getHostsFilePath());
    if (!file.is_open()) return false;
    std::string line;
    std::string search = "0.0.0.0 " + domain;
    while (std::getline(file, line)) {
        if (line.find(search) != std::string::npos) return true;
    }
    return false;
}

std::vector<std::string> DomainBlocker::getBlockedDomains() {
    std::vector<std::string> blocked;
    std::ifstream file(getHostsFilePath());
    if (!file.is_open()) return blocked;
    std::string line;
    while (std::getline(file, line)) {
        if (line.find("0.0.0.0 ") == 0) {
            std::string domain = line.substr(8);
            domain.erase(domain.find_last_not_of(" \r\n\t") + 1);
            if (!domain.empty() && domain != "0.0.0.0" && domain.find("www.") != 0) {
                blocked.push_back(domain);
            }
        }
    }
    return blocked;
}

bool DomainBlocker::blockDomain(const std::string& domain) {
    if (isBlocked(domain)) return true;
    
    std::string path = getHostsFilePath();
    removeReadOnly(path);
    
    std::ofstream file(path, std::ios::app);
    if (!file.is_open()) return false;
    
    file << "\n0.0.0.0 " << domain;
    file << "\n0.0.0.0 www." << domain;
    file.close();
    
    system("ipconfig /flushdns > nul 2>&1");
    return true;
}

bool DomainBlocker::unblockDomain(const std::string& domain) {
    std::string filePath = getHostsFilePath();
    removeReadOnly(filePath);
    
    std::ifstream inFile(filePath);
    if (!inFile.is_open()) return false;
    
    std::vector<std::string> lines;
    std::string line;
    std::string search1 = "0.0.0.0 " + domain;
    std::string search2 = "0.0.0.0 www." + domain;
    
    while (std::getline(inFile, line)) {
        if (line.find(search1) == std::string::npos && line.find(search2) == std::string::npos) {
            lines.push_back(line);
        }
    }
    inFile.close();
    
    std::ofstream outFile(filePath, std::ios::trunc);
    if (!outFile.is_open()) return false;
    
    for (size_t i = 0; i < lines.size(); ++i) {
        outFile << lines[i];
        if (i < lines.size() - 1 || lines[i].length() > 0) outFile << "\n";
    }
    outFile.close();
    
    system("ipconfig /flushdns > nul 2>&1");
    return true;
}

#include <map>
static std::map<std::string, std::vector<std::string>> g_categories = {
    {"Education", {"brainly.com", "chegg.com", "coursehero.com", "quizlet.com"}},
    {"VPN", {"hide.me", "protonvpn.com", "nordvpn.com", "windscribe.com", "tunnelbear.com"}},
    {"Crypto", {"binance.com", "coinbase.com", "stake.com", "kraken.com", "nicehash.com"}},
    {"AI", {"gemini.google.com", "copilot.microsoft.com", "openai.com", "chatgpt.com", "bard.google.com"}}
};

bool DomainBlocker::blockCategory(const std::string& category) {
    if (g_categories.find(category) == g_categories.end()) return false;
    bool success = true;
    for (const auto& domain : g_categories[category]) {
        if (!blockDomain(domain)) success = false;
    }
    return success;
}

static std::atomic<bool> g_schedRunning(false);

bool DomainBlocker::unblockCategory(const std::string& category) {
    if (g_categories.find(category) == g_categories.end()) return false;
    bool success = true;
    for (const auto& domain : g_categories[category]) {
        if (!unblockDomain(domain)) success = false;
    }
    return success;
}

void DomainBlocker::initScheduler() {
    if (g_schedRunning) return;
    g_schedRunning = true;
    std::thread([]() {
        while (g_schedRunning) {
            SYSTEMTIME st;
            GetLocalTime(&st);
            // Example: Block SOCIAL/AI between 08:00 and 16:00
            bool isWorkTime = (st.wHour >= 8 && st.wHour < 16 && st.wDayOfWeek >= 1 && st.wDayOfWeek <= 5);
            
            if (isWorkTime) blockCategory("AI");
            else unblockCategory("AI");

            std::this_thread::sleep_for(std::chrono::minutes(5));
        }
    }).detach();
}

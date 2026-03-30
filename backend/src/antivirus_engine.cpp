#include "antivirus_engine.h"
#include "db_manager.h"
#include <fstream>
#include <winsock2.h>
#include <windows.h>
#include <bcrypt.h>
#include <vector>
#include <iomanip>
#include <sstream>
#include <filesystem>
#include "../third_party/json.hpp"
#include <iostream>

namespace fs = std::filesystem;

using json = nlohmann::json;

std::map<std::string, std::string> AntivirusEngine::m_malwareDatabase;
std::vector<ScanResult> AntivirusEngine::m_history;
std::mutex AntivirusEngine::m_mutex;
std::atomic<bool> AntivirusEngine::m_isMonitoring(false);
std::thread AntivirusEngine::m_monitorThread;

void AntivirusEngine::init() {
    std::lock_guard<std::mutex> lock(m_mutex);
    try {
        std::ifstream file("signatures.json");
        if (file.is_open()) {
            json j;
            file >> j;
            for (auto it = j.begin(); it != j.end(); ++it) {
                m_malwareDatabase[it.key()] = it.value();
            }
            std::cout << "[AV] Loaded " << m_malwareDatabase.size() << " signatures from local cache." << std::endl;
        }

        if (m_malwareDatabase.size() < 100) {
            std::thread([]() { AntivirusEngine::fetchLatestSignatures(); }).detach();
        }
    } catch (...) {
        m_malwareDatabase["44d88612fea8a8f36de82e1278abb02f"] = "EICAR-Test-File";
    }
}

#include "../third_party/httplib.h"
size_t AntivirusEngine::getSignatureCount() {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_malwareDatabase.size();
}

bool AntivirusEngine::isRealTimeProtectionActive() {
    return m_isMonitoring.load();
}

void AntivirusEngine::pushHistoryEntry(const ScanResult& entry) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_history.push_back(entry);
}

void AntivirusEngine::fetchLatestSignatures() {
    try {
        httplib::Client cli("https://mb-api.abuse.ch");
        auto res = cli.Post("/api/v1/", "query=get_recent&selector=1000", "application/x-www-form-urlencoded");
        
        if (res && res->status == 200) {
            json j = json::parse(res->body);
            if (j["query_status"] == "ok") {
                std::lock_guard<std::mutex> lock(m_mutex);
                for (auto& item : j["data"]) {
                    std::string md5 = item["md5_hash"];
                    std::string label = item["signature"];
                    if (label == "null" || label.empty()) label = "Generic.Malware";
                    m_malwareDatabase[md5] = label;
                }
                
                // Save back to JSON for persistence
                std::ofstream file("signatures.json");
                file << json(m_malwareDatabase).dump(4);
                std::cout << "[AV] Intelligence Update Complete. Total DB: " << m_malwareDatabase.size() << std::endl;
            }
        }
    } catch (...) {
        std::cerr << "[AV] Failed to fetch signatures from MalwareBazaar" << std::endl;
    }
}

void AntivirusEngine::startRealTimeProtection() {
    if (m_isMonitoring) return;
    m_isMonitoring = true;
    m_monitorThread = std::thread(monitorWork);
}

void AntivirusEngine::stopRealTimeProtection() {
    m_isMonitoring = false;
    if (m_monitorThread.joinable()) {
        m_monitorThread.detach(); // Simple stop for demo, real would use event
    }
}

void AntivirusEngine::monitorWork() {
    HANDLE hDir = CreateFileA(
        "C:\\Users", // Monitor Users directory (Downloads, Desktop etc)
        FILE_LIST_DIRECTORY,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        NULL,
        OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS,
        NULL
    );

    if (hDir == INVALID_HANDLE_VALUE) return;

    char buffer[1024];
    DWORD bytesReturned;
    while (m_isMonitoring) {
        if (ReadDirectoryChangesW(hDir, buffer, sizeof(buffer), TRUE, 
            FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE,
            &bytesReturned, NULL, NULL)) 
        {
            FILE_NOTIFY_INFORMATION* pNotify = (FILE_NOTIFY_INFORMATION*)buffer;
            do {
                if (pNotify->Action == FILE_ACTION_ADDED || pNotify->Action == FILE_ACTION_MODIFIED) {
                    std::wstring fileName(pNotify->FileName, pNotify->FileNameLength / sizeof(WCHAR));
                    std::wstring fullPathW = L"C:\\Users\\" + fileName;
                    std::string fullPath(fullPathW.begin(), fullPathW.end()); // ASCII conversion
                    
                    try {
                        if (fs::exists(fullPath) && fs::is_regular_file(fullPath) && fs::file_size(fullPath) < 50 * 1024 * 1024) {
                            ScanResult result = scanFile(fullPath, true);
                            if (result.isMalicious) {
                                DBManager::insertIncident("CRITICAL", "RTP ALARM: Malware detected: " + result.threatName + " in " + fullPath);
                                if (DBManager::getSetting("auto_block_threats", "false") == "true") {
                                    fs::remove(fullPath);
                                    DBManager::insertLog("AV_ACTION", "Auto-deleted malicious file: " + fullPath);
                                }
                            }
                        }
                    } catch(...) {}
                }
                pNotify = pNotify->NextEntryOffset ? (FILE_NOTIFY_INFORMATION*)((char*)pNotify + pNotify->NextEntryOffset) : NULL;
            } while (pNotify);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
    CloseHandle(hDir);
}

ScanResult AntivirusEngine::cloudScan(const std::string& hash) {
    ScanResult res;
    res.filePath = hash;
    res.isMalicious = false;
    res.threatName = "Clean";
    res.details = "MalwareBazaar: no match.";

    std::string h = hash;
    while (!h.empty() && (h.back() == ' ' || h.back() == '\t')) h.pop_back();
    while (!h.empty() && (h.front() == ' ' || h.front() == '\t')) h.erase(0, 1);
    if (h.size() != 32 && h.size() != 40 && h.size() != 64) {
        res.details = "Expected MD5 (32), SHA1 (40), or SHA256 (64) hex string.";
        return res;
    }

    try {
        httplib::Client cli("https://mb-api.abuse.ch");
        cli.set_connection_timeout(5, 0);
        cli.set_read_timeout(15, 0);
        std::string body = "query=get_info&hash=" + h;
        auto api = cli.Post("/api/v1/", body, "application/x-www-form-urlencoded");
        if (api && api->status == 200) {
            json j = json::parse(api->body);
            if (j.contains("query_status") && j["query_status"] == "ok" && j.contains("data") && j["data"].is_array() && !j["data"].empty()) {
                auto& row = j["data"][0];
                res.isMalicious = true;
                res.threatName = row.value("signature", "MalwareBazaar.Sample");
                res.details = std::string("Family: ") + row.value("malware_family", "?") + " | First seen: " + row.value("first_seen", "?");
            }
        }
    } catch (...) {
        res.details = "Cloud lookup failed (network or parse error).";
    }
    return res;
}

ScanResult AntivirusEngine::scanFile(const std::string& filePath, bool recordHistory) {
    ScanResult res;
    res.filePath = filePath;
    res.isMalicious = false;
    res.threatName = "Clean";
    res.details = "No known threats found.";

    std::string md5 = calculateHash(filePath, "MD5");
    if (md5.empty()) {
        res.details = "Failed to open or read file.";
        if (recordHistory) {
            std::lock_guard<std::mutex> lock(m_mutex);
            m_history.push_back(res);
        }
        return res;
    }

    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_malwareDatabase.count(md5)) {
            res.isMalicious = true;
            res.threatName = m_malwareDatabase[md5];
            res.details = "Malicious hash match in Nalyzer+ DB.";
        }
        if (recordHistory) m_history.push_back(res);
    }
    return res;
}

#include <filesystem>
std::vector<ScanResult> AntivirusEngine::scanDirectory(const std::string& dirPath, int maxFiles, bool recordSummary) {
    std::vector<ScanResult> results;
    int count = 0;
    int threats = 0;
    try {
        for (const auto& entry : fs::recursive_directory_iterator(dirPath, fs::directory_options::skip_permission_denied)) {
            if (!fs::is_regular_file(entry)) continue;
            ScanResult one = scanFile(entry.path().string(), false);
            results.push_back(one);
            if (one.isMalicious) threats++;
            count++;
            if (count >= maxFiles) break;
        }
    } catch (...) {
    }

    if (recordSummary && !results.empty()) {
        ScanResult summary;
        summary.filePath = dirPath;
        summary.isMalicious = threats > 0;
        summary.threatName = threats == 0 ? "Clean" : (threats == 1 ? "1 threat" : std::to_string(threats) + " threats");
        summary.details = "Scanned " + std::to_string(results.size()) + " files in \"" + dirPath + "\". Threats: " + std::to_string(threats) + ".";
        pushHistoryEntry(summary);
    }
    return results;
}

std::vector<ScanResult> AntivirusEngine::getScanHistory() {
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_history;
}

std::string AntivirusEngine::md5HexOfFile(const std::string& filePath) {
    return calculateHash(filePath, "MD5");
}

std::string AntivirusEngine::calculateHash(const std::string& filePath, const std::string& algo) {
    std::ifstream file(filePath, std::ios::binary);
    if (!file) return "";

    BCRYPT_ALG_HANDLE hAlg = NULL;
    BCRYPT_HASH_HANDLE hHash = NULL;
    DWORD cbHashObject = 0, cbHash = 0, cbData = 0;
    std::vector<BYTE> pbHashObject, pbHash;

    if (BCryptOpenAlgorithmProvider(&hAlg, BCRYPT_MD5_ALGORITHM, NULL, 0) != 0) return "";
    if (BCryptGetProperty(hAlg, BCRYPT_OBJECT_LENGTH, (PBYTE)&cbHashObject, sizeof(DWORD), &cbData, 0) != 0) { BCryptCloseAlgorithmProvider(hAlg, 0); return ""; }
    
    pbHashObject.resize(cbHashObject);
    if (BCryptGetProperty(hAlg, BCRYPT_HASH_LENGTH, (PBYTE)&cbHash, sizeof(DWORD), &cbData, 0) != 0) { BCryptCloseAlgorithmProvider(hAlg, 0); return ""; }
    
    pbHash.resize(cbHash);
    if (BCryptCreateHash(hAlg, &hHash, pbHashObject.data(), cbHashObject, NULL, 0, 0) != 0) { BCryptCloseAlgorithmProvider(hAlg, 0); return ""; }

    char buffer[4096];
    while (file.read(buffer, sizeof(buffer))) {
        BCryptHashData(hHash, (PBYTE)buffer, (ULONG)file.gcount(), 0);
    }
    BCryptHashData(hHash, (PBYTE)buffer, (ULONG)file.gcount(), 0);

    BCryptFinishHash(hHash, pbHash.data(), cbHash, 0);

    std::stringstream ss;
    for (BYTE b : pbHash) ss << std::hex << std::setw(2) << std::setfill('0') << (int)b;

    if (hHash) BCryptDestroyHash(hHash);
    if (hAlg) BCryptCloseAlgorithmProvider(hAlg, 0);

    return ss.str();
}

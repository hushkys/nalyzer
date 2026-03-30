#pragma once
#include <string>
#include <vector>
#include <mutex>
#include <thread>
#include <atomic>
#include <map>

struct ScanResult {
    bool isMalicious;
    std::string threatName;
    std::string details;
    std::string filePath;
};

class AntivirusEngine {
public:
    static void init();
    bool initialize() { init(); return true; }  // Instance method for compatibility
    static ScanResult scanFile(const std::string& filePath, bool recordHistory = true);
    static std::vector<ScanResult> scanDirectory(const std::string& dirPath, int maxFiles = 100, bool recordSummary = true);
    static std::vector<ScanResult> getScanHistory();
    static void pushHistoryEntry(const ScanResult& entry);
    static size_t getSignatureCount();
    static bool isRealTimeProtectionActive();

    static void startRealTimeProtection();
    static void stopRealTimeProtection();
    static ScanResult cloudScan(const std::string& hash);
    static std::string md5HexOfFile(const std::string& filePath);

private:
    static void fetchLatestSignatures();
    static std::string calculateHash(const std::string& filePath, const std::string& algo);
    static std::map<std::string, std::string> m_malwareDatabase; // Hash -> Name
    static std::vector<ScanResult> m_history;
    static std::mutex m_mutex;
    static std::atomic<bool> m_isMonitoring;
    static std::thread m_monitorThread;
    static void monitorWork();
};

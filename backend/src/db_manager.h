#pragma once
#include <string>
#include <vector>
#include <map>

struct LogEntry {
    int id;
    std::string timestamp;
    std::string type;
    std::string details;
};

struct IncidentEntry {
    int id;
    std::string timestamp;
    std::string severity;
    std::string message;
};

struct TelemetryPoint {
    std::string timestamp;
    int processes;
    int sockets;
};

class DBManager {
public:
    static bool init();
    static bool initialize() { return init(); }  // Alias for compatibility
    static bool insertLog(const std::string& type, const std::string& details);
    static std::vector<LogEntry> getLogs(int limit = 100);
    static std::vector<LogEntry> getLogsFiltered(const std::string& type, const std::string& since, int limit);
    
    static bool insertIncident(const std::string& severity, const std::string& message);
    static std::vector<IncidentEntry> getIncidents();
    
    static bool insertTelemetry(int processes, int sockets, double cpu, double ram);
    static std::vector<TelemetryPoint> getTelemetryHistory(int limit = 60);

    // Settings (key-value store)
    static bool setSetting(const std::string& key, const std::string& value);
    static std::string getSetting(const std::string& key, const std::string& defaultValue = "");
    static bool initSettings();

    // Cleanup & Stats
    static void cleanupOldLogs(int retentionDays);
    static void cleanupOldTelemetry(int retentionDays);
    static std::map<std::string, int> getLogStatistics(int days);
};

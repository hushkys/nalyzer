#include "db_manager.h"
#include "../third_party/sqlite3.h"
#include <iostream>
#include <algorithm>
#include <thread>
#include <chrono>

static sqlite3* db = nullptr;

bool DBManager::init() {
    int rc = sqlite3_open("nalyzer.db", &db);
    if (rc) {
        std::cerr << "Cannot open database: " << sqlite3_errmsg(db) << std::endl;
        return false;
    }

    // Enable WAL mode for better concurrent access
    sqlite3_exec(db, "PRAGMA journal_mode=WAL;", 0, 0, 0);
    sqlite3_exec(db, "PRAGMA synchronous=NORMAL;", 0, 0, 0);

    const char* sql =
        "CREATE TABLE IF NOT EXISTS Logs ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP, "
        "type TEXT, "
        "details TEXT);"

        "CREATE TABLE IF NOT EXISTS Incidents ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP, "
        "severity TEXT, "
        "message TEXT);"

        "CREATE TABLE IF NOT EXISTS TelemetryHistory ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP, "
        "processes INTEGER, "
        "sockets INTEGER, "
        "cpu REAL DEFAULT 0, "
        "ram REAL DEFAULT 0);"

        "CREATE TABLE IF NOT EXISTS Settings ("
        "key TEXT PRIMARY KEY, "
        "value TEXT NOT NULL);";

    char* errMsg = nullptr;
    rc = sqlite3_exec(db, sql, 0, 0, &errMsg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL Table Creation Error: " << errMsg << std::endl;
        sqlite3_free(errMsg);
        return false;
    }

    // Insert default settings if not present
    initSettings();

    // Start Retention Worker (Fáze 8.2)
    std::thread([]() {
        while (true) {
            std::string daysStr = DBManager::getSetting("log_retention_days", "2");
            int days = std::stoi(daysStr);
            DBManager::cleanupOldLogs(days);
            DBManager::cleanupOldTelemetry(days);
            std::this_thread::sleep_for(std::chrono::hours(1));
        }
    }).detach();

    return true;
}

bool DBManager::initSettings() {
    if (!db) return false;
    struct DefaultSetting { const char* key; const char* value; };
    DefaultSetting defaults[] = {
        {"protection_enabled", "true"},
        {"firewall_enabled", "true"},
        {"webfilter_enabled", "true"},
        {"siem_enabled", "true"},
        {"xdr_enabled", "true"},
        {"monitoring_enabled", "true"},
        {"dynfw_enabled", "true"},
        {"antivirus_enabled", "false"},
        {"log_retention_days", "2"},
        {"log_verbosity", "normal"},
        {"telemetry_interval_sec", "3"},
        {"theme", "dark"},
        {"accent_color", "#06b6d4"},
        {"font_size", "13"},
        {"animation_speed", "normal"},
        {"auto_block_threats", "false"},
        {"log_export_format", "csv"},
        {nullptr, nullptr}
    };

    for (int i = 0; defaults[i].key != nullptr; i++) {
        const char* sql = "INSERT OR IGNORE INTO Settings (key, value) VALUES (?, ?);";
        sqlite3_stmt* stmt;
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
            sqlite3_bind_text(stmt, 1, defaults[i].key, -1, SQLITE_STATIC);
            sqlite3_bind_text(stmt, 2, defaults[i].value, -1, SQLITE_STATIC);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
        }
    }
    return true;
}

bool DBManager::setSetting(const std::string& key, const std::string& value) {
    if (!db) return false;
    const char* sql = "INSERT OR REPLACE INTO Settings (key, value) VALUES (?, ?);";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, key.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, value.c_str(), -1, SQLITE_STATIC);
    bool result = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return result;
}

std::string DBManager::getSetting(const std::string& key, const std::string& defaultValue) {
    if (!db) return defaultValue;
    const char* sql = "SELECT value FROM Settings WHERE key = ?;";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return defaultValue;
    sqlite3_bind_text(stmt, 1, key.c_str(), -1, SQLITE_STATIC);
    std::string result = defaultValue;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        const char* val = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        if (val) result = val;
    }
    sqlite3_finalize(stmt);
    return result;
}

bool DBManager::insertLog(const std::string& type, const std::string& details) {
    if (!db) return false;
    sqlite3_stmt* stmt;
    const char* sql = "INSERT INTO Logs (type, details) VALUES (?, ?);";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, type.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, details.c_str(), -1, SQLITE_STATIC);
    bool result = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return result;
}

std::vector<LogEntry> DBManager::getLogs(int limit) {
    std::vector<LogEntry> logs;
    if (!db) return logs;
    sqlite3_stmt* stmt;
    const char* sql = "SELECT id, timestamp, type, details FROM Logs ORDER BY id DESC LIMIT ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return logs;
    sqlite3_bind_int(stmt, 1, limit);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        LogEntry log;
        log.id = sqlite3_column_int(stmt, 0);
        log.timestamp = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        log.type = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        log.details = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        logs.push_back(log);
    }
    sqlite3_finalize(stmt);
    return logs;
}

std::vector<LogEntry> DBManager::getLogsFiltered(const std::string& type, const std::string& since, int limit) {
    std::vector<LogEntry> logs;
    if (!db) return logs;
    sqlite3_stmt* stmt;

    std::string sql = "SELECT id, timestamp, type, details FROM Logs WHERE 1=1";
    if (!type.empty() && type != "ALL") sql += " AND type LIKE ?";
    if (!since.empty()) sql += " AND timestamp >= ?";
    sql += " ORDER BY id DESC LIMIT ?;";

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) return logs;

    int bindIdx = 1;
    if (!type.empty() && type != "ALL") {
        std::string likePattern = "%" + type + "%";
        sqlite3_bind_text(stmt, bindIdx++, likePattern.c_str(), -1, SQLITE_TRANSIENT);
    }
    if (!since.empty()) {
        sqlite3_bind_text(stmt, bindIdx++, since.c_str(), -1, SQLITE_STATIC);
    }
    sqlite3_bind_int(stmt, bindIdx, limit);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        LogEntry log;
        log.id = sqlite3_column_int(stmt, 0);
        log.timestamp = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        log.type = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        log.details = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        logs.push_back(log);
    }
    sqlite3_finalize(stmt);
    return logs;
}

bool DBManager::insertIncident(const std::string& severity, const std::string& message) {
    if (!db) return false;
    sqlite3_stmt* stmt;
    const char* sql = "INSERT INTO Incidents (severity, message) VALUES (?, ?);";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, severity.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, message.c_str(), -1, SQLITE_STATIC);
    bool result = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);
    return result;
}

std::vector<IncidentEntry> DBManager::getIncidents() {
    std::vector<IncidentEntry> incidents;
    if (!db) return incidents;
    sqlite3_stmt* stmt;
    const char* sql = "SELECT id, timestamp, severity, message FROM Incidents ORDER BY id DESC LIMIT 50;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return incidents;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        IncidentEntry inc;
        inc.id = sqlite3_column_int(stmt, 0);
        inc.timestamp = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        inc.severity = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        inc.message = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        incidents.push_back(inc);
    }
    sqlite3_finalize(stmt);
    return incidents;
}

bool DBManager::insertTelemetry(int processes, int sockets, double cpu, double ram) {
    if (!db) return false;
    sqlite3_stmt* stmt;
    const char* sql = "INSERT INTO TelemetryHistory (processes, sockets, cpu, ram) VALUES (?, ?, ?, ?);";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(stmt, 1, processes);
    sqlite3_bind_int(stmt, 2, sockets);
    sqlite3_bind_double(stmt, 3, cpu);
    sqlite3_bind_double(stmt, 4, ram);
    bool result = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt);

    // Keep only last 2000 entries
    sqlite3_exec(db, "DELETE FROM TelemetryHistory WHERE id NOT IN (SELECT id FROM TelemetryHistory ORDER BY id DESC LIMIT 2000);", 0, 0, 0);
    return result;
}

std::vector<TelemetryPoint> DBManager::getTelemetryHistory(int limit) {
    std::vector<TelemetryPoint> points;
    if (!db) return points;
    sqlite3_stmt* stmt;
    const char* sql = "SELECT timestamp, processes, sockets FROM TelemetryHistory ORDER BY id DESC LIMIT ?;";
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return points;
    sqlite3_bind_int(stmt, 1, limit);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        TelemetryPoint p;
        p.timestamp = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        p.processes = sqlite3_column_int(stmt, 1);
        p.sockets = sqlite3_column_int(stmt, 2);
        points.push_back(p);
    }
    sqlite3_finalize(stmt);
    std::reverse(points.begin(), points.end());
    return points;
}

void DBManager::cleanupOldLogs(int retentionDays) {
    if (!db || retentionDays <= 0) return;
    char sql[256];
    snprintf(sql, sizeof(sql),
        "DELETE FROM Logs WHERE timestamp < datetime('now', '-%d days');", retentionDays);
    sqlite3_exec(db, sql, 0, 0, 0);
    sqlite3_exec(db, "DELETE FROM Incidents WHERE timestamp < datetime('now', '-30 days');", 0, 0, 0);
    sqlite3_exec(db, "PRAGMA wal_checkpoint(TRUNCATE);", 0, 0, 0);
}

void DBManager::cleanupOldTelemetry(int retentionDays) {
    if (!db || retentionDays <= 0) return;
    char sql[256];
    snprintf(sql, sizeof(sql),
        "DELETE FROM TelemetryHistory WHERE timestamp < datetime('now', '-%d days');", retentionDays);
    sqlite3_exec(db, sql, 0, 0, 0);
}

std::map<std::string, int> DBManager::getLogStatistics(int days) {
    std::map<std::string, int> stats;
    std::string sql = "SELECT type, COUNT(*) FROM logs WHERE timestamp >= datetime('now', '-" + std::to_string(days) + " days') GROUP BY type;";
    sqlite3_stmt* stmt;
    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, NULL) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            std::string type = (const char*)sqlite3_column_text(stmt, 0);
            int count = sqlite3_column_int(stmt, 1);
            stats[type] = count;
        }
    }
    sqlite3_finalize(stmt);
    return stats;
}

#include "server.h"
#include "sys_monitor.h"
#include "db_manager.h"
#include "vpn_monitor.h"
#include "security_scanner.h"
#include "firewall_manager.h"
#include "domain_blocker.h"
#include "threat_intel_manager.h"
#include "antivirus_engine.h"
#include "packet_sniffer.h"
#include "monitoring_engine.h"
#include "xdr_engine.h"
#include "settings_manager.h"

#include "../third_party/httplib.h"
#include "../third_party/json.hpp"

#include <iostream>
#include <thread>
#include <chrono>
#include <filesystem>
#include <cstdlib>

using json = nlohmann::json;

// Global protection state
static bool g_protectionEnabled = true;

#include "network_tools.h"

#include "cve_scanner.h"
#include "rdp_handler.h"
#include "auth_manager.h"

bool Server::isProtectionEnabled() {
    return g_protectionEnabled;
}


void Server::start(int port, const std::string& publicDir) {
    httplib::Server svr;

    // CORS support
    svr.set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Methods", "POST, GET, OPTIONS, DELETE"},
        {"Access-Control-Allow-Headers", "Content-Type"}
    });

    auto ret = svr.set_mount_point("/", publicDir);
    if (!ret) {
        std::cerr << "[!] Warning: '" << publicDir << "' directory not found. Frontend GUI won't load." << std::endl;
    }

    // Force no-cache for all static files to prevent persistent UI issues
    svr.set_file_request_handler([](const httplib::Request&, httplib::Response& res) {
        res.set_header("Cache-Control", "no-store, no-cache, must-revalidate, max-age=0");
        res.set_header("Pragma", "no-cache");
        res.set_header("Expires", "0");
    });

    svr.Options(R"(.*)", [](const httplib::Request&, httplib::Response& res) {
        res.status = 200;
    });

    svr.Get("/api/status", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(R"({"status":"ok","version":"3.0.0","name":"Nalyzer+ Backend"})", "application/json");
    });

    // ─── PROCESSES ────────────────────────────────────────────────────────
    svr.Get("/api/processes", [](const httplib::Request&, httplib::Response& res) {
        auto processes = SysMonitor::getProcesses();
        json response = json::array();
        for (const auto& p : processes) {
            response.push_back(json{
                {"pid", p.pid},
                {"name", p.name},
                {"path", p.path},
                {"threads", p.threads},
                {"memoryUsage", p.memoryUsage}
            });
        }
        res.set_content(response.dump(), "application/json");
    });

    // ─── NETWORK ─────────────────────────────────────────────────────────
    svr.Get("/api/network", [](const httplib::Request&, httplib::Response& res) {
        auto sockets = SysMonitor::getActiveSockets();
        json response = json::array();
        for (const auto& s : sockets) {
            response.push_back(json{
                {"protocol", s.protocol},
                {"localAddress", s.localAddress},
                {"localPort", s.localPort},
                {"remoteAddress", s.remoteAddress},
                {"remotePort", s.remotePort},
                {"state", s.state},
                {"pid", s.pid}
            });
        }
        res.set_content(response.dump(), "application/json");
    });

    // ─── LOGS ────────────────────────────────────────────────────────────
    svr.Get("/api/logs", [](const httplib::Request& req, httplib::Response& res) {
        std::string typeFilter = req.has_param("type") ? req.get_param_value("type") : "";
        std::string since = req.has_param("since") ? req.get_param_value("since") : "";
        int limit = req.has_param("limit") ? std::stoi(req.get_param_value("limit")) : 200;
        if (limit > 1000) limit = 1000;

        std::vector<LogEntry> logs;
        if (typeFilter.empty() && since.empty()) {
            logs = DBManager::getLogs(limit);
        } else {
            logs = DBManager::getLogsFiltered(typeFilter, since, limit);
        }

        json response = json::array();
        for (const auto& l : logs) {
            response.push_back(json{{"id", l.id}, {"timestamp", l.timestamp}, {"type", l.type}, {"details", l.details}});
        }
        res.set_content(response.dump(), "application/json");
    });

    // ─── INCIDENTS ───────────────────────────────────────────────────────
    svr.Get("/api/incidents", [](const httplib::Request&, httplib::Response& res) {
        auto incidents = DBManager::getIncidents();
        json response = json::array();
        for (const auto& i : incidents) {
            response.push_back(json{{"id", i.id}, {"timestamp", i.timestamp}, {"severity", i.severity}, {"message", i.message}});
        }
        res.set_content(response.dump(), "application/json");
    });

    // ─── REMOTE MANAGEMENT (FÁZE 0) ──────────────────────────────────────
    svr.Get("/api/remote/desktop", [](const httplib::Request& req, httplib::Response& res) {
        // Security Check (JWT / Token)
        std::string auth = req.get_header_value("Authorization");
        if (!AuthManager::validate(auth)) {
            res.status = 401;
            res.set_content("Unauthorized", "text/plain");
            return;
        }

        auto buffer = RDPHandler::captureScreenSync();
        if (buffer.empty()) {
            res.status = 500;
            res.set_content("Capture failed", "text/plain");
            return;
        }
        res.set_content((const char*)buffer.data(), buffer.size(), "image/jpeg");
    });

    svr.WebSocket("/api/ws/remote", [](const httplib::Request& req, httplib::ws::WebSocket& ws) {
        // We can do authentication via query param "token"
        std::string auth = req.has_param("token") ? req.get_param_value("token") : "";
        if (!AuthManager::validate(auth)) {
            ws.close(httplib::ws::CloseStatus::PolicyViolation, "Unauthorized");
            return;
        }

        std::shared_ptr<std::atomic<bool>> active = std::make_shared<std::atomic<bool>>(true);
        
        std::thread sender([&ws, active]() {
            while (*active && ws.is_open()) {
                auto buffer = RDPHandler::captureScreenSync();
                if (!buffer.empty()) {
                    if (!ws.send((const char*)buffer.data(), buffer.size())) break;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(33)); // ~30 FPS
            }
        });

        std::string msg;
        while (ws.read(msg)) {
            try {
                auto body = json::parse(msg);
                if (body.contains("x") && body.contains("y")) {
                    double x_norm = body["x"];
                    double y_norm = body["y"];
                    std::string type = body.contains("type") ? body["type"] : "move";

                    INPUT input = {0};
                    input.type = INPUT_MOUSE;
                    input.mi.dwFlags = MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_MOVE | 0x4000;
                    input.mi.dx = (long)(x_norm * 65535);
                    input.mi.dy = (long)(y_norm * 65535);
                    SendInput(1, &input, sizeof(INPUT));

                    if (type == "click") {
                        input.mi.dwFlags = MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_LEFTDOWN | 0x4000;
                        SendInput(1, &input, sizeof(INPUT));
                        input.mi.dwFlags = MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_LEFTUP | 0x4000;
                        SendInput(1, &input, sizeof(INPUT));
                    }
                    else if (type == "rclick") {
                        input.mi.dwFlags = MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_RIGHTDOWN | 0x4000;
                        SendInput(1, &input, sizeof(INPUT));
                        input.mi.dwFlags = MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_RIGHTUP | 0x4000;
                        SendInput(1, &input, sizeof(INPUT));
                    }
                }
                else if (body.contains("key")) {
                    // Basic keyboard support
                    int keyCode = body["key"];
                    INPUT input = {0};
                    input.type = INPUT_KEYBOARD;
                    input.ki.wVk = keyCode;
                    SendInput(1, &input, sizeof(INPUT));
                    input.ki.dwFlags = KEYEVENTF_KEYUP;
                    SendInput(1, &input, sizeof(INPUT));
                }
            } catch (...) {}
        }

        *active = false;
        sender.join();
    });

    // ─── REMOTE INPUT (FÁZE 0.3) ─────────────────────────────────────────
    svr.Post("/api/remote/input", [](const httplib::Request& req, httplib::Response& res) {
        // Security Check
        std::string auth = req.get_header_value("Authorization");
        if (!AuthManager::validate(auth)) {
            res.status = 401; res.set_content("Unauthorized", "text/plain"); return;
        }

        try {
            auto body = json::parse(req.body);
            if (body.contains("x") && body.contains("y")) {
                double x_norm = body["x"]; // 0.0 to 1.0
                double y_norm = body["y"];
                std::string type = body.contains("type") ? body["type"] : "click";

                INPUT input = {0};
                input.type = INPUT_MOUSE;
                input.mi.dwFlags = MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_MOVE | 0x4000; // 0x4000 is MOUSEEVENTF_VIRTUALDESK
                input.mi.dx = (long)(x_norm * 65535);
                input.mi.dy = (long)(y_norm * 65535);
                SendInput(1, &input, sizeof(INPUT));

                if (type == "click") {
                    input.mi.dwFlags = MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_LEFTDOWN | 0x4000;
                    SendInput(1, &input, sizeof(INPUT));
                    input.mi.dwFlags = MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_LEFTUP | 0x4000;
                    SendInput(1, &input, sizeof(INPUT));
                }
                res.set_content(R"({"success":true})", "application/json");
            } else { res.status = 400; res.set_content(R"({"error":"Missing coords"})", "application/json"); }
        } catch (...) { res.status = 400; res.set_content(R"({"error":"Invalid JSON"})", "application/json"); }
    });

    // ─── KILL PROCESS ────────────────────────────────────────────────────
    svr.Post("/api/kill", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            if (body.contains("pid")) {
                unsigned long pid = body["pid"];
                bool success = SysMonitor::killProcess(pid);
                res.set_content(json{{"success", success}}.dump(), "application/json");
            } else { res.status = 400; res.set_content(R"({"error":"Missing pid"})", "application/json"); }
        } catch (...) { res.status = 400; res.set_content(R"({"error":"Invalid JSON"})", "application/json"); }
    });

    // ─── VPN STATUS ──────────────────────────────────────────────────────
    svr.Get("/api/vpn_status", [](const httplib::Request&, httplib::Response& res) {
        auto vpn = VpnMonitor::checkVpn();
        json response = json::object({{"isActive", vpn.isActive}, {"adapterName", vpn.adapterName}, {"ipAddress", vpn.ipAddress}});
        res.set_content(response.dump(), "application/json");
    });

    // ─── SECURITY POSTURE ─────────────────────────────────────────────────
    svr.Get("/api/security_posture", [](const httplib::Request&, httplib::Response& res) {
        auto vulns = SecurityScanner::scanSystem();
        json response = json::array();
        for (const auto& v : vulns) {
            response.push_back(json{
                {"id", v.id}, 
                {"name", v.name}, 
                {"description", v.description},
                {"remediation", v.remediation},
                {"severity", v.severity}, 
                {"isMitigated", v.isMitigated}, 
                {"mitigateAction", v.mitigateAction}
            });
        }
        res.set_content(response.dump(), "application/json");
    });

    // ─── MITIGATE ─────────────────────────────────────────────────────────
    svr.Post("/api/mitigate", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            if (body.contains("action")) {
                std::string action = body["action"];
                bool success = SecurityScanner::mitigateVulnerability(action);
                res.set_content(json{{"success", success}}.dump(), "application/json");
            } else { res.status = 400; res.set_content(R"({"error":"Missing action"})", "application/json"); }
        } catch (...) { res.status = 400; res.set_content(R"({"error":"Invalid JSON"})", "application/json"); }
    });

    // ─── FIREWALL RULES ───────────────────────────────────────────────────
    svr.Get("/api/firewall/rules", [](const httplib::Request&, httplib::Response& res) {
        auto rules = FirewallManager::getRules();
        json response = json::array();
        for (const auto& r : rules) {
            response.push_back(json{{"name", r.name}, {"action", r.action}, {"appPath", r.appPath}, {"direction", r.direction}});
        }
        res.set_content(response.dump(), "application/json");
    });

    svr.Post("/api/firewall/block", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            if (body.contains("appPath")) {
                std::string appPath = body["appPath"];
                int direction = body.contains("direction") ? body["direction"].get<int>() : 2;
                bool success = FirewallManager::blockApplication(appPath, direction);
                DBManager::insertLog("FIREWALL", "Blocked application: " + appPath);
                res.set_content(json{{"success", success}}.dump(), "application/json");
            } else { res.status = 400; res.set_content(R"({"error":"Missing appPath"})", "application/json"); }
        } catch (...) { res.status = 400; res.set_content(R"({"error":"Invalid JSON"})", "application/json"); }
    });

    svr.Post("/api/firewall/unblock", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            if (body.contains("appPath")) {
                std::string appPath = body["appPath"];
                bool success = FirewallManager::unblockApplication(appPath);
                DBManager::insertLog("FIREWALL", "Unblocked application: " + appPath);
                res.set_content(json{{"success", success}}.dump(), "application/json");
            } else { res.status = 400; res.set_content(R"({"error":"Missing appPath"})", "application/json"); }
        } catch (...) { res.status = 400; res.set_content(R"({"error":"Invalid JSON"})", "application/json"); }
    });

    // ─── FIREWALL DOMAINS ─────────────────────────────────────────────────
    svr.Get("/api/firewall/domains", [](const httplib::Request&, httplib::Response& res) {
        auto domains = DomainBlocker::getBlockedDomains();
        json response = domains;
        res.set_content(response.dump(), "application/json");
    });

    svr.Post("/api/firewall/domains/block", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            if (body.contains("domain")) {
                std::string domain = body["domain"];
                bool success = DomainBlocker::blockDomain(domain);
                DBManager::insertLog("WEBFILTER", "Blocked domain: " + domain);
                res.set_content(json{{"success", success}}.dump(), "application/json");
            } else { res.status = 400; res.set_content(R"({"error":"Missing domain"})", "application/json"); }
        } catch (...) { res.status = 400; res.set_content(R"({"error":"Invalid JSON"})", "application/json"); }
    });

    svr.Post("/api/firewall/domains/unblock", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            if (body.contains("domain")) {
                std::string domain = body["domain"];
                bool success = DomainBlocker::unblockDomain(domain);
                DBManager::insertLog("WEBFILTER", "Unblocked domain: " + domain);
                res.set_content(json{{"success", success}}.dump(), "application/json");
            } else { res.status = 400; res.set_content(R"({"error":"Missing domain"})", "application/json"); }
        } catch (...) { res.status = 400; res.set_content(R"({"error":"Invalid JSON"})", "application/json"); }
    });

    // ─── FIREWALL IP BLOCK ────────────────────────────────────────────────
    svr.Post("/api/firewall/block_ip", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            if (body.contains("ip") && body.contains("label")) {
                std::string ip = body["ip"];
                std::string label = body["label"];
                bool success = FirewallManager::blockIP(ip, label);
                DBManager::insertLog("THREAT_INTEL", "Blocked IP range: " + ip + " (" + label + ")");
                res.set_content(json{{"success", success}}.dump(), "application/json");
            } else { res.status = 400; res.set_content(R"({"error":"Missing ip or label"})", "application/json"); }
        } catch (...) { res.status = 400; res.set_content(R"({"error":"Invalid JSON"})", "application/json"); }
    });

    svr.Post("/api/firewall/unblock_ip", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            if (body.contains("ip") && body.contains("label")) {
                std::string ip = body["ip"];
                std::string label = body["label"];
                bool success = FirewallManager::unblockIP(ip, label);
                DBManager::insertLog("THREAT_INTEL", "Unblocked IP range: " + ip + " (" + label + ")");
                res.set_content(json{{"success", success}}.dump(), "application/json");
            } else { res.status = 400; res.set_content(R"({"error":"Missing ip or label"})", "application/json"); }
        } catch (...) { res.status = 400; res.set_content(R"({"error":"Invalid JSON"})", "application/json"); }
    });

    // ─── TELEMETRY ────────────────────────────────────────────────────────
    svr.Get("/api/telemetry", [](const httplib::Request&, httplib::Response& res) {
        auto t = SysMonitor::getTelemetry();
        double cpu = SysMonitor::getCpuUsage();
        double ram = SysMonitor::getRamUsage();
        DBManager::insertTelemetry(t.runningProcessesCount, t.activeSocketsCount, cpu, ram);
        json response = json::object({
            {"totalDiskSpace", t.totalDiskSpace},
            {"freeDiskSpace", t.freeDiskSpace},
            {"systemUptimeSeconds", t.systemUptimeSeconds},
            {"activeSocketsCount", t.activeSocketsCount},
            {"runningProcessesCount", t.runningProcessesCount},
            {"cpuUsage", cpu},
            {"ramUsage", ram}
        });        res.set_content(response.dump(), "application/json");
    });

    svr.Get("/api/telemetry/history", [](const httplib::Request&, httplib::Response& res) {
        auto history = DBManager::getTelemetryHistory(120);
        json arr = json::array();
        for (const auto& p : history) {
            arr.push_back(json{{"t", p.timestamp}, {"processes", p.processes}, {"sockets", p.sockets}});
        }
        res.set_content(arr.dump(), "application/json");
    });

    // ─── DETAILED MONITORING ──────────────────────────────────────────────
    svr.Get("/api/monitoring/detailed", [](const httplib::Request&, httplib::Response& res) {
        auto dt = SysMonitor::getDetailedTelemetry();
        json response = json::object({
            {"cpuUsage", dt.cpuUsagePercent},
            {"ramUsage", dt.ramUsagePercent},
            {"gpuUsage", dt.gpuUsagePercent}, // New
            {"cpuTemp", dt.cpuTemp},          // New
            {"gpuTemp", dt.gpuTemp},          // New
            {"totalRam", dt.totalRam},
            {"availableRam", dt.availableRam},
            {"usedRam", dt.usedRam},
            {"totalDisk", dt.totalDisk},
            {"freeDisk", dt.freeDisk},
            {"systemUptimeSeconds", dt.systemUptimeSeconds},
            {"activeSocketsCount", dt.activeSocketsCount},
            {"runningProcessesCount", dt.runningProcessesCount},
            {"netBytesSent", dt.netBytesSent},
            {"netBytesRecv", dt.netBytesRecv},
            {"diskReadBytes", dt.diskReadBytes},
            {"diskWriteBytes", dt.diskWriteBytes}
        });        res.set_content(response.dump(), "application/json");
    });

    svr.Get("/api/monitoring/health", [](const httplib::Request&, httplib::Response& res) {
        auto metrics = MonitoringEngine::getLatestMetrics();
        json response = json::array();
        for (const auto& m : metrics) {
            response.push_back(json{{"name", m.name}, {"value", m.value}, {"status", m.status}});
        }
        res.set_content(response.dump(), "application/json");
    });

    svr.Get("/api/sniffer/data", [](const httplib::Request&, httplib::Response& res) {
        auto packets = PacketSniffer::getLatestPackets();
        json response = json::array();
        for (const auto& p : packets) {
            response.push_back(json{{"sourceIp", p.sourceIp}, {"destIp", p.destIp}, {"protocol", p.protocol}, {"length", p.length}});
        }
        res.set_content(response.dump(), "application/json");
    });

    svr.Get("/api/monitoring/services", [](const httplib::Request&, httplib::Response& res) {
        auto services = SysMonitor::getServices();
        json response = json::array();
        for (const auto& s : services) {
            response.push_back(json{
                {"name", s.name},
                {"displayName", s.displayName},
                {"status", s.status}
            });
        }
        res.set_content(response.dump(), "application/json");
    });

    // ─── SETTINGS ─────────────────────────────────────────────────────────
    svr.Get("/api/settings", [](const httplib::Request&, httplib::Response& res) {
        // Return all known settings
        json response = json::object({
            {"protection_enabled", DBManager::getSetting("protection_enabled", "true")},
            {"firewall_enabled", DBManager::getSetting("firewall_enabled", "true")},
            {"webfilter_enabled", DBManager::getSetting("webfilter_enabled", "true")},
            {"siem_enabled", DBManager::getSetting("siem_enabled", "true")},
            {"xdr_enabled", DBManager::getSetting("xdr_enabled", "true")},
            {"monitoring_enabled", DBManager::getSetting("monitoring_enabled", "true")},
            {"dynfw_enabled", DBManager::getSetting("dynfw_enabled", "true")},
            {"antivirus_enabled", DBManager::getSetting("antivirus_enabled", "false")},
            {"log_retention_days", DBManager::getSetting("log_retention_days", "2")},
            {"log_verbosity", DBManager::getSetting("log_verbosity", "normal")},
            {"telemetry_interval_sec", DBManager::getSetting("telemetry_interval_sec", "3")},
            {"theme", DBManager::getSetting("theme", "dark")},
            {"accent_color", DBManager::getSetting("accent_color", "#06b6d4")},
            {"font_size", DBManager::getSetting("font_size", "13")},
            {"animation_speed", DBManager::getSetting("animation_speed", "normal")},
            {"auto_block_threats", DBManager::getSetting("auto_block_threats", "false")},
            {"xdr_auto_remediate", DBManager::getSetting("xdr_auto_remediate", "true")},
            {"log_export_format", DBManager::getSetting("log_export_format", "csv")}
        });        res.set_content(response.dump(), "application/json");
    });

    svr.Post("/api/settings", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            int saved = 0;
            for (auto& [key, val] : body.items()) {
                std::string strVal = val.is_string() ? val.get<std::string>() : val.dump();
                if (DBManager::setSetting(key, strVal)) saved++;
            }
            DBManager::insertLog("SETTINGS", "Settings updated (" + std::to_string(saved) + " keys)");
            res.set_content(json{{"success", true}, {"saved", saved}}.dump(), "application/json");
        } catch (...) { res.status = 400; res.set_content(R"({"error":"Invalid JSON"})", "application/json"); }
    });

    // ─── SYSTEM ENABLE/DISABLE ────────────────────────────────────────────
    svr.Post("/api/system/disable", [](const httplib::Request&, httplib::Response& res) {
        g_protectionEnabled = false;
        DBManager::setSetting("protection_enabled", "false");
        DBManager::insertLog("SECURITY", "PROTECTION DISABLED by user");
        res.set_content(json{{"success", true}, {"protection_enabled", false}}.dump(), "application/json");
    });

    svr.Post("/api/system/enable", [](const httplib::Request&, httplib::Response& res) {
        g_protectionEnabled = true;
        DBManager::setSetting("protection_enabled", "true");
        DBManager::insertLog("SECURITY", "Protection re-enabled by user");
        res.set_content(json{{"success", true}, {"protection_enabled", true}}.dump(), "application/json");
    });

    svr.Post("/api/system/uninstall", [](const httplib::Request&, httplib::Response& res) {
        // Find UninstallString in Registry
        HKEY hKey;
        const char* keyPath = "SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\{7C2A9B80-0F22-4D6F-9311-8F3C9E2D1B03}_is1";
        char uninstallCmd[512] = {0};
        DWORD bufSize = sizeof(uninstallCmd);

        if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, keyPath, 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
            if (RegQueryValueExA(hKey, "UninstallString", NULL, NULL, (LPBYTE)uninstallCmd, &bufSize) == ERROR_SUCCESS) {
                RegCloseKey(hKey);
                std::string cmd = std::string(uninstallCmd) + " /SILENT"; // Optional silent if desired, but user might want the wizard
                // We run without /SILENT as the user asked for "their own uninstaller" logic anyway
                DBManager::insertLog("SYSTEM", "User triggered ABSOLUTE UNINSTALL. Launching uninstaller.");
                
                // Spawn the uninstaller process and detach
                WinExec(uninstallCmd, SW_SHOW); 
                res.set_content(R"({"success":true,"message":"Uninstaller launched"})", "application/json");
                return;
            }
            RegCloseKey(hKey);
        }
        res.status = 500;
        res.set_content(R"({"error":"Could not find uninstaller string"})", "application/json");
    });

    svr.Get("/api/system/status", [](const httplib::Request&, httplib::Response& res) {
        std::string enabled = DBManager::getSetting("protection_enabled", "true");
        res.set_content(json{{"protection_enabled", enabled == "true"}}.dump(), "application/json");
    });

    // ─── DYNFW / THREAT INTELLIGENCE ──────────────────────────────────────
    svr.Get("/api/dynfw/greylist", [](const httplib::Request&, httplib::Response& res) {
        auto liveGreylist = ThreatIntelManager::getGreylist();
        json response = json::array();
        for (const auto& entry : liveGreylist) {
            std::string sev = entry.severity >= 3 ? "Critical" : (entry.severity >= 2 ? "High" : (entry.severity >= 1 ? "Medium" : "Low"));
            response.push_back(json{
                {"ip", entry.ip},
                {"label", entry.label},
                {"severity", sev},
                {"severityLevel", entry.severity},
                {"timestamp", entry.timestamp},
                {"source", entry.source}
            });
        }
        res.set_content(response.dump(), "application/json");
    });

    // ─── ANTIVIRUS ────────────────────────────────────────────────────────
    svr.Post("/api/av/scan", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            if (body.contains("mode")) {
                std::string mode = body["mode"].get<std::string>();
                if (mode == "quick") {
                    std::vector<std::string> roots;
                    if (const char* t = std::getenv("TEMP")) roots.push_back(t);
                    if (const char* w = std::getenv("WINDIR")) roots.push_back(std::string(w) + "\\Temp");
                    roots.push_back("C:\\Windows\\Temp");
                    if (const char* up = std::getenv("USERPROFILE"))
                        roots.push_back(std::string(up) + "\\Downloads");

                    size_t totalFiles = 0;
                    int totalThreats = 0;
                    for (const auto& root : roots) {
                        std::error_code ec;
                        if (!std::filesystem::exists(root, ec)) continue;
                        auto part = AntivirusEngine::scanDirectory(root, 800, false);
                        totalFiles += part.size();
                        for (const auto& r : part)
                            if (r.isMalicious) totalThreats++;
                    }
                    ScanResult summary;
                    summary.filePath = "QUICK_SCAN";
                    summary.isMalicious = totalThreats > 0;
                    summary.threatName = totalThreats > 0 ? (std::to_string(totalThreats) + " threat(s)") : "Clean";
                    summary.details = "Quick scan: " + std::to_string(totalFiles) + " files (TEMP, Windows\\Temp, Downloads).";
                    AntivirusEngine::pushHistoryEntry(summary);
                    DBManager::insertLog("ANTIVIRUS", "Quick scan: " + std::to_string(totalFiles) + " files, threats=" + std::to_string(totalThreats));
                    res.set_content(json{
                        {"isMalicious", totalThreats > 0},
                        {"threatName", summary.threatName},
                        {"details", summary.details},
                        {"filePath", summary.filePath}
                    }.dump(), "application/json");
                    return;
                }
                if (mode == "full") {
                    auto results = AntivirusEngine::scanDirectory("C:\\", 8000, true);
                    int threats = 0;
                    for (const auto& r : results)
                        if (r.isMalicious) threats++;
                    DBManager::insertLog("ANTIVIRUS", "Full drive sample scan: " + std::to_string(results.size()) + " files (cap 8000).");
                    res.set_content(json{
                        {"isMalicious", threats > 0},
                        {"threatName", threats > 0 ? "Multiple Threats" : "Clean"},
                        {"details", "Scanned up to 8000 files on C:\\. Found " + std::to_string(threats) + " threat(s)."},
                        {"filePath", "C:\\"}
                    }.dump(), "application/json");
                    return;
                }
            }
            if (body.contains("filePath")) {
                std::string path = body["filePath"];
                std::error_code ec;
                if (std::filesystem::is_directory(path, ec)) {
                    auto results = AntivirusEngine::scanDirectory(path, 1500);
                    int threats = 0;
                    for (const auto& r : results) if (r.isMalicious) threats++;
                    
                    json response = json::object({
                        {"isMalicious", threats > 0},
                        {"threatName", threats > 0 ? "Multiple Threats" : "Clean"},
                        {"details", "Scanned " + std::to_string(results.size()) + " files. Found " + std::to_string(threats) + " threats."},
                        {"filePath", path}
        });                    DBManager::insertLog("ANTIVIRUS", "Recursive scan of " + path + ": " + std::to_string(results.size()) + " files scanned.");
                    res.set_content(response.dump(), "application/json");
                } else {
                    auto result = AntivirusEngine::scanFile(path);
                    json response = json::object({
                        {"isMalicious", result.isMalicious},
                        {"threatName", result.threatName},
                        {"details", result.details},
                        {"filePath", result.filePath}
        });                    DBManager::insertLog("ANTIVIRUS", "File scan completed: " + path + (result.isMalicious ? " [THREAT FOUND]" : " [CLEAN]"));
                    res.set_content(response.dump(), "application/json");
                }
            } else { res.status = 400; res.set_content(R"({"error":"Missing filePath or mode"})", "application/json"); }
        } catch (...) { res.status = 400; res.set_content(R"({"error":"Invalid JSON"})", "application/json"); }
    });

    svr.Get("/api/av/history", [](const httplib::Request&, httplib::Response& res) {
        auto history = AntivirusEngine::getScanHistory();
        json response = json::array();
        for (const auto& r : history) {
            response.push_back(json{
                {"isMalicious", r.isMalicious},
                {"threatName", r.threatName},
                {"filePath", r.filePath},
                {"details", r.details}
            });
        }
        res.set_content(response.dump(), "application/json");
    });

    svr.Get("/api/av/status", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(json{
            {"engine", "Nalyzer+ Multi-Hash Engine"},
            {"signatures", AntivirusEngine::getSignatureCount()},
            {"status", "ACTIVE"},
            {"rtp_active", AntivirusEngine::isRealTimeProtectionActive()}
        }.dump(), "application/json");
    });

    svr.Post("/api/av/monitor", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            bool enable = body.at("enable");
            if (enable) AntivirusEngine::startRealTimeProtection();
            else AntivirusEngine::stopRealTimeProtection();
            res.set_content(json{{"success", true}}.dump(), "application/json");
        } catch (...) { res.status = 400; }
    });

    svr.Post("/api/av/cloud_scan", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            ScanResult result;
            if (body.contains("filePath")) {
                std::string md5 = AntivirusEngine::md5HexOfFile(body["filePath"].get<std::string>());
                if (md5.empty()) {
                    res.status = 400;
                    res.set_content(R"({"error":"Could not hash file"})", "application/json");
                    return;
                }
                result = AntivirusEngine::cloudScan(md5);
            } else {
                result = AntivirusEngine::cloudScan(body.at("hash").get<std::string>());
            }
            res.set_content(json{
                {"isMalicious", result.isMalicious},
                {"threatName", result.threatName},
                {"details", result.details}
            }.dump(), "application/json");
        } catch (...) { res.status = 400; }
    });

    // ─── LOG CLEANUP ──────────────────────────────────────────────────────
    svr.Post("/api/logs/cleanup", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            int days = body.contains("days") ? body["days"].get<int>() : 2;
            DBManager::cleanupOldLogs(days);
            DBManager::cleanupOldTelemetry(days);
            DBManager::insertLog("ADMIN", "Manual log cleanup triggered (retention: " + std::to_string(days) + "d)");
            res.set_content(json{{"success", true}}.dump(), "application/json");
        } catch (...) { res.status = 400; res.set_content(R"({"error":"Invalid JSON"})", "application/json"); }
    });

    // ─── NETWORK TOOLS ────────────────────────────────────────────────────
    svr.Get("/api/network_tools/dns", [](const httplib::Request& req, httplib::Response& res) {
        std::string host = req.get_param_value("host");
        if (host.empty()) { res.status = 400; return; }
        auto results = NetworkTools::resolveDns(host);
        json arr = json::array();
        for (const auto& r : results) arr.push_back(json{{"type", r.type}, {"value", r.value}});
        res.set_content(arr.dump(), "application/json");
    });

    svr.Get("/api/network_tools/whois", [](const httplib::Request& req, httplib::Response& res) {
        std::string host = req.get_param_value("host");
        if (host.empty()) { res.status = 400; return; }
        std::string result = NetworkTools::whois(host);
        res.set_content(json{{"result", result}}.dump(), "application/json");
    });
    
    svr.Get("/api/network_tools/packets", [](const httplib::Request&, httplib::Response& res) {
        json arr = json::array();
        auto conns = NetworkTools::getActiveConnections();
        for (const auto& c : conns) {
            arr.push_back(json{
                {"src", c.src},
                {"dest", c.dest},
                {"protocol", c.protocol},
                {"length", c.length}
            });
        }
        auto raw = PacketSniffer::getLatestPackets();
        for (const auto& p : raw) {
            arr.push_back(json{
                {"src", p.sourceIp},
                {"dest", p.destIp},
                {"protocol", p.protocol},
                {"length", p.length}
            });
        }
        res.set_content(arr.dump(), "application/json");
    });

    svr.Get("/api/network_tools/traceroute", [](const httplib::Request& req, httplib::Response& res) {
        std::string host = req.get_param_value("host");
        if (host.empty()) { res.status = 400; res.set_content(R"({"error":"missing host"})", "application/json"); return; }
        auto lines = NetworkTools::traceroute(host);
        json arr = json::array();
        for (const auto& ln : lines) arr.push_back(ln);
        res.set_content(arr.dump(), "application/json");
    });

    // ─── INTELLIGENCE (CVE Scan) ──────────────────────────────────────────
    svr.Get("/api/intelligence/cve_scan", [](const httplib::Request&, httplib::Response& res) {
        auto vulns = CveScanner::scanVulnerabilities();
        json arr = json::array();
        for (const auto& v : vulns) {
            arr.push_back(json{
                {"softwareName", v.softwareName},
                {"currentVersion", v.currentVersion},
                {"cveId", v.cveId},
                {"severity", v.severity},
                {"description", v.description}
            });
        }
        res.set_content(arr.dump(), "application/json");
    });

    // ─── NETWORK TOOLS (port scan) ────────────────────────────────────────
    svr.Post("/api/network_tools/port_scan", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            std::string host = body.at("host");
            int start = body.at("startPort");
            int end = body.at("endPort");
            auto results = NetworkTools::scanPorts(host, start, end);
            json arr = json::array();
            for (const auto& r : results) {
                arr.push_back(json{{"port", r.port}, {"isOpen", r.isOpen}, {"service", r.service}});
            }
            res.set_content(arr.dump(), "application/json");
        } catch (...) { res.status = 400; res.set_content(R"({"error":"Invalid request"})", "application/json"); }
    });


    // ─── FIREWALL (Category) ──────────────────────────────────────────────
    svr.Post("/api/firewall/category", [](const httplib::Request& req, httplib::Response& res) {
        try {
            auto body = json::parse(req.body);
            std::string cat = body.at("category");
            bool block = body.at("block");
            bool ok = block ? DomainBlocker::blockCategory(cat) : DomainBlocker::unblockCategory(cat);
            res.set_content(ok ? R"({"status":"ok"})" : R"({"status":"error"})", "application/json");
        } catch (...) { res.status = 400; }
    });


    svr.Get("/api/logs/stats", [](const httplib::Request& req, httplib::Response& res) {
        int days = req.has_param("days") ? std::stoi(req.get_param_value("days")) : 7;
        auto stats = DBManager::getLogStatistics(days);
        json response = json::object();
        for (const auto& pair : stats) {
            response[pair.first] = pair.second;
        }
        res.set_content(response.dump(), "application/json");
    });
    std::cout << "Backend listening on http://localhost:" << port << std::endl;
    svr.listen("0.0.0.0", port);
}

#include "xdr_engine.h"
#include "sys_monitor.h"
#include "db_manager.h"
#include "server.h"
#include <windows.h>
#include <thread>
#include <chrono>
#include <set>
#include <string>
#include <algorithm>
#include <tlhelp32.h>

std::string to_lowercase(const std::string& s) {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return result;
}

DWORD GetParentProcessId(DWORD pid) {
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32);
    if (Process32First(hSnapshot, &pe32)) {
        do {
            if (pe32.th32ProcessID == pid) {
                CloseHandle(hSnapshot);
                return pe32.th32ParentProcessID;
            }
        } while (Process32Next(hSnapshot, &pe32));
    }
    CloseHandle(hSnapshot);
    return 0;
}

std::string GetProcessName(DWORD pid) {
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) return "";
    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32);
    if (Process32First(hSnapshot, &pe32)) {
        do {
            if (pe32.th32ProcessID == pid) {
                CloseHandle(hSnapshot);
                return pe32.szExeFile;
            }
        } while (Process32Next(hSnapshot, &pe32));
    }
    CloseHandle(hSnapshot);
    return "";
}

void XDREngine_Thread() {
    std::set<unsigned long> knownPids;

    while(true) {
        if (!Server::isProtectionEnabled() || DBManager::getSetting("xdr_enabled", "true") != "true") {
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }

        auto processes = SysMonitor::getProcesses();
        for (const auto& p : processes) {
            if (knownPids.find(p.pid) == knownPids.end()) {
                knownPids.insert(p.pid);

                DBManager::insertLog("PROCESS_START", "Process started: " + p.name + " (PID: " + std::to_string(p.pid) + ")");

                std::string lowerPath = to_lowercase(p.path);
                std::string lowerName = to_lowercase(p.name);

                // XDR Rule 1: Suspicious execution paths (AppData, Temp, ProgramData)
                if (lowerPath.find("appdata") != std::string::npos || lowerPath.find("temp") != std::string::npos || lowerPath.find("programdata") != std::string::npos) {
                    if (lowerName != "explorer.exe" && lowerName.find("chrome") == std::string::npos && 
                        lowerName.find("code") == std::string::npos && lowerName.find("node") == std::string::npos &&
                        lowerName.find("update") == std::string::npos && lowerName.find("setup") == std::string::npos) { 
                        DBManager::insertIncident("HIGH", "XDR: Suspicious Process Execution: " + p.name + " running from unusual path: " + p.path);
                    }
                }

                // XDR Rule 2: Ransomware heuristics (name-based and typical behavior signatures)
                if (lowerName.find("crypt") != std::string::npos || lowerName.find("lock") != std::string::npos || lowerName.find("ransom") != std::string::npos || lowerName.find("wannacry") != std::string::npos) {
                     DBManager::insertIncident("CRITICAL", "XDR RANSOMWARE HEURISTIC: Detected suspicious process '" + p.name + "'");
                     if (DBManager::getSetting("xdr_auto_remediate", "true") == "true") {
                         HANDLE hProc = OpenProcess(PROCESS_TERMINATE, FALSE, p.pid);
                         if (hProc) { TerminateProcess(hProc, 1); CloseHandle(hProc); DBManager::insertLog("XDR_ACTION", "Auto-terminated suspicious process " + p.name); }
                     }
                }

                // XDR Rule 3: Parent-Child anomaly (Office spawning cmd/powershell, script engines spawning shells)
                DWORD parentPid = GetParentProcessId(p.pid);
                if (parentPid > 0) {
                    std::string parentName = to_lowercase(GetProcessName(parentPid));
                    if ((parentName == "winword.exe" || parentName == "excel.exe" || parentName == "powerpnt.exe" || parentName == "acrord32.exe" || parentName == "wscript.exe" || parentName == "cscript.exe") &&
                        (lowerName == "cmd.exe" || lowerName == "powershell.exe" || lowerName == "wmic.exe" || lowerName == "certutil.exe" || lowerName == "bitsadmin.exe")) {
                        DBManager::insertIncident("CRITICAL", "XDR BEHAVIORAL: Suspicious process tree detected! " + parentName + " spawned " + lowerName);
                        if (DBManager::getSetting("xdr_auto_remediate", "true") == "true") {
                            HANDLE hProc = OpenProcess(PROCESS_TERMINATE, FALSE, p.pid);
                            if (hProc) { TerminateProcess(hProc, 1); CloseHandle(hProc); DBManager::insertLog("XDR_ACTION", "Auto-terminated anomalous child process " + p.name); }
                        }
                    }
                }
            }
        }

        // XDR Rule 4: Malicious Network Connections
        auto sockets = SysMonitor::getActiveSockets();
        for (const auto& s : sockets) {
            // Common reverse shell / malware C2 ports
            if (s.localPort == 4444 || s.localPort == 1337 || s.localPort == 31337 || s.remotePort == 4444 || s.remotePort == 1337) {
                 DBManager::insertIncident("CRITICAL", "XDR NETWORK: Detected active reverse shell or C2 connection on port " + std::to_string(s.localPort ? s.localPort : s.remotePort) + " by PID " + std::to_string(s.pid));
                 if (DBManager::getSetting("xdr_auto_remediate", "true") == "true") {
                     HANDLE hProc = OpenProcess(PROCESS_TERMINATE, FALSE, s.pid);
                     if (hProc) {
                         TerminateProcess(hProc, 1);
                         CloseHandle(hProc);
                         DBManager::insertLog("XDR_ACTION", "Auto-terminated process with active C2 connection.");
                     }
                 }
            }
        }
        
        std::this_thread::sleep_for(std::chrono::seconds(3));
    }
}

void RegistryMonitor_Thread(HKEY rootKey, const char* subKey, const char* name) {
    HKEY hKey;
    if (RegOpenKeyExA(rootKey, subKey, 0, KEY_NOTIFY, &hKey) != ERROR_SUCCESS) return;

    HANDLE hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
    if (!hEvent) { RegCloseKey(hKey); return; }

    while (true) {
        if (!Server::isProtectionEnabled() || DBManager::getSetting("xdr_enabled", "true") != "true") {
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }

        if (RegNotifyChangeKeyValue(hKey, TRUE, REG_NOTIFY_CHANGE_NAME | REG_NOTIFY_CHANGE_LAST_SET, hEvent, TRUE) != ERROR_SUCCESS) break;
        if (WaitForSingleObject(hEvent, INFINITE) == WAIT_OBJECT_0) {
            DBManager::insertIncident("MEDIUM", std::string("XDR REGISTRY: Persistence modification detected in ") + name);
            DBManager::insertLog("XDR_ALERT", std::string("Registry key changed: ") + subKey);
            ResetEvent(hEvent);
        }
    }

    CloseHandle(hEvent);
    RegCloseKey(hKey);
}

void XDREngine::startMonitoring() {
    std::thread t1(XDREngine_Thread);
    t1.detach();
    
    // Monitor HKLM Run
    std::thread t2(RegistryMonitor_Thread, HKEY_LOCAL_MACHINE, "Software\\Microsoft\\Windows\\CurrentVersion\\Run", "HKLM Run");
    t2.detach();

    // Monitor HKCU Run
    std::thread t3(RegistryMonitor_Thread, HKEY_CURRENT_USER, "Software\\Microsoft\\Windows\\CurrentVersion\\Run", "HKCU Run");
    t3.detach();
    
    // Monitor Services
    std::thread t4(RegistryMonitor_Thread, HKEY_LOCAL_MACHINE, "System\\CurrentControlSet\\Services", "System Services");
    t4.detach();
}

bool XDREngine::initialize() {
    startMonitoring();
    return true;
}

#include "event_log_monitor.h"
#include <algorithm>
#include "db_manager.h"
#include <winsock2.h>
#include <windows.h>
#include <iostream>
#include <sstream>
#include <chrono>

std::atomic<bool> EventLogMonitor::m_running(false);
std::unique_ptr<std::thread> EventLogMonitor::m_thread;

void EventLogMonitor::start() {
    if (m_running) return;
    m_running = true;
    m_thread = std::make_unique<std::thread>(&EventLogMonitor::subscriptionThread);
}

void EventLogMonitor::stop() {
    m_running = false;
    if (m_thread && m_thread->joinable()) m_thread->join();
}

void EventLogMonitor::subscriptionThread() {
    EVT_HANDLE hSubscription = EvtSubscribe(NULL, NULL, L"Security", L"*", NULL, NULL, 
        (EVT_SUBSCRIBE_CALLBACK)EventLogMonitor::SubscriptionCallback, EvtSubscribeToFutureEvents);
    
    if (hSubscription == NULL) {
        DBManager::insertLog("SIEM", "Failed to subscribe to Security Event Log (Error: " + std::to_string(GetLastError()) + ")");
        return;
    }

    EVT_HANDLE hSystemSub = EvtSubscribe(NULL, NULL, L"System", L"*", NULL, NULL,
        (EVT_SUBSCRIBE_CALLBACK)EventLogMonitor::SubscriptionCallback, EvtSubscribeToFutureEvents);

    while (m_running) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    if (hSubscription) EvtClose(hSubscription);
    if (hSystemSub) EvtClose(hSystemSub);
}

DWORD WINAPI EventLogMonitor::SubscriptionCallback(EVT_SUBSCRIBE_NOTIFY_ACTION action, PVOID context, EVT_HANDLE hEvent) {
    if (action == EvtSubscribeActionDeliver) {
        DWORD dwBufferSize = 0;
        DWORD dwBufferUsed = 0;
        DWORD dwPropertyCount = 0;
        
        if (!EvtRender(NULL, hEvent, EvtRenderEventXml, 0, NULL, &dwBufferUsed, &dwPropertyCount)) {
            if (GetLastError() == ERROR_INSUFFICIENT_BUFFER) {
                dwBufferSize = dwBufferUsed;
                std::vector<wchar_t> buffer(dwBufferSize / sizeof(wchar_t) + 1);
                if (EvtRender(NULL, hEvent, EvtRenderEventXml, dwBufferSize, buffer.data(), &dwBufferUsed, &dwPropertyCount)) {
                    std::wstring xml(buffer.data());
                    
                    size_t idPos = xml.find(L"<EventID>");
                    if (idPos != std::wstring::npos) {
                        size_t idEnd = xml.find(L"</EventID>", idPos);
                        std::wstring idStr = xml.substr(idPos + 9, idEnd - (idPos + 9));
                        int eventId = _wtoi(idStr.c_str());
                        
                        std::string details = "Event ID: " + std::to_string(eventId);
                        std::string type = "SIEM";
                        bool interesting = false;
                        std::string severity = "LOW";

                        if (eventId == 4624) { details = "User logon successful"; type = "AUTH"; interesting = true; }
                        else if (eventId == 4625) { 
                            details = "User logon FAILED"; type = "AUTH_FAIL"; interesting = true; 
                            severity = "MEDIUM";
                            
                            // SIEM CORRELATION: Brute-Force Detection
                            static std::vector<std::chrono::steady_clock::time_point> failWindow;
                            auto now = std::chrono::steady_clock::now();
                            failWindow.push_back(now);
                            
                            failWindow.erase(std::remove_if(failWindow.begin(), failWindow.end(),
                                [&](const auto& t) { return std::chrono::duration_cast<std::chrono::seconds>(now - t).count() > 10; }),
                                failWindow.end());

                            if (failWindow.size() >= 5) {
                                DBManager::insertIncident("CRITICAL", "SIEM Alert: Brute Force detected! (>5 failed logins in 10s)");
                                DBManager::insertLog("SECURITY_ALERT", "Brute force attack threshold reached.");
                                failWindow.clear();
                            }
                        }
                        else if (eventId == 1102) { details = "Audit log was CLEARED"; type = "CRITICAL"; interesting = true; severity = "HIGH"; DBManager::insertIncident("HIGH", "SIEM Alert: Audit log cleared! Possible evasion."); }
                        else if (eventId == 4720) { details = "New user account created"; type = "USER_MGMT"; interesting = true; severity = "MEDIUM"; }
                        else if (eventId == 4688) { details = "New process has been created"; type = "PROCESS"; interesting = true; }
                        else if (eventId == 4697 || eventId == 7045) { details = "A service was installed in the system"; type = "SERVICE"; interesting = true; severity = "HIGH"; DBManager::insertIncident("HIGH", "SIEM Alert: New service installed."); }
                        else if (eventId == 4672) { details = "Special privileges assigned to new logon"; type = "PRIVILEGE"; interesting = true; severity = "MEDIUM"; }
                        else if (eventId == 1100 || eventId == 1101) { details = "Event logging service shut down/failed"; type = "CRITICAL"; interesting = true; severity = "HIGH"; DBManager::insertIncident("HIGH", "SIEM Alert: Event logging disabled/failed."); }
                        
                        if (interesting && DBManager::getSetting("siem_enabled", "true") == "true") {
                            DBManager::insertLog(type, details);
                        }
                    }
                }
            }
        }
    }
    return 0;
}

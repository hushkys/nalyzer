#include "event_logger.h"
#include "db_manager.h"
#include <winsock2.h>
#include <windows.h>
#include <winevt.h>
#include <thread>
#include <chrono>

void EventLogger_Thread() {
    while (true) {
        // Query the System event log for Errors/Warnings (Level 1,2,3)
        // Note: Real SIEM would subscribe to specific Event IDs (4624, 4688)
        EVT_HANDLE hResults = EvtQuery(NULL, L"System", L"*[System[(Level=1 or Level=2)]]", EvtQueryChannelPath | EvtQueryReverseDirection);
        if (hResults) {
            EVT_HANDLE hEvents[2];
            DWORD dwReturned = 0;
            if (EvtNext(hResults, 2, hEvents, 1000, 0, &dwReturned)) {
                for (DWORD i = 0; i < dwReturned; i++) {
                    DBManager::insertLog("SECURITY_EVENT", "System Warning/Error Occurred");
                    EvtClose(hEvents[i]);
                }
            }
            EvtClose(hResults);
        }
        
        std::this_thread::sleep_for(std::chrono::seconds(15));
    }
}

void EventLogger::startMonitoring() {
    std::thread t(EventLogger_Thread);
    t.detach();
}

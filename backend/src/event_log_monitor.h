#pragma once
#include <windows.h>
#include <winevt.h>
#include <string>
#include <vector>
#include <atomic>
#include <thread>
#include <memory>

class EventLogMonitor {
public:
    static void start();
    static void stop();

private:
    static void subscriptionThread();
    static DWORD WINAPI SubscriptionCallback(EVT_SUBSCRIBE_NOTIFY_ACTION action, PVOID context, EVT_HANDLE hEvent);
    
    static std::atomic<bool> m_running;
    static std::unique_ptr<std::thread> m_thread;
};

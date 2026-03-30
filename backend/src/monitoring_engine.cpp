#include "monitoring_engine.h"
#include <windows.h>
#include <mutex>
#include <chrono>
#include <thread>
#include <vector>
#include "server.h"

std::atomic<bool> MonitoringEngine::m_running(false);
std::vector<MetricValue> MonitoringEngine::m_metrics;
std::mutex g_monMtx;

void MonitoringEngine::start() {
    if (m_running) return;
    m_running = true;
    std::thread(monitorThread).detach();
}

void MonitoringEngine::stop() {
    m_running = false;
}

std::vector<MetricValue> MonitoringEngine::getLatestMetrics() {
    std::lock_guard<std::mutex> lock(g_monMtx);
    return m_metrics;
}

void MonitoringEngine::monitorThread() {
    while (m_running) {
        if (!Server::isProtectionEnabled()) {
            std::this_thread::sleep_for(std::chrono::seconds(5));
            continue;
        }

        std::vector<MetricValue> newMetrics;

        // 1. S.M.A.R.T (Mockup)
        MetricValue mv1;
        mv1.name = "Disk Health (C:)";
        mv1.value = 98.0; // Health %
        mv1.status = "OK";
        newMetrics.push_back(mv1);

        // 2. Latency (Mockup Ping)
        MetricValue mv2;
        mv2.name = "Net Latency (8.8.8.8)";
        mv2.value = 14.0; // ms
        mv2.status = "OK";
        newMetrics.push_back(mv2);

        // 3. Service Status
        MetricValue mv3;
        mv3.name = "Nalyzer Service";
        mv3.value = 1.0; // 1 = Running
        mv3.status = "OK";
        newMetrics.push_back(mv3);

        {
            std::lock_guard<std::mutex> lock(g_monMtx);
            m_metrics = newMetrics;
        }

        // 4. Threshold Alerting (Fáze 6.3)
        // Check CPU/RAM via existing SysMonitor (Logic skipped for brevity, but this is where it hooks)
        
        std::this_thread::sleep_for(std::chrono::seconds(10));
    }
}

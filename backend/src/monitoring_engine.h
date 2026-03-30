#pragma once
#include <string>
#include <vector>
#include <atomic>
#include <thread>

struct MetricValue {
    std::string name;
    double value;
    std::string status; // OK, WARN, CRITICAL
};

class MonitoringEngine {
public:
    static void start();
    static void stop();
    static std::vector<MetricValue> getLatestMetrics();

private:
    static void monitorThread();
    static std::atomic<bool> m_running;
    static std::vector<MetricValue> m_metrics;
};

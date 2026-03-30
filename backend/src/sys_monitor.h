#pragma once
#include <vector>
#include <string>

struct ProcessInfo {
    unsigned long pid;
    std::string name;
    std::string path;
    int threads;
    unsigned long long memoryUsage;
};

struct SocketInfo {
    std::string protocol;
    std::string localAddress;
    unsigned long localPort;
    std::string remoteAddress;
    unsigned long remotePort;
    std::string state;
    unsigned long pid;
};

struct SystemTelemetry {
    unsigned long long totalDiskSpace;
    unsigned long long freeDiskSpace;
    unsigned long long systemUptimeSeconds;
    unsigned long activeSocketsCount;
    unsigned long runningProcessesCount;
};

struct ServiceInfo {
    std::string name;
    std::string displayName;
    std::string status;
    std::string startType;
};

struct DetailedTelemetry {
    double cpuUsagePercent;
    double ramUsagePercent;
    double gpuUsagePercent; // New
    double cpuTemp;         // New (Celsius)
    double gpuTemp;         // New (Celsius)
    unsigned long long totalRam;
    unsigned long long availableRam;
    unsigned long long usedRam;
    unsigned long long totalDisk;
    unsigned long long freeDisk;
    unsigned long long systemUptimeSeconds;
    unsigned long activeSocketsCount;
    unsigned long runningProcessesCount;
    // Network I/O (bytes since last call)
    unsigned long long netBytesSent;
    unsigned long long netBytesRecv;
    // Disk I/O
    unsigned long long diskReadBytes;
    unsigned long long diskWriteBytes;
};

class SysMonitor {
public:
    static std::vector<ProcessInfo> getProcesses();
    static std::vector<SocketInfo> getActiveSockets();
    static std::vector<ServiceInfo> getServices(); // New
    static bool killProcess(unsigned long pid);
    static SystemTelemetry getTelemetry();
    static DetailedTelemetry getDetailedTelemetry();
    static double getCpuUsage();
    static double getRamUsage();
    static double getGpuUsage(); // New
    static double getCpuTemp();  // New
};

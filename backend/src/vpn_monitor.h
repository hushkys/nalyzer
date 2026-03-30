#ifndef VPN_MONITOR_H
#define VPN_MONITOR_H

#include <string>
#include <vector>

struct VpnStatus {
    bool isActive;
    std::string adapterName;
    std::string ipAddress;
};

class VpnMonitor {
public:
    static VpnStatus checkVpn();
};

#endif

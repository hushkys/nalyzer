#ifndef FIREWALL_MANAGER_H
#define FIREWALL_MANAGER_H

#include <string>
#include <vector>

struct FirewallRule {
    std::string name;
    std::string action;
    std::string appPath;
    std::string direction; // "IN", "OUT", or "BOTH"
};

class FirewallManager {
public:
    static bool init();
    static bool initialize() { return init(); }  // Instance method for compatibility
    static std::vector<FirewallRule> getRules();
    // direction: 0 = IN, 1 = OUT, 2 = BOTH
    static bool blockApplication(const std::string& appPath, int direction = 2);
    static bool unblockApplication(const std::string& appPath);
    static bool blockIP(const std::string& ip, const std::string& label);
    static bool unblockIP(const std::string& ip, const std::string& label);
    static void cleanup();
};

#endif

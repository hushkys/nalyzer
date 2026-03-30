#pragma once

#include <string>
#include <vector>

class DomainBlocker {
public:
    static bool init();
    static void syncFromDB();
    static bool blockDomain(const std::string& domain);
    static bool unblockDomain(const std::string& domain);
    static bool blockCategory(const std::string& category);
    static bool unblockCategory(const std::string& category);
    static void initScheduler();
    static bool isBlocked(const std::string& domain);
    static std::vector<std::string> getBlockedDomains();

private:
    static std::string getHostsFilePath();
    static void removeReadOnly(const std::string& path);
};

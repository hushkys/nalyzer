#ifndef SECURITY_SCANNER_H
#define SECURITY_SCANNER_H

#include <string>
#include <vector>

struct SecurityVulnerability {
    int id;
    std::string name;
    std::string description;
    std::string severity;
    bool isMitigated;
    std::string mitigateAction;
    std::string remediation; // Actionable fix advice
};

class SecurityScanner {
public:
    static std::vector<SecurityVulnerability> scanSystem();
    static bool mitigateVulnerability(const std::string& action);

private:
    static bool isUACEnabled();
    static bool isDefenderEnabled();
    static bool isFirewallEnabled();
    
    // Mitigation workers
    static bool enableUAC();
    static bool enableDefender();
    static bool enableFirewall();
};

#endif

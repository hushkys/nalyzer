#pragma once
#include <string>
#include <vector>

struct VulnerabilityResult {
    std::string softwareName;
    std::string currentVersion;
    std::string cveId;
    std::string severity;
    std::string description;
    std::string remediation; // Instructions on how to patch (e.g., Upgrade to 12.1)
};

class CveScanner {
public:
    static std::vector<VulnerabilityResult> scanVulnerabilities();
};

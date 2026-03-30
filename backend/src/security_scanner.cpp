#include "security_scanner.h"
#include "vpn_monitor.h"
#include "cve_scanner.h"
#include <windows.h>

bool SecurityScanner::isUACEnabled() {
    HKEY hKey;
    DWORD value = 0;
    DWORD dataSize = sizeof(value);
    
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\System", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        RegQueryValueExA(hKey, "EnableLUA", NULL, NULL, (LPBYTE)&value, &dataSize);
        RegCloseKey(hKey);
        return value == 1;
    }
    return true;
}

bool SecurityScanner::isDefenderEnabled() {
    HKEY hKey;
    DWORD value = 0;
    DWORD dataSize = sizeof(value);
    
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Policies\\Microsoft\\Windows Defender", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        if (RegQueryValueExA(hKey, "DisableAntiSpyware", NULL, NULL, (LPBYTE)&value, &dataSize) == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return value == 0;
        }
        RegCloseKey(hKey);
    }
    return true;
}

bool SecurityScanner::isFirewallEnabled() {
    HKEY hKey;
    DWORD value = 1;
    DWORD dataSize = sizeof(value);
    
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SYSTEM\\CurrentControlSet\\Services\\SharedAccess\\Parameters\\FirewallPolicy\\StandardProfile", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        if (RegQueryValueExA(hKey, "EnableFirewall", NULL, NULL, (LPBYTE)&value, &dataSize) == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return value == 1;
        }
        RegCloseKey(hKey);
    }
    return true;
}

bool SecurityScanner::enableUAC() {
    HKEY hKey;
    DWORD value = 1;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Policies\\System", 0, KEY_WRITE, &hKey) == ERROR_SUCCESS) {
        LSTATUS status = RegSetValueExA(hKey, "EnableLUA", 0, REG_DWORD, (const BYTE*)&value, sizeof(value));
        RegCloseKey(hKey);
        return status == ERROR_SUCCESS;
    }
    return false;
}

bool SecurityScanner::enableDefender() {
    HKEY hKey;
    DWORD value = 0;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Policies\\Microsoft\\Windows Defender", 0, KEY_WRITE, &hKey) == ERROR_SUCCESS) {
        LSTATUS status = RegSetValueExA(hKey, "DisableAntiSpyware", 0, REG_DWORD, (const BYTE*)&value, sizeof(value));
        RegCloseKey(hKey);
        return status == ERROR_SUCCESS;
    }
    return false;
}

bool SecurityScanner::enableFirewall() {
    HKEY hKey;
    DWORD value = 1;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SYSTEM\\CurrentControlSet\\Services\\SharedAccess\\Parameters\\FirewallPolicy\\StandardProfile", 0, KEY_WRITE, &hKey) == ERROR_SUCCESS) {
        LSTATUS status = RegSetValueExA(hKey, "EnableFirewall", 0, REG_DWORD, (const BYTE*)&value, sizeof(value));
        RegCloseKey(hKey);
        return status == ERROR_SUCCESS;
    }
    return false;
}

static bool isRDPEnabled() {
    HKEY hKey;
    DWORD value = 1; // 1 = deny = disabled
    DWORD dataSize = sizeof(value);
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SYSTEM\\CurrentControlSet\\Control\\Terminal Server", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        RegQueryValueExA(hKey, "fDenyTSConnections", NULL, NULL, (LPBYTE)&value, &dataSize);
        RegCloseKey(hKey);
        return value == 0; // 0 = RDP is ENABLED (security risk)
    }
    return false;
}

static bool disableRDP() {
    HKEY hKey;
    DWORD value = 1;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SYSTEM\\CurrentControlSet\\Control\\Terminal Server", 0, KEY_WRITE, &hKey) == ERROR_SUCCESS) {
        LSTATUS status = RegSetValueExA(hKey, "fDenyTSConnections", 0, REG_DWORD, (const BYTE*)&value, sizeof(value));
        RegCloseKey(hKey);
        return status == ERROR_SUCCESS;
    }
    return false;
}

static bool isAutoUpdatesEnabled() {
    HKEY hKey;
    DWORD value = 0;
    DWORD dataSize = sizeof(value);
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\Policies\\Microsoft\\Windows\\WindowsUpdate\\AU", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        if (RegQueryValueExA(hKey, "NoAutoUpdate", NULL, NULL, (LPBYTE)&value, &dataSize) == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return value == 0;
        }
        RegCloseKey(hKey);
    }
    return true; // Default: updates are on
}

static bool isGuestAccountEnabled() {
    HKEY hKey;
    // Check SAM for guest account - limited access, fall back to assumption
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SAM\\SAM\\Domains\\Account\\Users\\000001F5", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        RegCloseKey(hKey);
        return true; // If we can read this, guest may be active
    }
    return false;
}

std::vector<SecurityVulnerability> SecurityScanner::scanSystem() {
    std::vector<SecurityVulnerability> vulns;
    
    bool uac = isUACEnabled();
    vulns.push_back({
        1, 
        "UAC Status", 
        "User Account Control prevents unauthorized system changes.", 
        "Critical", 
        uac, 
        "ENABLE_UAC"
    });

    bool defender = isDefenderEnabled();
    vulns.push_back({
        2, 
        "Windows Defender", 
        "Real-time anti-malware scanning and threat protection.", 
        "Critical", 
        defender, 
        "ENABLE_DEFENDER"
    });

    bool firewall = isFirewallEnabled();
    vulns.push_back({
        3, 
        "Windows Firewall", 
        "Network packet filtering prevents unauthorized access.", 
        "Critical", 
        firewall, 
        "ENABLE_FIREWALL"
    });

    auto vpnInfo = VpnMonitor::checkVpn();
    vulns.push_back({
        4, 
        "VPN Tunnel", 
        "No active VPN detected. Your ISP can see all traffic. Connect a VPN to encrypt.", 
        "High", 
        vpnInfo.isActive, 
        "GUIDE_VPN"
    });

    bool rdpEnabled = isRDPEnabled();
    vulns.push_back({
        5,
        "Remote Desktop",
        "RDP allows remote access to your PC. Should be disabled unless needed.",
        "High",
        !rdpEnabled,  // Secure when RDP is NOT enabled
        "DISABLE_RDP"
    });

    bool autoUpdates = isAutoUpdatesEnabled();
    vulns.push_back({
        6,
        "Auto-Updates",
        "Windows Update delivers critical security patches automatically.",
        "Medium",
        autoUpdates,
        "N/A"
    });

    bool guestAccount = isGuestAccountEnabled();
    vulns.push_back({
        7,
        "Guest Account",
        "The built-in Windows Guest account should be disabled.",
        "Medium",
        !guestAccount,
        "N/A",
        "Open User Accounts in Control Panel and disable Guest."
    });

    // Merge LIVE CVE scan data
    auto cveResults = CveScanner::scanVulnerabilities();
    int startId = 100;
    for (const auto& cve : cveResults) {
        vulns.push_back({
            startId++,
            cve.softwareName + " (" + cve.cveId + ")",
            cve.description,
            cve.severity,
            false, // It's a vuln, so not mitigated
            "N/A",
            cve.remediation
        });
    }

    return vulns;
}

bool SecurityScanner::mitigateVulnerability(const std::string& action) {
    if (action == "ENABLE_UAC") {
        return enableUAC();
    } else if (action == "ENABLE_DEFENDER") {
        return enableDefender();
    } else if (action == "ENABLE_FIREWALL") {
        return enableFirewall();
    } else if (action == "DISABLE_RDP") {
        return disableRDP();
    }
    return false;
}

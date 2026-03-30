#include "mode_manager.h"
#include <mutex>
#include <windows.h>
#include <string>

static NalyzerMode g_currentMode = NalyzerMode::CLIENT;
static std::mutex g_modeMtx;

void ModeManager::setMode(NalyzerMode mode) {
    std::lock_guard<std::mutex> lock(g_modeMtx);
    g_currentMode = mode;

    HKEY hKey;
    if (RegCreateKeyExA(HKEY_LOCAL_MACHINE, "Software\\NalyzerPlus", 0, NULL, 0, KEY_WRITE, NULL, &hKey, NULL) == ERROR_SUCCESS) {
        DWORD val = (DWORD)mode;
        RegSetValueExA(hKey, "Mode", 0, REG_DWORD, (const BYTE*)&val, sizeof(val));
        RegCloseKey(hKey);
    }
}

NalyzerMode ModeManager::getMode() {
    std::lock_guard<std::mutex> lock(g_modeMtx);
    
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "Software\\NalyzerPlus", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        DWORD val = 0;
        DWORD size = sizeof(val);
        if (RegQueryValueExA(hKey, "Mode", NULL, NULL, (LPBYTE)&val, &size) == ERROR_SUCCESS) {
            g_currentMode = (NalyzerMode)val;
        }
        RegCloseKey(hKey);
    }
    return g_currentMode;
}

bool ModeManager::isServer() {
    auto m = getMode();
    return m == NalyzerMode::SERVER || m == NalyzerMode::HYBRID;
}

bool ModeManager::isClient() {
    auto m = getMode();
    return m == NalyzerMode::CLIENT || m == NalyzerMode::HYBRID;
}

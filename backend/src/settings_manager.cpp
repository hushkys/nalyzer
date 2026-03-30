#include "settings_manager.h"
#include <fstream>
#include "../third_party/json.hpp"
#include <windows.h>
#include <shlobj.h>

using json = nlohmann::json;

std::map<std::string, std::string> SettingsManager::m_settings;
std::mutex SettingsManager::m_mtx;

std::string SettingsManager::getSettingsPath() {
    char path[MAX_PATH];
    if (SHGetFolderPathA(NULL, CSIDL_COMMON_APPDATA, NULL, 0, path) == S_OK) {
        std::string s(path);
        s += "\\NalyzerPlus\\settings.json";
        
        // Ensure directory exists
        size_t lastBackslash = s.find_last_of("\\");
        if (lastBackslash != std::string::npos) {
            std::string dir = s.substr(0, lastBackslash);
            CreateDirectoryA(dir.c_str(), NULL);
        }
        return s;
    }
    return "settings.json";
}

bool SettingsManager::init() {
    load();
    return true;
}

std::string SettingsManager::get(const std::string& key, const std::string& defaultVal) {
    std::lock_guard<std::mutex> lock(m_mtx);
    auto it = m_settings.find(key);
    if (it != m_settings.end()) {
        return it->second;
    }
    return defaultVal;
}

void SettingsManager::set(const std::string& key, const std::string& val) {
    std::lock_guard<std::mutex> lock(m_mtx);
    m_settings[key] = val;
    save();
}

void SettingsManager::save() {
    json j;
    for (auto it = m_settings.begin(); it != m_settings.end(); ++it) {
        j[it->first] = it->second;
    }
    std::ofstream file(getSettingsPath());
    if (file.is_open()) {
        file << j.dump(4);
    }
}

void SettingsManager::load() {
    std::ifstream file(getSettingsPath());
    if (file.is_open()) {
        try {
            json j;
            file >> j;
            for (auto it = j.begin(); it != j.end(); ++it) {
                m_settings[it.key()] = it.value().get<std::string>();
            }
        } catch (...) {}
    }
}

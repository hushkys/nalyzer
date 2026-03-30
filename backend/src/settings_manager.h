#pragma once
#include <string>
#include <map>
#include <mutex>

class SettingsManager {
public:
    static bool init();
    static std::string get(const std::string& key, const std::string& defaultVal = "");
    static void set(const std::string& key, const std::string& val);
    static void save();
    static void load();

private:
    static std::string getSettingsPath();
    static std::map<std::string, std::string> m_settings;
    static std::mutex m_mtx;
};

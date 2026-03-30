#include "settingsmanager.h"
#include <QJsonObject>
#include <QJsonDocument>
#include <QFile>
#include <QStandardPaths>
#include <QDir>

SettingsManager::SettingsManager(QObject *parent)
    : QObject(parent)
    , m_settings(new QSettings("Nalyzer", "NalyzerPlus", this))
{
    setDefaults();
    loadSettings();
}

void SettingsManager::setDefaults()
{
    // Security defaults
    m_protectionEnabled = true;
    m_firewallEnabled = true;
    m_webfilterEnabled = true;
    m_antivirusEnabled = false;
    m_siemEnabled = true;
    m_xdrEnabled = true;
    m_monitoringEnabled = true;
    m_dynfwEnabled = true;
    m_autoBlockThreats = false;
    m_xdrAutoRemediate = true;
    
    // UI defaults
    m_theme = "dark";
    m_accentColor = "#0078D4";
    m_fontSize = "medium";
    m_animationSpeed = "normal";
    m_soundEnabled = true;
    
    // System defaults
    m_logRetentionDays = 7;
    m_logVerbosity = "normal";
    m_telemetryIntervalSec = 3;
    m_startMinimized = false;
    m_minimizeToTray = true;
    m_showNotifications = true;
}

// Properties setters
void SettingsManager::setProtectionEnabled(bool enabled)
{
    if (m_protectionEnabled != enabled) {
        m_protectionEnabled = enabled;
        m_settings->setValue("protection_enabled", enabled);
        emit protectionEnabledChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setFirewallEnabled(bool enabled)
{
    if (m_firewallEnabled != enabled) {
        m_firewallEnabled = enabled;
        m_settings->setValue("firewall_enabled", enabled);
        emit firewallEnabledChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setWebfilterEnabled(bool enabled)
{
    if (m_webfilterEnabled != enabled) {
        m_webfilterEnabled = enabled;
        m_settings->setValue("webfilter_enabled", enabled);
        emit webfilterEnabledChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setAntivirusEnabled(bool enabled)
{
    if (m_antivirusEnabled != enabled) {
        m_antivirusEnabled = enabled;
        m_settings->setValue("antivirus_enabled", enabled);
        emit antivirusEnabledChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setSiemEnabled(bool enabled)
{
    if (m_siemEnabled != enabled) {
        m_siemEnabled = enabled;
        m_settings->setValue("siem_enabled", enabled);
        emit siemEnabledChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setXdrEnabled(bool enabled)
{
    if (m_xdrEnabled != enabled) {
        m_xdrEnabled = enabled;
        m_settings->setValue("xdr_enabled", enabled);
        emit xdrEnabledChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setMonitoringEnabled(bool enabled)
{
    if (m_monitoringEnabled != enabled) {
        m_monitoringEnabled = enabled;
        m_settings->setValue("monitoring_enabled", enabled);
        emit monitoringEnabledChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setDynfwEnabled(bool enabled)
{
    if (m_dynfwEnabled != enabled) {
        m_dynfwEnabled = enabled;
        m_settings->setValue("dynfw_enabled", enabled);
        emit dynfwEnabledChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setAutoBlockThreats(bool enabled)
{
    if (m_autoBlockThreats != enabled) {
        m_autoBlockThreats = enabled;
        m_settings->setValue("auto_block_threats", enabled);
        emit autoBlockThreatsChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setXdrAutoRemediate(bool enabled)
{
    if (m_xdrAutoRemediate != enabled) {
        m_xdrAutoRemediate = enabled;
        m_settings->setValue("xdr_auto_remediate", enabled);
        emit xdrAutoRemediateChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setTheme(const QString &theme)
{
    if (m_theme != theme) {
        m_theme = theme;
        m_settings->setValue("theme", theme);
        emit themeChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setAccentColor(const QString &color)
{
    if (m_accentColor != color) {
        m_accentColor = color;
        m_settings->setValue("accent_color", color);
        emit accentColorChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setLogRetentionDays(int days)
{
    if (m_logRetentionDays != days) {
        m_logRetentionDays = days;
        m_settings->setValue("log_retention_days", days);
        emit logRetentionDaysChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setLogVerbosity(const QString &verbosity)
{
    if (m_logVerbosity != verbosity) {
        m_logVerbosity = verbosity;
        m_settings->setValue("log_verbosity", verbosity);
        emit logVerbosityChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setTelemetryIntervalSec(int seconds)
{
    if (m_telemetryIntervalSec != seconds) {
        m_telemetryIntervalSec = seconds;
        m_settings->setValue("telemetry_interval_sec", seconds);
        emit telemetryIntervalSecChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setFontSize(const QString &size)
{
    if (m_fontSize != size) {
        m_fontSize = size;
        m_settings->setValue("font_size", size);
        emit fontSizeChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setAnimationSpeed(const QString &speed)
{
    if (m_animationSpeed != speed) {
        m_animationSpeed = speed;
        m_settings->setValue("animation_speed", speed);
        emit animationSpeedChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setSoundEnabled(bool enabled)
{
    if (m_soundEnabled != enabled) {
        m_soundEnabled = enabled;
        m_settings->setValue("sound_enabled", enabled);
        emit soundEnabledChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setStartMinimized(bool enabled)
{
    if (m_startMinimized != enabled) {
        m_startMinimized = enabled;
        m_settings->setValue("start_minimized", enabled);
        emit startMinimizedChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setMinimizeToTray(bool enabled)
{
    if (m_minimizeToTray != enabled) {
        m_minimizeToTray = enabled;
        m_settings->setValue("minimize_to_tray", enabled);
        emit minimizeToTrayChanged();
        emit settingsUpdated();
    }
}

void SettingsManager::setShowNotifications(bool enabled)
{
    if (m_showNotifications != enabled) {
        m_showNotifications = enabled;
        m_settings->setValue("show_notifications", enabled);
        emit showNotificationsChanged();
        emit settingsUpdated();
    }
}

// Public slots
void SettingsManager::loadSettings()
{
    // Security settings
    m_protectionEnabled = m_settings->value("protection_enabled", true).toBool();
    m_firewallEnabled = m_settings->value("firewall_enabled", true).toBool();
    m_webfilterEnabled = m_settings->value("webfilter_enabled", true).toBool();
    m_antivirusEnabled = m_settings->value("antivirus_enabled", false).toBool();
    m_siemEnabled = m_settings->value("siem_enabled", true).toBool();
    m_xdrEnabled = m_settings->value("xdr_enabled", true).toBool();
    m_monitoringEnabled = m_settings->value("monitoring_enabled", true).toBool();
    m_dynfwEnabled = m_settings->value("dynfw_enabled", true).toBool();
    m_autoBlockThreats = m_settings->value("auto_block_threats", false).toBool();
    m_xdrAutoRemediate = m_settings->value("xdr_auto_remediate", true).toBool();
    
    // UI settings
    m_theme = m_settings->value("theme", "dark").toString();
    m_accentColor = m_settings->value("accent_color", "#0078D4").toString();
    m_fontSize = m_settings->value("font_size", "medium").toString();
    m_animationSpeed = m_settings->value("animation_speed", "normal").toString();
    m_soundEnabled = m_settings->value("sound_enabled", true).toBool();
    
    // System settings
    m_logRetentionDays = m_settings->value("log_retention_days", 7).toInt();
    m_logVerbosity = m_settings->value("log_verbosity", "normal").toString();
    m_telemetryIntervalSec = m_settings->value("telemetry_interval_sec", 3).toInt();
    m_startMinimized = m_settings->value("start_minimized", false).toBool();
    m_minimizeToTray = m_settings->value("minimize_to_tray", true).toBool();
    m_showNotifications = m_settings->value("show_notifications", true).toBool();
}

void SettingsManager::saveSettings()
{
    // All settings are automatically saved when setters are called
    emit settingsUpdated();
}

void SettingsManager::resetToDefaults()
{
    setDefaults();
    saveSettings();
}

void SettingsManager::exportSettings(const QString &filePath)
{
    QJsonObject json = settingsToJson();
    QJsonDocument doc(json);
    
    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
    }
}

void SettingsManager::importSettings(const QString &filePath)
{
    QFile file(filePath);
    if (file.open(QIODevice::ReadOnly)) {
        QByteArray data = file.readAll();
        file.close();
        
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isObject()) {
            applyJsonSettings(doc.object());
        }
    }
}

void SettingsManager::applySettingsFromJson(const QJsonObject &settings)
{
    applyJsonSettings(settings);
}

QJsonObject SettingsManager::settingsToJson() const
{
    QJsonObject json;
    
    // Security settings
    json["protection_enabled"] = m_protectionEnabled;
    json["firewall_enabled"] = m_firewallEnabled;
    json["webfilter_enabled"] = m_webfilterEnabled;
    json["antivirus_enabled"] = m_antivirusEnabled;
    json["siem_enabled"] = m_siemEnabled;
    json["xdr_enabled"] = m_xdrEnabled;
    json["monitoring_enabled"] = m_monitoringEnabled;
    json["dynfw_enabled"] = m_dynfwEnabled;
    json["auto_block_threats"] = m_autoBlockThreats;
    json["xdr_auto_remediate"] = m_xdrAutoRemediate;
    
    // UI settings
    json["theme"] = m_theme;
    json["accent_color"] = m_accentColor;
    json["font_size"] = m_fontSize;
    json["animation_speed"] = m_animationSpeed;
    json["sound_enabled"] = m_soundEnabled;
    
    // System settings
    json["log_retention_days"] = m_logRetentionDays;
    json["log_verbosity"] = m_logVerbosity;
    json["telemetry_interval_sec"] = m_telemetryIntervalSec;
    json["start_minimized"] = m_startMinimized;
    json["minimize_to_tray"] = m_minimizeToTray;
    json["show_notifications"] = m_showNotifications;
    
    return json;
}

void SettingsManager::applyJsonSettings(const QJsonObject &json)
{
    // Apply all settings from JSON
    if (json.contains("protection_enabled")) setProtectionEnabled(json["protection_enabled"].toBool());
    if (json.contains("firewall_enabled")) setFirewallEnabled(json["firewall_enabled"].toBool());
    if (json.contains("webfilter_enabled")) setWebfilterEnabled(json["webfilter_enabled"].toBool());
    if (json.contains("antivirus_enabled")) setAntivirusEnabled(json["antivirus_enabled"].toBool());
    if (json.contains("siem_enabled")) setSiemEnabled(json["siem_enabled"].toBool());
    if (json.contains("xdr_enabled")) setXdrEnabled(json["xdrEnabled"].toBool());
    if (json.contains("monitoring_enabled")) setMonitoringEnabled(json["monitoring_enabled"].toBool());
    if (json.contains("dynfw_enabled")) setDynfwEnabled(json["dynfw_enabled"].toBool());
    if (json.contains("auto_block_threats")) setAutoBlockThreats(json["auto_block_threats"].toBool());
    if (json.contains("xdr_auto_remediate")) setXdrAutoRemediate(json["xdr_auto_remediate"].toBool());
    
    if (json.contains("theme")) setTheme(json["theme"].toString());
    if (json.contains("accent_color")) setAccentColor(json["accent_color"].toString());
    if (json.contains("font_size")) setFontSize(json["font_size"].toString());
    if (json.contains("animation_speed")) setAnimationSpeed(json["animation_speed"].toString());
    if (json.contains("sound_enabled")) setSoundEnabled(json["sound_enabled"].toBool());
    
    if (json.contains("log_retention_days")) setLogRetentionDays(json["log_retention_days"].toInt());
    if (json.contains("log_verbosity")) setLogVerbosity(json["log_verbosity"].toString());
    if (json.contains("telemetry_interval_sec")) setTelemetryIntervalSec(json["telemetry_interval_sec"].toInt());
    if (json.contains("start_minimized")) setStartMinimized(json["start_minimized"].toBool());
    if (json.contains("minimize_to_tray")) setMinimizeToTray(json["minimize_to_tray"].toBool());
    if (json.contains("show_notifications")) setShowNotifications(json["show_notifications"].toBool());
}

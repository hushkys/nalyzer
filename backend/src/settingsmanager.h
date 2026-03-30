#ifndef SETTINGSMANAGER_H
#define SETTINGSMANAGER_H

#include <QObject>
#include <QSettings>
#include <QJsonObject>
#include <QTimer>

class SettingsManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool protectionEnabled READ protectionEnabled WRITE setProtectionEnabled NOTIFY protectionEnabledChanged)
    Q_PROPERTY(bool firewallEnabled READ firewallEnabled WRITE setFirewallEnabled NOTIFY firewallEnabledChanged)
    Q_PROPERTY(bool webfilterEnabled READ webfilterEnabled WRITE setWebfilterEnabled NOTIFY webfilterEnabledChanged)
    Q_PROPERTY(bool antivirusEnabled READ antivirusEnabled WRITE setAntivirusEnabled NOTIFY antivirusEnabledChanged)
    Q_PROPERTY(bool siemEnabled READ siemEnabled WRITE setSiemEnabled NOTIFY siemEnabledChanged)
    Q_PROPERTY(bool xdrEnabled READ xdrEnabled WRITE setXdrEnabled NOTIFY xdrEnabledChanged)
    Q_PROPERTY(bool monitoringEnabled READ monitoringEnabled WRITE setMonitoringEnabled NOTIFY monitoringEnabledChanged)
    Q_PROPERTY(bool dynfwEnabled READ dynfwEnabled WRITE setDynfwEnabled NOTIFY dynfwEnabledChanged)
    Q_PROPERTY(bool autoBlockThreats READ autoBlockThreats WRITE setAutoBlockThreats NOTIFY autoBlockThreatsChanged)
    Q_PROPERTY(bool xdrAutoRemediate READ xdrAutoRemediate WRITE setXdrAutoRemediate NOTIFY xdrAutoRemediateChanged)
    Q_PROPERTY(QString theme READ theme WRITE setTheme NOTIFY themeChanged)
    Q_PROPERTY(QString accentColor READ accentColor WRITE setAccentColor NOTIFY accentColorChanged)
    Q_PROPERTY(int logRetentionDays READ logRetentionDays WRITE setLogRetentionDays NOTIFY logRetentionDaysChanged)
    Q_PROPERTY(QString logVerbosity READ logVerbosity WRITE setLogVerbosity NOTIFY logVerbosityChanged)
    Q_PROPERTY(int telemetryIntervalSec READ telemetryIntervalSec WRITE setTelemetryIntervalSec NOTIFY telemetryIntervalSecChanged)
    Q_PROPERTY(QString fontSize READ fontSize WRITE setFontSize NOTIFY fontSizeChanged)
    Q_PROPERTY(QString animationSpeed READ animationSpeed WRITE setAnimationSpeed NOTIFY animationSpeedChanged)
    Q_PROPERTY(bool soundEnabled READ soundEnabled WRITE setSoundEnabled NOTIFY soundEnabledChanged)
    Q_PROPERTY(bool startMinimized READ startMinimized WRITE setStartMinimized NOTIFY startMinimizedChanged)
    Q_PROPERTY(bool minimizeToTray READ minimizeToTray WRITE setMinimizeToTray NOTIFY minimizeToTrayChanged)
    Q_PROPERTY(bool showNotifications READ showNotifications WRITE setShowNotifications NOTIFY showNotificationsChanged)

public:
    explicit SettingsManager(QObject *parent = nullptr);

    // Properties getters
    bool protectionEnabled() const { return m_protectionEnabled; }
    bool firewallEnabled() const { return m_firewallEnabled; }
    bool webfilterEnabled() const { return m_webfilterEnabled; }
    bool antivirusEnabled() const { return m_antivirusEnabled; }
    bool siemEnabled() const { return m_siemEnabled; }
    bool xdrEnabled() const { return m_xdrEnabled; }
    bool monitoringEnabled() const { return m_monitoringEnabled; }
    bool dynfwEnabled() const { return m_dynfwEnabled; }
    bool autoBlockThreats() const { return m_autoBlockThreats; }
    bool xdrAutoRemediate() const { return m_xdrAutoRemediate; }
    QString theme() const { return m_theme; }
    QString accentColor() const { return m_accentColor; }
    int logRetentionDays() const { return m_logRetentionDays; }
    QString logVerbosity() const { return m_logVerbosity; }
    int telemetryIntervalSec() const { return m_telemetryIntervalSec; }
    QString fontSize() const { return m_fontSize; }
    QString animationSpeed() const { return m_animationSpeed; }
    bool soundEnabled() const { return m_soundEnabled; }
    bool startMinimized() const { return m_startMinimized; }
    bool minimizeToTray() const { return m_minimizeToTray; }
    bool showNotifications() const { return m_showNotifications; }

    // Properties setters
    void setProtectionEnabled(bool enabled);
    void setFirewallEnabled(bool enabled);
    void setWebfilterEnabled(bool enabled);
    void setAntivirusEnabled(bool enabled);
    void setSiemEnabled(bool enabled);
    void setXdrEnabled(bool enabled);
    void setMonitoringEnabled(bool enabled);
    void setDynfwEnabled(bool enabled);
    void setAutoBlockThreats(bool enabled);
    void setXdrAutoRemediate(bool enabled);
    void setTheme(const QString &theme);
    void setAccentColor(const QString &color);
    void setLogRetentionDays(int days);
    void setLogVerbosity(const QString &verbosity);
    void setTelemetryIntervalSec(int seconds);
    void setFontSize(const QString &size);
    void setAnimationSpeed(const QString &speed);
    void setSoundEnabled(bool enabled);
    void setStartMinimized(bool enabled);
    void setMinimizeToTray(bool enabled);
    void setShowNotifications(bool enabled);

public slots:
    void loadSettings();
    void saveSettings();
    void resetToDefaults();
    void exportSettings(const QString &filePath);
    void importSettings(const QString &filePath);
    void applySettingsFromJson(const QJsonObject &settings);

signals:
    void protectionEnabledChanged();
    void firewallEnabledChanged();
    void webfilterEnabledChanged();
    void antivirusEnabledChanged();
    void siemEnabledChanged();
    void xdrEnabledChanged();
    void monitoringEnabledChanged();
    void dynfwEnabledChanged();
    void autoBlockThreatsChanged();
    void xdrAutoRemediateChanged();
    void themeChanged();
    void accentColorChanged();
    void logRetentionDaysChanged();
    void logVerbosityChanged();
    void telemetryIntervalSecChanged();
    void fontSizeChanged();
    void animationSpeedChanged();
    void soundEnabledChanged();
    void startMinimizedChanged();
    void minimizeToTrayChanged();
    void showNotificationsChanged();
    void settingsUpdated();

private:
    QSettings *m_settings;
    
    // Security settings
    bool m_protectionEnabled;
    bool m_firewallEnabled;
    bool m_webfilterEnabled;
    bool m_antivirusEnabled;
    bool m_siemEnabled;
    bool m_xdrEnabled;
    bool m_monitoringEnabled;
    bool m_dynfwEnabled;
    bool m_autoBlockThreats;
    bool m_xdrAutoRemediate;
    
    // UI settings
    QString m_theme;
    QString m_accentColor;
    QString m_fontSize;
    QString m_animationSpeed;
    bool m_soundEnabled;
    
    // System settings
    int m_logRetentionDays;
    QString m_logVerbosity;
    int m_telemetryIntervalSec;
    bool m_startMinimized;
    bool m_minimizeToTray;
    bool m_showNotifications;
    
    void setDefaults();
    QJsonObject settingsToJson() const;
    void applyJsonSettings(const QJsonObject &json);
};

#endif // SETTINGSMANAGER_H

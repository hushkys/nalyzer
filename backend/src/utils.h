#ifndef UTILS_H
#define UTILS_H

#include <QObject>
#include <QString>
#include <QDateTime>
#include <QJsonObject>
#include <QJsonArray>

class Utils : public QObject
{
    Q_OBJECT

public:
    explicit Utils(QObject *parent = nullptr);

    // String formatting utilities
    Q_INVOKABLE static QString formatBytes(qint64 bytes);
    Q_INVOKABLE static QString formatDuration(qint64 seconds);
    Q_INVOKABLE static QString formatPercentage(double value, int decimals = 1);
    Q_INVOKABLE static QString formatTimestamp(const QDateTime &timestamp, const QString &format = "hh:mm:ss");
    Q_INVOKABLE static QString formatFileSize(qint64 bytes);
    
    // Color utilities
    Q_INVOKABLE static QString getStatusColor(const QString &status);
    Q_INVOKABLE static QString getSeverityColor(const QString &severity);
    Q_INVOKABLE static QString getCpuColor(double cpuUsage);
    Q_INVOKABLE static QString getRamColor(double ramUsage);
    Q_INVOKABLE static QString getDiskColor(double diskUsage);
    
    // Validation utilities
    Q_INVOKABLE static bool isValidIpAddress(const QString &ip);
    Q_INVOKABLE static bool isValidDomain(const QString &domain);
    Q_INVOKABLE static bool isValidPort(int port);
    
    // System utilities
    Q_INVOKABLE static QString getOperatingSystem();
    Q_INVOKABLE static QString getSystemArchitecture();
    Q_INVOKABLE static bool isAdministrator();
    
    // JSON utilities
    Q_INVOKABLE static QJsonObject mergeJsonObjects(const QJsonObject &obj1, const QJsonObject &obj2);
    Q_INVOKABLE static QJsonArray filterJsonArray(const QJsonArray &array, const QString &key, const QVariant &value);
    Q_INVOKABLE static QVariant getJsonValue(const QJsonObject &obj, const QString &key, const QVariant &defaultValue = QVariant());
    
    // Animation utilities
    Q_INVOKABLE static int getAnimationDuration(const QString &speed);
    Q_INVOKABLE static qreal getEasingCurve(const QString &type);
    
    // Theme utilities
    Q_INVOKABLE static QString getCurrentTheme();
    Q_INVOKABLE static bool isDarkTheme();
    Q_INVOKABLE static QString getContrastColor(const QString &backgroundColor);
    
    // Security utilities
    Q_INVOKABLE static QString hashString(const QString &input);
    Q_INVOKABLE static bool isSecureConnection(const QString &url);
    Q_INVOKABLE static QString generateSecureToken();

signals:

public slots:

private:
    static QString formatBytesImpl(qint64 bytes, bool useBinary = true);
    static QString getColorForRange(double value, double yellowThreshold, double redThreshold);
};

#endif // UTILS_H

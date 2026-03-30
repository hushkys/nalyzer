#include "utils.h"
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QSysInfo>
#include <QCryptographicHash>
#include <QUuid>
#include <QUrl>
#include <QDebug>

Utils::Utils(QObject *parent)
    : QObject(parent)
{
}

QString Utils::formatBytes(qint64 bytes)
{
    return formatBytesImpl(bytes, true);
}

QString Utils::formatDuration(qint64 seconds)
{
    if (seconds < 60) {
        return QString("%1s").arg(seconds);
    } else if (seconds < 3600) {
        qint64 minutes = seconds / 60;
        qint64 secs = seconds % 60;
        return QString("%1m %2s").arg(minutes).arg(secs);
    } else if (seconds < 86400) {
        qint64 hours = seconds / 3600;
        qint64 minutes = (seconds % 3600) / 60;
        return QString("%1h %2m").arg(hours).arg(minutes);
    } else {
        qint64 days = seconds / 86400;
        qint64 hours = (seconds % 86400) / 3600;
        return QString("%1d %2h").arg(days).arg(hours);
    }
}

QString Utils::formatPercentage(double value, int decimals)
{
    return QString("%1%").arg(value, 0, 'f', decimals);
}

QString Utils::formatTimestamp(const QDateTime &timestamp, const QString &format)
{
    return timestamp.toString(format);
}

QString Utils::formatFileSize(qint64 bytes)
{
    return formatBytesImpl(bytes, false);
}

QString Utils::getStatusColor(const QString &status)
{
    QString lowerStatus = status.toLower();
    if (lowerStatus == "running" || lowerStatus == "active" || lowerStatus == "online") {
        return "#34D399"; // Green
    } else if (lowerStatus == "stopped" || lowerStatus == "inactive" || lowerStatus == "offline") {
        return "#6B7280"; // Gray
    } else if (lowerStatus == "error" || lowerStatus == "failed" || lowerStatus == "critical") {
        return "#EF4444"; // Red
    } else if (lowerStatus == "warning" || lowerStatus == "pending") {
        return "#F59E0B"; // Orange
    } else {
        return "#3B82F6"; // Blue (default)
    }
}

QString Utils::getSeverityColor(const QString &severity)
{
    QString lowerSeverity = severity.toLower();
    if (lowerSeverity == "critical" || lowerSeverity == "high") {
        return "#EF4444"; // Red
    } else if (lowerSeverity == "medium") {
        return "#F59E0B"; // Orange
    } else if (lowerSeverity == "low") {
        return "#3B82F6"; // Blue
    } else {
        return "#6B7280"; // Gray (info)
    }
}

QString Utils::getCpuColor(double cpuUsage)
{
    return getColorForRange(cpuUsage, 60.0, 85.0);
}

QString Utils::getRamColor(double ramUsage)
{
    return getColorForRange(ramUsage, 70.0, 90.0);
}

QString Utils::getDiskColor(double diskUsage)
{
    return getColorForRange(diskUsage, 75.0, 90.0);
}

bool Utils::isValidIpAddress(const QString &ip)
{
    QRegularExpression ipv4Regex(R"(^((25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.){3}(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$)");
    QRegularExpression ipv6Regex(R"(^(([0-9a-fA-F]{1,4}:){7}[0-9a-fA-F]{1,4}|(([0-9a-fA-F]{1,4}:){0,6}[0-9a-fA-F]{1,4})?::(([0-9a-fA-F]{1,4}:){0,6}[0-9a-fA-F]{1,4})?)$)");
    
    return ipv4Regex.match(ip).hasMatch() || ipv6Regex.match(ip).hasMatch();
}

bool Utils::isValidDomain(const QString &domain)
{
    QRegularExpression domainRegex(R"(^([a-zA-Z0-9]([a-zA-Z0-9\-]{0,61}[a-zA-Z0-9])?\.)+[a-zA-Z]{2,}$)");
    return domainRegex.match(domain).hasMatch();
}

bool Utils::isValidPort(int port)
{
    return port > 0 && port <= 65535;
}

QString Utils::getOperatingSystem()
{
    return QSysInfo::prettyProductName();
}

QString Utils::getSystemArchitecture()
{
    return QSysInfo::currentCpuArchitecture();
}

bool Utils::isAdministrator()
{
#ifdef Q_OS_WIN
    // Windows-specific check
    return false; // Placeholder - would need Windows API call
#else
    // Unix-like systems
    return getuid() == 0;
#endif
}

QJsonObject Utils::mergeJsonObjects(const QJsonObject &obj1, const QJsonObject &obj2)
{
    QJsonObject result = obj1;
    for (auto it = obj2.begin(); it != obj2.end(); ++it) {
        result[it.key()] = it.value();
    }
    return result;
}

QJsonArray Utils::filterJsonArray(const QJsonArray &array, const QString &key, const QVariant &value)
{
    QJsonArray result;
    for (const QJsonValue &item : array) {
        if (item.isObject()) {
            QJsonObject obj = item.toObject();
            if (obj.contains(key) && obj[key].toVariant() == value) {
                result.append(item);
            }
        }
    }
    return result;
}

QVariant Utils::getJsonValue(const QJsonObject &obj, const QString &key, const QVariant &defaultValue)
{
    if (obj.contains(key)) {
        return obj[key].toVariant();
    }
    return defaultValue;
}

int Utils::getAnimationDuration(const QString &speed)
{
    if (speed == "slow") {
        return 500;
    } else if (speed == "fast") {
        return 150;
    } else {
        return 300; // normal
    }
}

qreal Utils::getEasingCurve(const QString &type)
{
    if (type == "linear") {
        return 1.0;
    } else if (type == "ease-in") {
        return 0.42;
    } else if (type == "ease-out") {
        return 0.58;
    } else if (type == "ease-in-out") {
        return 0.42;
    } else {
        return 0.25; // ease-out-cubic
    }
}

QString Utils::getCurrentTheme()
{
    // This would typically come from settings
    return "dark"; // Placeholder
}

bool Utils::isDarkTheme()
{
    return getCurrentTheme() == "dark";
}

QString Utils::getContrastColor(const QString &backgroundColor)
{
    // Simple contrast calculation - would need proper implementation
    return "#FFFFFF"; // Placeholder
}

QString Utils::hashString(const QString &input)
{
    QByteArray hash = QCryptographicHash::hash(input.toUtf8(), QCryptographicHash::Sha256);
    return hash.toHex();
}

bool Utils::isSecureConnection(const QString &url)
{
    QUrl qurl(url);
    return qurl.scheme().toLower() == "https" || qurl.scheme().toLower() == "wss";
}

QString Utils::generateSecureToken()
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

QString Utils::formatBytesImpl(qint64 bytes, bool useBinary)
{
    const qint64 KB = useBinary ? 1024 : 1000;
    const qint64 MB = KB * (useBinary ? 1024 : 1000);
    const qint64 GB = MB * (useBinary ? 1024 : 1000);
    const qint64 TB = GB * (useBinary ? 1024 : 1000);

    if (bytes < KB) {
        return QString("%1 B").arg(bytes);
    } else if (bytes < MB) {
        return QString("%1 %2B").arg(bytes / static_cast<double>(KB), 0, 'f', 1).arg(useBinary ? "K" : "k");
    } else if (bytes < GB) {
        return QString("%1 %2B").arg(bytes / static_cast<double>(MB), 0, 'f', 1).arg(useBinary ? "M" : "M");
    } else if (bytes < TB) {
        return QString("%1 %2B").arg(bytes / static_cast<double>(GB), 0, 'f', 2).arg(useBinary ? "G" : "G");
    } else {
        return QString("%1 %2B").arg(bytes / static_cast<double>(TB), 0, 'f', 2).arg(useBinary ? "T" : "T");
    }
}

QString Utils::getColorForRange(double value, double yellowThreshold, double redThreshold)
{
    if (value >= redThreshold) {
        return "#EF4444"; // Red
    } else if (value >= yellowThreshold) {
        return "#F59E0B"; // Orange
    } else {
        return "#34D399"; // Green
    }
}

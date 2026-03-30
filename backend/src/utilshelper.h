#ifndef UTILSHELPER_H
#define UTILSHELPER_H

#include <QObject>
#include <QString>

class AppUtils : public QObject {
    Q_OBJECT
public:
    explicit AppUtils(QObject *parent = nullptr) : QObject(parent) {}
    Q_INVOKABLE QString getCpuColor(int val) const {
        if (val > 90) return "#EF4444";
        if (val > 70) return "#F59E0B";
        return "#34D399";
    }
    Q_INVOKABLE QString getRamColor(int val) const {
        if (val > 90) return "#EF4444";
        if (val > 80) return "#F59E0B";
        return "#34D399";
    }
    Q_INVOKABLE QString formatDuration(int seconds) const {
        int h = seconds / 3600;
        int m = (seconds % 3600) / 60;
        return QString("%1h %2m").arg(h).arg(m);
    }
    Q_INVOKABLE QString formatBytes(qint64 bytes) const {
        if (bytes > 1073741824) return QString::number(bytes / 1073741824.0, 'f', 1) + " GB";
        if (bytes > 1048576) return QString::number(bytes / 1048576.0, 'f', 1) + " MB";
        return QString::number(bytes / 1024.0, 'f', 1) + " KB";
    }
};

#endif

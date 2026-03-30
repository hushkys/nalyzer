#ifndef TELEMETRYMODEL_H
#define TELEMETRYMODEL_H

#include <QAbstractTableModel>
#include <QJsonObject>
#include <QTimer>
#include <QDateTime>

struct TelemetryData {
    QDateTime timestamp;
    double cpuUsage;
    double ramUsage;
    qint64 totalDiskSpace;
    qint64 freeDiskSpace;
    int processCount;
    int socketCount;
    double gpuUsage;
    double cpuTemp;
    double gpuTemp;
    qint64 netBytesSent;
    qint64 netBytesRecv;
    qint64 diskReadBytes;
    qint64 diskWriteBytes;
};

class TelemetryModel : public QAbstractTableModel
{
    Q_OBJECT
    Q_PROPERTY(int currentCpu READ currentCpu NOTIFY currentCpuChanged)
    Q_PROPERTY(int currentRam READ currentRam NOTIFY currentRamChanged)
    Q_PROPERTY(QString diskUsage READ diskUsage NOTIFY diskUsageChanged)
    Q_PROPERTY(int processCount READ processCount NOTIFY processCountChanged)
    Q_PROPERTY(int socketCount READ socketCount NOTIFY socketCountChanged)
    Q_PROPERTY(bool isSystemHealthy READ isSystemHealthy NOTIFY systemHealthChanged)
    Q_PROPERTY(qint64 systemUptime READ systemUptime NOTIFY systemUptimeChanged)

public:
    explicit TelemetryModel(QObject *parent = nullptr);

    // QAbstractTableModel interface
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    // Properties
    int currentCpu() const { return static_cast<int>(m_currentData.cpuUsage); }
    int currentRam() const { return static_cast<int>(m_currentData.ramUsage); }
    QString diskUsage() const;
    int processCount() const { return m_currentData.processCount; }
    int socketCount() const { return m_currentData.socketCount; }
    bool isSystemHealthy() const;
    qint64 systemUptime() const { return QDateTime::currentMSecsSinceEpoch() - m_startTime; }

public slots:
    void updateTelemetry(const QJsonObject &telemetry);
    void clearData();

signals:
    void currentCpuChanged();
    void currentRamChanged();
    void diskUsageChanged();
    void processCountChanged();
    void socketCountChanged();
    void systemHealthChanged();
    void systemUptimeChanged();
    void telemetryUpdated(const TelemetryData &data);

private:
    QList<TelemetryData> m_data;
    TelemetryData m_currentData;
    qint64 m_startTime;
    static const int MAX_HISTORY_SIZE = 100;
    
    enum Columns {
        ColumnTimestamp,
        ColumnCpuUsage,
        ColumnRamUsage,
        ColumnProcessCount,
        ColumnSocketCount,
        ColumnCount
    };
    
    enum Roles {
        TimestampRole = Qt::UserRole + 1,
        CpuUsageRole,
        RamUsageRole,
        ProcessCountRole,
        SocketCountRole,
        DiskUsageRole,
        GpuUsageRole,
        CpuTempRole,
        GpuTempRole,
        NetBytesSentRole,
        NetBytesRecvRole,
        DiskReadBytesRole,
        DiskWriteBytesRole
    };
};

#endif // TELEMETRYMODEL_H

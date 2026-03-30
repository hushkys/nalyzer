#include "telemetrymodel.h"
#include <QJsonArray>
#include <QDebug>

TelemetryModel::TelemetryModel(QObject *parent)
    : QAbstractTableModel(parent)
    , m_startTime(QDateTime::currentMSecsSinceEpoch())
{
    // Initialize with empty data
    m_currentData = {
        QDateTime::currentDateTime(),
        0.0, 0.0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0, 0, 0, 0
    };
}

int TelemetryModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_data.size();
}

int TelemetryModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return ColumnCount;
}

QVariant TelemetryModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_data.size() || index.column() >= ColumnCount) {
        return QVariant();
    }

    const TelemetryData &data = m_data.at(index.row());

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case ColumnTimestamp:
            return data.timestamp.toString("hh:mm:ss");
        case ColumnCpuUsage:
            return QString("%1%").arg(data.cpuUsage, 0, 'f', 1);
        case ColumnRamUsage:
            return QString("%1%").arg(data.ramUsage, 0, 'f', 1);
        case ColumnProcessCount:
            return data.processCount;
        case ColumnSocketCount:
            return data.socketCount;
        default:
            return QVariant();
        }
    }

    if (role >= TimestampRole) {
        switch (role) {
        case TimestampRole:
            return data.timestamp;
        case CpuUsageRole:
            return data.cpuUsage;
        case RamUsageRole:
            return data.ramUsage;
        case ProcessCountRole:
            return data.processCount;
        case SocketCountRole:
            return data.socketCount;
        case DiskUsageRole:
            return (data.totalDiskSpace > 0) ? 
                (1.0 - (double)data.freeDiskSpace / data.totalDiskSpace) * 100.0 : 0.0;
        case GpuUsageRole:
            return data.gpuUsage;
        case CpuTempRole:
            return data.cpuTemp;
        case GpuTempRole:
            return data.gpuTemp;
        case NetBytesSentRole:
            return data.netBytesSent;
        case NetBytesRecvRole:
            return data.netBytesRecv;
        case DiskReadBytesRole:
            return data.diskReadBytes;
        case DiskWriteBytesRole:
            return data.diskWriteBytes;
        default:
            return QVariant();
        }
    }

    return QVariant();
}

QVariant TelemetryModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QVariant();
    }

    switch (section) {
    case ColumnTimestamp:
        return "Time";
    case ColumnCpuUsage:
        return "CPU";
    case ColumnRamUsage:
        return "RAM";
    case ColumnProcessCount:
        return "Processes";
    case ColumnSocketCount:
        return "Sockets";
    default:
        return QVariant();
    }
}

QString TelemetryModel::diskUsage() const
{
    if (m_currentData.totalDiskSpace == 0) {
        return "N/A";
    }
    
    double usedPercent = (1.0 - (double)m_currentData.freeDiskSpace / m_currentData.totalDiskSpace) * 100.0;
    qint64 usedGB = (m_currentData.totalDiskSpace - m_currentData.freeDiskSpace) / (1024 * 1024 * 1024);
    qint64 totalGB = m_currentData.totalDiskSpace / (1024 * 1024 * 1024);
    
    return QString("%1% (%2/%3 GB)").arg(usedPercent, 0, 'f', 1).arg(usedGB).arg(totalGB);
}

bool TelemetryModel::isSystemHealthy() const
{
    // System is healthy if:
    // - CPU < 80%
    // - RAM < 90%
    // - Disk usage < 85%
    // - No critical temperatures
    
    double diskUsagePercent = (m_currentData.totalDiskSpace > 0) ? 
        (1.0 - (double)m_currentData.freeDiskSpace / m_currentData.totalDiskSpace) * 100.0 : 0.0;
    
    bool cpuHealthy = m_currentData.cpuUsage < 80.0;
    bool ramHealthy = m_currentData.ramUsage < 90.0;
    bool diskHealthy = diskUsagePercent < 85.0;
    bool tempHealthy = (m_currentData.cpuTemp < 85.0 || m_currentData.cpuTemp == 0.0) &&
                      (m_currentData.gpuTemp < 85.0 || m_currentData.gpuTemp == 0.0);
    
    return cpuHealthy && ramHealthy && diskHealthy && tempHealthy;
}

void TelemetryModel::updateTelemetry(const QJsonObject &telemetry)
{
    TelemetryData newData;
    newData.timestamp = QDateTime::currentDateTime();
    
    // Parse JSON data
    newData.cpuUsage = telemetry["cpuUsage"].toDouble();
    newData.ramUsage = telemetry["ramUsage"].toDouble();
    newData.totalDiskSpace = telemetry["totalDiskSpace"].toVariant().toLongLong();
    newData.freeDiskSpace = telemetry["freeDiskSpace"].toVariant().toLongLong();
    newData.processCount = telemetry["runningProcessesCount"].toInt();
    newData.socketCount = telemetry["activeSocketsCount"].toInt();
    
    // Optional advanced metrics
    newData.gpuUsage = telemetry["gpuUsage"].toDouble();
    newData.cpuTemp = telemetry["cpuTemp"].toDouble();
    newData.gpuTemp = telemetry["gpuTemp"].toDouble();
    newData.netBytesSent = telemetry["netBytesSent"].toVariant().toLongLong();
    newData.netBytesRecv = telemetry["netBytesRecv"].toVariant().toLongLong();
    newData.diskReadBytes = telemetry["diskReadBytes"].toVariant().toLongLong();
    newData.diskWriteBytes = telemetry["diskWriteBytes"].toVariant().toLongLong();

    // Check if data actually changed
    bool dataChanged = (m_currentData.cpuUsage != newData.cpuUsage ||
                       m_currentData.ramUsage != newData.ramUsage ||
                       m_currentData.processCount != newData.processCount ||
                       m_currentData.socketCount != newData.socketCount ||
                       m_currentData.freeDiskSpace != newData.freeDiskSpace);

    // Update current data
    m_currentData = newData;

    // Add to history
    beginInsertRows(QModelIndex(), 0, 0);
    m_data.prepend(newData);
    if (m_data.size() > MAX_HISTORY_SIZE) {
        m_data.removeLast();
    }
    endInsertRows();

    // Emit property change signals
    if (dataChanged) {
        emit currentCpuChanged();
        emit currentRamChanged();
        emit diskUsageChanged();
        emit processCountChanged();
        emit socketCountChanged();
        emit systemHealthChanged();
    }

    emit telemetryUpdated(newData);
}

void TelemetryModel::clearData()
{
    beginResetModel();
    m_data.clear();
    endResetModel();
    
    // Reset current data
    m_currentData = {
        QDateTime::currentDateTime(),
        0.0, 0.0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0, 0, 0, 0
    };
    
    emit currentCpuChanged();
    emit currentRamChanged();
    emit diskUsageChanged();
    emit processCountChanged();
    emit socketCountChanged();
    emit systemHealthChanged();
}

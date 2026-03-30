#include "processmodel.h"
#include <QJsonArray>
#include <QDebug>
#include <QCoreApplication>

ProcessModel::ProcessModel(QObject *parent)
    : QAbstractTableModel(parent)
    , m_totalMemoryUsage(0)
{
}

int ProcessModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_data.size();
}

int ProcessModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return ColumnCount;
}

QVariant ProcessModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_data.size() || index.column() >= ColumnCount) {
        return QVariant();
    }

    const ProcessData &process = m_data.at(index.row());

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case ColumnPid:
            return process.pid;
        case ColumnName:
            return process.name;
        case ColumnPath:
            return process.path.length() > 50 ? process.path.left(47) + "..." : process.path;
        case ColumnThreads:
            return process.threads;
        case ColumnMemory:
            return formatMemory(process.memoryUsage);
        case ColumnCpu:
            return QString("%1%").arg(process.cpuUsage, 0, 'f', 1);
        case ColumnStatus:
            return process.status;
        case ColumnStartTime:
            return process.startTime.toString("hh:mm:ss");
        case ColumnUsername:
            return process.username;
        default:
            return QVariant();
        }
    }

    if (role >= PidRole) {
        switch (role) {
        case PidRole:
            return process.pid;
        case NameRole:
            return process.name;
        case PathRole:
            return process.path;
        case ThreadsRole:
            return process.threads;
        case MemoryRole:
            return process.memoryUsage;
        case CpuRole:
            return process.cpuUsage;
        case StatusRole:
            return process.status;
        case StartTimeRole:
            return process.startTime;
        case UsernameRole:
            return process.username;
        case MemoryFormattedRole:
            return formatMemory(process.memoryUsage);
        case CpuFormattedRole:
            return QString("%1%").arg(process.cpuUsage, 0, 'f', 1);
        default:
            return QVariant();
        }
    }

    return QVariant();
}

QVariant ProcessModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QVariant();
    }

    switch (section) {
    case ColumnPid:
        return "PID";
    case ColumnName:
        return "Name";
    case ColumnPath:
        return "Path";
    case ColumnThreads:
        return "Threads";
    case ColumnMemory:
        return "Memory";
    case ColumnCpu:
        return "CPU";
    case ColumnStatus:
        return "Status";
    case ColumnStartTime:
        return "Start Time";
    case ColumnUsername:
        return "User";
    default:
        return QVariant();
    }
}

QString ProcessModel::formatMemory(qint64 bytes) const
{
    if (bytes < 1024) {
        return QString("%1 B").arg(bytes);
    } else if (bytes < 1024 * 1024) {
        return QString("%1 KB").arg(bytes / 1024.0, 0, 'f', 1);
    } else if (bytes < 1024 * 1024 * 1024) {
        return QString("%1 MB").arg(bytes / (1024.0 * 1024.0), 0, 'f', 1);
    } else {
        return QString("%1 GB").arg(bytes / (1024.0 * 1024.0 * 1024.0), 0, 'f', 2);
    }
}

qint64 ProcessModel::totalMemoryUsage() const
{
    return m_totalMemoryUsage;
}

QString ProcessModel::topProcess() const
{
    return m_topProcessName;
}

void ProcessModel::updateProcesses(const QJsonArray &processes)
{
    beginResetModel();
    
    m_data.clear();
    m_totalMemoryUsage = 0;
    qint64 maxMemory = 0;
    m_topProcessName = "";
    
    for (const QJsonValue &value : processes) {
        QJsonObject procObj = value.toObject();
        
        ProcessData process;
        process.pid = procObj["pid"].toVariant().toUInt();
        process.name = procObj["name"].toString();
        process.path = procObj["path"].toString();
        process.threads = procObj["threads"].toVariant().toUInt();
        process.memoryUsage = procObj["memoryUsage"].toVariant().toLongLong();
        process.cpuUsage = procObj["cpuUsage"].toDouble();
        process.status = procObj["status"].toString("Running");
        process.username = procObj["username"].toString();
        
        // Parse start time if available
        if (procObj.contains("startTime")) {
            process.startTime = QDateTime::fromString(procObj["startTime"].toString(), Qt::ISODate);
        } else {
            process.startTime = QDateTime::currentDateTime();
        }
        
        m_data.append(process);
        m_totalMemoryUsage += process.memoryUsage;
        
        if (process.memoryUsage > maxMemory) {
            maxMemory = process.memoryUsage;
            m_topProcessName = process.name;
        }
    }
    
    endResetModel();
    
    emit processCountChanged();
    emit totalMemoryUsageChanged();
    emit topProcessChanged();
}

QString ProcessModel::formatMemory(qint64 bytes) const
{
    if (bytes < 1024) {
        return QString("%1 B").arg(bytes);
    } else if (bytes < 1024 * 1024) {
        return QString("%1 KB").arg(bytes / 1024.0, 0, 'f', 1);
    } else if (bytes < 1024 * 1024 * 1024) {
        return QString("%1 MB").arg(bytes / (1024.0 * 1024.0), 0, 'f', 1);
    } else {
        return QString("%1 GB").arg(bytes / (1024.0 * 1024.0 * 1024.0), 0, 'f', 2);
    }
}

void ProcessModel::killProcess(quint32 pid)
{
    // This would be handled by the backend bridge
    // For now, just emit a signal
    emit processKilled(pid, true);
    
    // Remove from model
    for (int i = 0; i < m_data.size(); ++i) {
        if (m_data[i].pid == pid) {
            beginRemoveRows(QModelIndex(), i, i);
            m_data.removeAt(i);
            endRemoveRows();
            
            calculateTotals();
            break;
        }
    }
}

void ProcessModel::refreshProcesses()
{
    // This would trigger a refresh via the backend bridge
    // Implementation depends on how the backend bridge is connected
}

void ProcessModel::calculateTotals()
{
    m_totalMemoryUsage = 0;
    qint64 maxMemory = 0;
    m_topProcessName = "";
    
    for (const ProcessData &process : m_data) {
        m_totalMemoryUsage += process.memoryUsage;
        if (process.memoryUsage > maxMemory) {
            maxMemory = process.memoryUsage;
            m_topProcessName = process.name;
        }
    }
    
    emit totalMemoryUsageChanged();
    emit topProcessChanged();
}

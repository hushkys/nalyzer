#include "networkmodel.h"
#include <QJsonArray>
#include <QDebug>

NetworkModel::NetworkModel(QObject *parent)
    : QAbstractTableModel(parent)
    , m_totalBytesSent(0)
    , m_totalBytesReceived(0)
{
}

int NetworkModel::rowCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return m_data.size();
}

int NetworkModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return ColumnCount;
}

QVariant NetworkModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_data.size() || index.column() >= ColumnCount) {
        return QVariant();
    }

    const NetworkConnection &conn = m_data.at(index.row());

    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case ColumnProtocol:
            return conn.protocol;
        case ColumnLocalAddress:
            return conn.localAddress;
        case ColumnLocalPort:
            return conn.localPort;
        case ColumnRemoteAddress:
            return conn.remoteAddress.isEmpty() ? "-" : conn.remoteAddress;
        case ColumnRemotePort:
            return conn.remotePort > 0 ? QString::number(conn.remotePort) : QString("-");
        case ColumnState:
            return conn.state;
        case ColumnPid:
            return conn.pid > 0 ? QString::number(conn.pid) : QString("-");
        case ColumnProcessName:
            return conn.processName.isEmpty() ? "-" : conn.processName;
        case ColumnBytesSent:
            return formatBytes(conn.bytesSent);
        case ColumnBytesReceived:
            return formatBytes(conn.bytesReceived);
        case ColumnEstablishedTime:
            return conn.establishedTime.isValid() ? conn.establishedTime.toString("hh:mm:ss") : "-";
        default:
            return QVariant();
        }
    }

    if (role >= ProtocolRole) {
        switch (role) {
        case ProtocolRole:
            return conn.protocol;
        case LocalAddressRole:
            return conn.localAddress;
        case LocalPortRole:
            return conn.localPort;
        case RemoteAddressRole:
            return conn.remoteAddress;
        case RemotePortRole:
            return conn.remotePort;
        case StateRole:
            return conn.state;
        case PidRole:
            return conn.pid;
        case ProcessNameRole:
            return conn.processName;
        case BytesSentRole:
            return conn.bytesSent;
        case BytesReceivedRole:
            return conn.bytesReceived;
        case EstablishedTimeRole:
            return conn.establishedTime;
        case BytesSentFormattedRole:
            return formatBytes(conn.bytesSent);
        case BytesReceivedFormattedRole:
            return formatBytes(conn.bytesReceived);
        case IsEstablishedRole:
            return conn.state.toLower() == "established";
        case IsListeningRole:
            return conn.state.toLower() == "listening";
        case IsForeignRole:
            return conn.remoteAddress.isEmpty() || conn.remoteAddress.startsWith("0.0.0.0");
        default:
            return QVariant();
        }
    }

    return QVariant();
}

QVariant NetworkModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QVariant();
    }

    switch (section) {
    case ColumnProtocol:
        return "Protocol";
    case ColumnLocalAddress:
        return "Local Address";
    case ColumnLocalPort:
        return "LPort";
    case ColumnRemoteAddress:
        return "Remote Address";
    case ColumnRemotePort:
        return "RPort";
    case ColumnState:
        return "State";
    case ColumnPid:
        return "PID";
    case ColumnProcessName:
        return "Process";
    case ColumnBytesSent:
        return "Sent";
    case ColumnBytesReceived:
        return "Received";
    case ColumnEstablishedTime:
        return "Time";
    default:
        return QVariant();
    }
}

int NetworkModel::tcpConnections() const
{
    int count = 0;
    for (const NetworkConnection &conn : m_data) {
        if (conn.protocol.toUpper() == "TCP") {
            count++;
        }
    }
    return count;
}

int NetworkModel::udpConnections() const
{
    int count = 0;
    for (const NetworkConnection &conn : m_data) {
        if (conn.protocol.toUpper() == "UDP") {
            count++;
        }
    }
    return count;
}

qint64 NetworkModel::totalBytesSent() const
{
    return m_totalBytesSent;
}

qint64 NetworkModel::totalBytesReceived() const
{
    return m_totalBytesReceived;
}

QString NetworkModel::formatBytes(qint64 bytes) const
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

void NetworkModel::updateConnections(const QJsonArray &connections)
{
    beginResetModel();
    
    m_data.clear();
    m_totalBytesSent = 0;
    m_totalBytesReceived = 0;
    
    for (const QJsonValue &value : connections) {
        QJsonObject connObj = value.toObject();
        
        NetworkConnection conn;
        conn.protocol = connObj["protocol"].toString().toUpper();
        conn.localAddress = connObj["localAddress"].toString();
        conn.localPort = connObj["localPort"].toVariant().toUInt();
        conn.remoteAddress = connObj["remoteAddress"].toString();
        conn.remotePort = connObj["remotePort"].toVariant().toUInt();
        conn.state = connObj["state"].toString();
        conn.pid = connObj["pid"].toVariant().toUInt();
        conn.processName = connObj["processName"].toString();
        conn.bytesSent = connObj["bytesSent"].toVariant().toLongLong();
        conn.bytesReceived = connObj["bytesReceived"].toVariant().toLongLong();
        
        // Parse established time if available
        if (connObj.contains("establishedTime")) {
            conn.establishedTime = QDateTime::fromString(connObj["establishedTime"].toString(), Qt::ISODate);
        } else {
            conn.establishedTime = QDateTime::currentDateTime();
        }
        
        m_data.append(conn);
        m_totalBytesSent += conn.bytesSent;
        m_totalBytesReceived += conn.bytesReceived;
    }
    
    endResetModel();
    
    emit connectionCountChanged();
    emit tcpConnectionsChanged();
    emit udpConnectionsChanged();
    emit totalBytesSentChanged();
    emit totalBytesReceivedChanged();
}

void NetworkModel::clearConnections()
{
    beginResetModel();
    m_data.clear();
    m_totalBytesSent = 0;
    m_totalBytesReceived = 0;
    endResetModel();
    
    emit connectionCountChanged();
    emit tcpConnectionsChanged();
    emit udpConnectionsChanged();
    emit totalBytesSentChanged();
    emit totalBytesReceivedChanged();
}

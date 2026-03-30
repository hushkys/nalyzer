#ifndef NETWORKMODEL_H
#define NETWORKMODEL_H

#include <QAbstractTableModel>
#include <QJsonObject>
#include <QJsonArray>
#include <QTimer>
#include <QDateTime>

struct NetworkConnection {
    QString protocol;
    QString localAddress;
    quint16 localPort;
    QString remoteAddress;
    quint16 remotePort;
    QString state;
    quint32 pid;
    QString processName;
    qint64 bytesSent;
    qint64 bytesReceived;
    QDateTime establishedTime;
};

class NetworkModel : public QAbstractTableModel
{
    Q_OBJECT
    Q_PROPERTY(int connectionCount READ connectionCount NOTIFY connectionCountChanged)
    Q_PROPERTY(int tcpConnections READ tcpConnections NOTIFY tcpConnectionsChanged)
    Q_PROPERTY(int udpConnections READ udpConnections NOTIFY udpConnectionsChanged)
    Q_PROPERTY(qint64 totalBytesSent READ totalBytesSent NOTIFY totalBytesSentChanged)
    Q_PROPERTY(qint64 totalBytesReceived READ totalBytesReceived NOTIFY totalBytesReceivedChanged)

public:
    explicit NetworkModel(QObject *parent = nullptr);

    // QAbstractTableModel interface
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

    // Properties
    int connectionCount() const { return m_data.size(); }
    int tcpConnections() const;
    int udpConnections() const;
    qint64 totalBytesSent() const;
    qint64 totalBytesReceived() const;

public slots:
    void updateConnections(const QJsonArray &connections);
    void clearConnections();

signals:
    void connectionCountChanged();
    void tcpConnectionsChanged();
    void udpConnectionsChanged();
    void totalBytesSentChanged();
    void totalBytesReceivedChanged();

private:
    QList<NetworkConnection> m_data;
    qint64 m_totalBytesSent;
    qint64 m_totalBytesReceived;
    
    void calculateTotals();
    QString formatBytes(qint64 bytes) const;
    
    enum Columns {
        ColumnProtocol,
        ColumnLocalAddress,
        ColumnLocalPort,
        ColumnRemoteAddress,
        ColumnRemotePort,
        ColumnState,
        ColumnPid,
        ColumnProcessName,
        ColumnBytesSent,
        ColumnBytesReceived,
        ColumnEstablishedTime,
        ColumnCount
    };
    
    enum Roles {
        ProtocolRole = Qt::UserRole + 1,
        LocalAddressRole,
        LocalPortRole,
        RemoteAddressRole,
        RemotePortRole,
        StateRole,
        PidRole,
        ProcessNameRole,
        BytesSentRole,
        BytesReceivedRole,
        EstablishedTimeRole,
        BytesSentFormattedRole,
        BytesReceivedFormattedRole,
        IsEstablishedRole,
        IsListeningRole,
        IsForeignRole
    };
};

#endif // NETWORKMODEL_H

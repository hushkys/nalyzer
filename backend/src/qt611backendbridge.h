#ifndef QT611BACKENDBRIDGE_H
#define QT611BACKENDBRIDGE_H

#include <QObject>
#include <QTcpSocket>
#include <QNetworkAccessManager>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTimer>
#include <QNetworkReply>
#include <QThread>
#include <QMutex>
#include <QQueue>

// Simplified for Qt 6.11 without WebSockets

class Qt611BackendBridge : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool connected READ connected NOTIFY connectedChanged)
    Q_PROPERTY(QString backendUrl READ backendUrl WRITE setBackendUrl NOTIFY backendUrlChanged)
    Q_PROPERTY(bool realTimeUpdates READ realTimeUpdates WRITE setRealTimeUpdates NOTIFY realTimeUpdatesChanged)

public:
    explicit Qt611BackendBridge(QObject *parent = nullptr);
    ~Qt611BackendBridge();

    bool connected() const { return m_connected; }
    QString backendUrl() const { return m_backendUrl; }
    bool realTimeUpdates() const { return m_realTimeUpdates; }

    void setBackendUrl(const QString &url);
    Q_INVOKABLE void setRealTimeUpdates(bool enabled);

    Q_INVOKABLE void connectToBackend();
    Q_INVOKABLE void disconnectFromBackend();
    Q_INVOKABLE void getSystemStatus();
    Q_INVOKABLE void getTelemetry();
    Q_INVOKABLE void getProcesses();
    Q_INVOKABLE void getNetworkConnections();
    Q_INVOKABLE void getIncidents();
    Q_INVOKABLE void getLogs();
    Q_INVOKABLE void getFirewallRules();
    Q_INVOKABLE void killProcess(quint32 pid);
    Q_INVOKABLE void blockIp(const QString &ip, const QString &label = "");
    Q_INVOKABLE void blockApplication(const QString &appPath);
    Q_INVOKABLE void unblockApplication(const QString &appPath);
    Q_INVOKABLE void startAntivirusScan(const QString &mode);

    Q_INVOKABLE void sendCommand(const QString &command, const QJsonObject &params = QJsonObject());
    Q_INVOKABLE void requestData(const QString &endpoint);

signals:
    void connectedChanged();
    void backendUrlChanged();
    void realTimeUpdatesChanged();
    void systemStatusReceived(const QJsonObject &status);
    void telemetryReceived(const QJsonObject &telemetry);
    void processesReceived(const QJsonArray &processes);
    void networkConnectionsReceived(const QJsonArray &connections);
    void incidentsReceived(const QJsonArray &incidents);
    void logsReceived(const QJsonArray &logs);
    void firewallRulesReceived(const QJsonArray &rules);
    void operationCompleted(const QString &operationId, const QJsonObject &result);
    void operationFailed(const QString &operationId, const QString &error);

private slots:
    void onPingTimer();
    void onReconnectTimer();
    void onNetworkReplyFinished(QNetworkReply *reply);

private:
    bool m_connected;
    QString m_backendUrl;
    bool m_realTimeUpdates;
    QNetworkAccessManager *m_networkManager;
    QTimer *m_pingTimer;
    QTimer *m_reconnectTimer;
    void logMessage(const QString &level, const QString &message);
};

#endif

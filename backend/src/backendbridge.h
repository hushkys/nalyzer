#ifndef BACKENDBRIDGE_H
#define BACKENDBRIDGE_H

#include <QObject>
#include <QWebSocket>
#include <QJsonObject>
#include <QJsonArray>
#include <QTimer>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>

class BackendBridge : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool connected READ connected NOTIFY connectedChanged)
    Q_PROPERTY(QString backendUrl READ backendUrl WRITE setBackendUrl NOTIFY backendUrlChanged)

public:
    explicit BackendBridge(QObject *parent = nullptr);
    ~BackendBridge();

    // Properties
    bool connected() const { return m_connected; }
    QString backendUrl() const { return m_backendUrl; }
    void setBackendUrl(const QString &url);

    // Public methods
    Q_INVOKABLE void connectToBackend();
    Q_INVOKABLE void disconnectFromBackend();
    Q_INVOKABLE void sendCommand(const QString &command, const QJsonObject &params = QJsonObject());
    Q_INVOKABLE void startRealTimeUpdates();
    Q_INVOKABLE void stopRealTimeUpdates();
    
    // API methods
    Q_INVOKABLE void getSystemStatus();
    Q_INVOKABLE void getTelemetry();
    Q_INVOKABLE void getProcesses();
    Q_INVOKABLE void getNetworkConnections();
    Q_INVOKABLE void getIncidents();
    Q_INVOKABLE void getLogs();
    Q_INVOKABLE void getFirewallRules();
    Q_INVOKABLE void blockIp(const QString &ip, const QString &label = "");
    Q_INVOKABLE void blockApplication(const QString &appPath);
    Q_INVOKABLE void unblockApplication(const QString &appPath);
    Q_INVOKABLE void killProcess(quint32 pid);
    Q_INVOKABLE void startAntivirusScan(const QString &mode);
    Q_INVOKABLE void getSecurityPosture();
    Q_INVOKABLE void mitigateVulnerability(const QString &action);

signals:
    void connectedChanged();
    void backendUrlChanged();
    void dataReceived(const QJsonObject &data);
    void commandResult(const QString &command, const QJsonObject &result);
    void errorOccurred(const QString &error);
    void systemStatusReceived(const QJsonObject &status);
    void telemetryReceived(const QJsonObject &telemetry);
    void processesReceived(const QJsonArray &processes);
    void networkReceived(const QJsonArray &connections);
    void incidentsReceived(const QJsonArray &incidents);
    void logsReceived(const QJsonArray &logs);
    void firewallRulesReceived(const QJsonArray &rules);
    void securityPostureReceived(const QJsonArray &posture);

private slots:
    void onConnected();
    void onDisconnected();
    void onTextMessageReceived(const QString &message);
    void onBinaryMessageReceived(const QByteArray &message);
    void onError();
    void onRealTimeUpdate();
    void onNetworkReplyFinished(QNetworkReply *reply);

private:
    void sendHttpRequest(const QString &endpoint, const QJsonObject &data = QJsonObject());
    void processWebSocketMessage(const QJsonObject &message);
    void processApiResponse(const QString &command, const QJsonObject &response);
    
    QWebSocket *m_webSocket;
    QNetworkAccessManager *m_networkManager;
    QTimer *m_realTimeTimer;
    QString m_backendUrl;
    bool m_connected;
    bool m_realTimeUpdatesEnabled;
};

#endif // BACKENDBRIDGE_H

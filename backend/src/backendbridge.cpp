#include "backendbridge.h"
#include <QJsonDocument>
#include <QDebug>
#include <QUrl>
#include <QNetworkRequest>

BackendBridge::BackendBridge(QObject *parent)
    : QObject(parent)
    , m_webSocket(new QWebSocket())
    , m_networkManager(new QNetworkAccessManager(this))
    , m_realTimeTimer(new QTimer(this))
    , m_backendUrl("ws://localhost:8080")
    , m_connected(false)
    , m_realTimeUpdatesEnabled(false)
{
    // Connect WebSocket signals
    connect(m_webSocket, &QWebSocket::connected, this, &BackendBridge::onConnected);
    connect(m_webSocket, &QWebSocket::disconnected, this, &BackendBridge::onDisconnected);
    connect(m_webSocket, &QWebSocket::textMessageReceived, this, &BackendBridge::onTextMessageReceived);
    connect(m_webSocket, &QWebSocket::binaryMessageReceived, this, &BackendBridge::onBinaryMessageReceived);
    connect(m_webSocket, QOverload<QAbstractSocket::SocketError>::of(&QWebSocket::errorOccurred), 
            this, &BackendBridge::onError);
    
    // Connect real-time timer
    connect(m_realTimeTimer, &QTimer::timeout, this, &BackendBridge::onRealTimeUpdate);
    
    // Set real-time timer interval (3 seconds)
    m_realTimeTimer->setInterval(3000);
}

BackendBridge::~BackendBridge()
{
    disconnectFromBackend();
    delete m_webSocket;
}

void BackendBridge::setBackendUrl(const QString &url)
{
    if (m_backendUrl != url) {
        m_backendUrl = url;
        emit backendUrlChanged();
    }
}

void BackendBridge::connectToBackend()
{
    if (m_connected) {
        return;
    }
    
    qDebug() << "Connecting to backend at:" << m_backendUrl;
    m_webSocket->open(QUrl(m_backendUrl));
}

void BackendBridge::disconnectFromBackend()
{
    if (m_connected) {
        m_webSocket->close();
        stopRealTimeUpdates();
    }
}

void BackendBridge::sendCommand(const QString &command, const QJsonObject &params)
{
    QJsonObject message;
    message["command"] = command;
    message["params"] = params;
    message["timestamp"] = QDateTime::currentMSecsSinceEpoch();
    
    if (m_connected) {
        QJsonDocument doc(message);
        m_webSocket->sendTextMessage(doc.toJson(QJsonDocument::Compact));
        qDebug() << "Sent command:" << command;
    } else {
        // Fallback to HTTP if WebSocket is not connected
        QString endpoint = "/api/" + command.toLower().replace('_', '/');
        sendHttpRequest(endpoint, params);
    }
}

void BackendBridge::startRealTimeUpdates()
{
    if (!m_realTimeUpdatesEnabled) {
        m_realTimeUpdatesEnabled = true;
        m_realTimeTimer->start();
        qDebug() << "Real-time updates started";
    }
}

void BackendBridge::stopRealTimeUpdates()
{
    if (m_realTimeUpdatesEnabled) {
        m_realTimeUpdatesEnabled = false;
        m_realTimeTimer->stop();
        qDebug() << "Real-time updates stopped";
    }
}

// API methods implementation
void BackendBridge::getSystemStatus()
{
    sendHttpRequest("/api/system/status");
}

void BackendBridge::getTelemetry()
{
    sendHttpRequest("/api/telemetry");
}

void BackendBridge::getProcesses()
{
    sendHttpRequest("/api/processes");
}

void BackendBridge::getNetworkConnections()
{
    sendHttpRequest("/api/network");
}

void BackendBridge::getIncidents()
{
    sendHttpRequest("/api/incidents");
}

void BackendBridge::getLogs()
{
    sendHttpRequest("/api/logs");
}

void BackendBridge::getFirewallRules()
{
    sendHttpRequest("/api/firewall/rules");
}

void BackendBridge::blockIp(const QString &ip, const QString &label)
{
    QJsonObject params;
    params["ip"] = ip;
    params["label"] = label;
    sendHttpRequest("/api/firewall/block_ip", params);
}

void BackendBridge::blockApplication(const QString &appPath)
{
    QJsonObject params;
    params["appPath"] = appPath;
    sendHttpRequest("/api/firewall/block", params);
}

void BackendBridge::unblockApplication(const QString &appPath)
{
    QJsonObject params;
    params["appPath"] = appPath;
    sendHttpRequest("/api/firewall/unblock", params);
}

void BackendBridge::killProcess(quint32 pid)
{
    QJsonObject params;
    params["pid"] = pid;
    sendHttpRequest("/api/kill", params);
}

void BackendBridge::startAntivirusScan(const QString &mode)
{
    QJsonObject params;
    params["mode"] = mode;
    sendHttpRequest("/api/av/scan", params);
}

void BackendBridge::getSecurityPosture()
{
    sendHttpRequest("/api/security_posture");
}

void BackendBridge::mitigateVulnerability(const QString &action)
{
    QJsonObject params;
    params["action"] = action;
    sendHttpRequest("/api/mitigate", params);
}

// Private slots
void BackendBridge::onConnected()
{
    m_connected = true;
    emit connectedChanged();
    qDebug() << "Connected to backend";
    emit dataReceived(QJsonObject{{"type", "connection"}, {"status", "connected"}});
}

void BackendBridge::onDisconnected()
{
    m_connected = false;
    emit connectedChanged();
    qDebug() << "Disconnected from backend";
    emit dataReceived(QJsonObject{{"type", "connection"}, {"status", "disconnected"}});
}

void BackendBridge::onTextMessageReceived(const QString &message)
{
    QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8());
    if (doc.isObject()) {
        processWebSocketMessage(doc.object());
    }
}

void BackendBridge::onBinaryMessageReceived(const QByteArray &message)
{
    // Handle binary messages (e.g., screenshots)
    qDebug() << "Received binary message of size:" << message.size();
    emit dataReceived(QJsonObject{{"type", "binary"}, {"size", message.size()}});
}

void BackendBridge::onError()
{
    QString errorString = m_webSocket->errorString();
    qDebug() << "WebSocket error:" << errorString;
    emit errorOccurred(errorString);
}

void BackendBridge::onRealTimeUpdate()
{
    if (m_connected && m_realTimeUpdatesEnabled) {
        // Request real-time data
        getTelemetry();
        getProcesses();
        getNetworkConnections();
        getIncidents();
    }
}

void BackendBridge::onNetworkReplyFinished(QNetworkReply *reply)
{
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        
        if (doc.isObject() || doc.isArray()) {
            QString endpoint = reply->url().path();
            QString command = endpoint.section('/', -1, -1);
            
            if (doc.isObject()) {
                processApiResponse(command, doc.object());
            } else {
                processApiResponse(command, QJsonObject{{"data", doc.array()}});
            }
        }
    } else {
        QString error = reply->errorString();
        qDebug() << "HTTP error:" << error;
        emit errorOccurred(error);
    }
    
    reply->deleteLater();
}

// Private methods
void BackendBridge::sendHttpRequest(const QString &endpoint, const QJsonObject &data)
{
    QUrl url(QString("http://localhost:8080") + endpoint);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    QJsonDocument doc(data);
    QByteArray postData = doc.toJson(QJsonDocument::Compact);
    
    QNetworkReply *reply;
    if (data.isEmpty()) {
        reply = m_networkManager->get(request);
    } else {
        reply = m_networkManager->post(request, postData);
    }
    
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        onNetworkReplyFinished(reply);
    });
}

void BackendBridge::processWebSocketMessage(const QJsonObject &message)
{
    QString type = message["type"].toString();
    
    if (type == "telemetry") {
        emit telemetryReceived(message);
    } else if (type == "processes") {
        emit processesReceived(message["processes"].toArray());
    } else if (type == "network") {
        emit networkReceived(message["connections"].toArray());
    } else if (type == "incidents") {
        emit incidentsReceived(message["incidents"].toArray());
    } else if (type == "logs") {
        emit logsReceived(message["logs"].toArray());
    } else if (type == "command_result") {
        emit commandResult(message["command"].toString(), message["result"].toObject());
    } else {
        emit dataReceived(message);
    }
}

void BackendBridge::processApiResponse(const QString &command, const QJsonObject &response)
{
    if (command == "status") {
        emit systemStatusReceived(response);
    } else if (command == "telemetry") {
        emit telemetryReceived(response);
    } else if (command == "processes") {
        emit processesReceived(response["processes"].toArray());
    } else if (command == "network") {
        emit networkReceived(response["connections"].toArray());
    } else if (command == "incidents") {
        emit incidentsReceived(response["incidents"].toArray());
    } else if (command == "logs") {
        emit logsReceived(response["logs"].toArray());
    } else if (command == "rules") {
        emit firewallRulesReceived(response["rules"].toArray());
    } else if (command == "security_posture") {
        emit securityPostureReceived(response["posture"].toArray());
    } else {
        emit commandResult(command, response);
    }
}

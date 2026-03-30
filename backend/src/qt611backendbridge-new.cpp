#include "qt611backendbridge.h"
#include <QJsonArray>
#include <QDebug>
#include <QDateTime>
#include <QNetworkRequest>
#include <QUrl>

Qt611BackendBridge::Qt611BackendBridge(QObject *parent)
    : QObject(parent)
    , m_connected(false)
    , m_backendUrl("http://localhost:8080")
    , m_realTimeUpdates(true)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_pingTimer(new QTimer(this))
    , m_reconnectTimer(new QTimer(this))
{
    connect(m_pingTimer, &QTimer::timeout, this, &Qt611BackendBridge::onPingTimer);
    connect(m_reconnectTimer, &QTimer::timeout, this, &Qt611BackendBridge::onReconnectTimer);
    connect(m_networkManager, &QNetworkAccessManager::finished, this, &Qt611BackendBridge::onNetworkReplyFinished);
}

Qt611BackendBridge::~Qt611BackendBridge()
{
    disconnectFromBackend();
}

void Qt611BackendBridge::setBackendUrl(const QString &url)
{
    if (m_backendUrl != url) {
        m_backendUrl = url;
        emit backendUrlChanged();
        if (m_connected) {
            disconnectFromBackend();
            connectToBackend();
        }
    }
}

void Qt611BackendBridge::setRealTimeUpdates(bool enabled)
{
    if (m_realTimeUpdates != enabled) {
        m_realTimeUpdates = enabled;
        emit realTimeUpdatesChanged();
        if (m_connected) {
            if (enabled) m_pingTimer->start(30000);
            else m_pingTimer->stop();
        }
    }
}

void Qt611BackendBridge::connectToBackend()
{
    if (m_connected) return;
    QUrl url(m_backendUrl + "/api/status");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    QNetworkReply *reply = m_networkManager->get(request);
    connect(reply, &QNetworkReply::finished, [this, reply]() {
        if (reply->error() == QNetworkReply::NoError) {
            m_connected = true;
            emit connectedChanged();
            if (m_realTimeUpdates) m_pingTimer->start(30000);
            logMessage("INFO", "Connected to backend");
        } else {
            m_lastError = reply->errorString();
            emit lastErrorChanged();
            m_reconnectTimer->start(5000);
        }
        reply->deleteLater();
    });
}

void Qt611BackendBridge::disconnectFromBackend()
{
    m_pingTimer->stop();
    m_reconnectTimer->stop();
    m_connected = false;
    emit connectedChanged();
}

void Qt611BackendBridge::sendCommand(const QString &command, const QJsonObject &params)
{
    if (!m_connected) return;
    QUrl url(m_backendUrl + "/api/command");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    QJsonObject payload;
    payload["command"] = command;
    payload["params"] = params;
    QJsonDocument doc(payload);
    QNetworkReply *reply = m_networkManager->post(request, doc.toJson());
    connect(reply, &QNetworkReply::finished, [this, reply]() {
        if (reply->error() == QNetworkReply::NoError) {
            emit operationCompleted("command", QJsonDocument::fromJson(reply->readAll()).object());
        } else {
            emit operationFailed("command", reply->errorString());
        }
        reply->deleteLater();
    });
}

void Qt611BackendBridge::requestData(const QString &endpoint)
{
    QUrl url(m_backendUrl + endpoint);
    QNetworkRequest request(url);
    QNetworkReply *reply = m_networkManager->get(request);
    connect(reply, &QNetworkReply::finished, [this, reply, endpoint]() {
        if (reply->error() == QNetworkReply::NoError) {
            QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
            if (endpoint == "/api/processes") emit processesReceived(doc.array());
            else if (endpoint == "/api/network") emit networkConnectionsReceived(doc.array());
            else if (endpoint == "/api/telemetry") emit telemetryReceived(doc.object());
            else if (endpoint == "/api/incidents") emit incidentsReceived(doc.array());
            else if (endpoint == "/api/firewall/rules") emit firewallRulesReceived(doc.array());
            else if (endpoint == "/api/av/status") emit systemStatusReceived(doc.object());
            else if (endpoint == "/api/threats") emit logsReceived(doc.array());
        }
        reply->deleteLater();
    });
}

void Qt611BackendBridge::getSystemStatus() { requestData("/api/status"); }
void Qt611BackendBridge::getTelemetry() { requestData("/api/telemetry"); }
void Qt611BackendBridge::getProcesses() { requestData("/api/processes"); }
void Qt611BackendBridge::getNetworkConnections() { requestData("/api/network"); }
void Qt611BackendBridge::getIncidents() { requestData("/api/incidents"); }
void Qt611BackendBridge::getLogs() { requestData("/api/threats"); }
void Qt611BackendBridge::getFirewallRules() { requestData("/api/firewall/rules"); }
void Qt611BackendBridge::killProcess(quint32 pid) { Q_UNUSED(pid) }
void Qt611BackendBridge::blockIp(const QString &ip, const QString &reason) { Q_UNUSED(ip) Q_UNUSED(reason) }
void Qt611BackendBridge::blockApplication(const QString &app) { Q_UNUSED(app) }
void Qt611BackendBridge::unblockApplication(const QString &app) { Q_UNUSED(app) }
void Qt611BackendBridge::startAntivirusScan(const QString &target) { Q_UNUSED(target) }
void Qt611BackendBridge::onPingTimer() { if (m_connected) requestData("/api/status"); }
void Qt611BackendBridge::onReconnectTimer() { if (!m_connected) connectToBackend(); }
void Qt611BackendBridge::onNetworkReplyFinished(QNetworkReply *reply) { Q_UNUSED(reply) }
void Qt611BackendBridge::logMessage(const QString &level, const QString &message) { qDebug() << "[" << level << "]" << message; }

#include "qt611backendbridge.h"
#include <QJsonArray>
#include <QDebug>
#include <QDateTime>
#include <QUuid>
#include <QEventLoop>
#include <QTimer>
#include <QNetworkRequest>
#include <QUrl>
#include <QHttpMultiPart>

Qt611BackendBridge::Qt611BackendBridge(QObject *parent)
    : QObject(parent)
    , m_connected(false)
    , m_backendUrl("http://localhost:8080")
    , m_realTimeUpdates(true)
    , m_connectionStatus(0)
    , m_lastUpdateTimestamp(0)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_pingTimer(new QTimer(this))
    , m_reconnectTimer(new QTimer(this))
    , m_performanceTimer(new QTimer(this))
    , m_connectionTimeout(30000)
    , m_retryAttempts(5)
    , m_currentRetryCount(0)
    , m_autoReconnect(true)
    , m_performanceMonitoring(false)
    , m_detailedLogging(false)
    , m_batchMode(false)
{
    // Setup timers
    connect(m_pingTimer, &QTimer::timeout, this, &Qt611BackendBridge::onPingTimer);
    connect(m_reconnectTimer, &QTimer::timeout, this, &Qt611BackendBridge::onReconnectTimer);
    connect(m_performanceTimer, &QTimer::timeout, this, &Qt611BackendBridge::onPerformanceTimer);
    
    // Setup network manager
    connect(m_networkManager, &QNetworkAccessManager::finished, this, &Qt611BackendBridge::onNetworkReplyFinished);
    
    logMessage("INFO", "Qt611BackendBridge initialized (simplified version)");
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
            if (enabled) {
                m_pingTimer->start(30000);
            } else {
                m_pingTimer->stop();
            }
        }
    }
}

void Qt611BackendBridge::connectToBackend()
{
    if (m_connected) return;
    
    m_connectionStatus = 1; // Connecting
    emit connectionStatusChanged();
    
    // Simple HTTP connectivity test
    QUrl url(m_backendUrl + "/api/status");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    QNetworkReply *reply = m_networkManager->get(request);
    connect(reply, &QNetworkReply::finished, [this, reply]() {
        if (reply->error() == QNetworkReply::NoError) {
            m_connected = true;
            m_connectionStatus = 2; // Connected
            m_currentRetryCount = 0;
            emit connectedChanged();
            emit connectionStatusChanged();
            
            if (m_realTimeUpdates) {
                m_pingTimer->start(30000);
            }
            
            logMessage("INFO", "Connected to backend");
        } else {
            m_connected = false;
            m_connectionStatus = 0;
            m_lastError = reply->errorString();
            emit connectedChanged();
            emit connectionStatusChanged();
            emit lastErrorChanged();
            
            if (m_autoReconnect && m_currentRetryCount < m_retryAttempts) {
                m_currentRetryCount++;
                m_reconnectTimer->start(5000);
            }
            
            logMessage("ERROR", "Failed to connect: " + m_lastError);
        }
        reply->deleteLater();
    });
}

void Qt611BackendBridge::disconnectFromBackend()
{
    if (!m_connected) return;
    
    m_pingTimer->stop();
    m_reconnectTimer->stop();
    
    m_connected = false;
    m_connectionStatus = 0;
    m_currentRetryCount = 0;
    
    emit connectedChanged();
    emit connectionStatusChanged();
    
    logMessage("INFO", "Disconnected from backend");
}

void Qt611BackendBridge::sendCommand(const QString &command, const QJsonObject &params)
{
    if (!m_connected) {
        logMessage("WARNING", "Cannot send command - not connected");
        return;
    }
    
    QUrl url(m_backendUrl + "/api/command");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    QJsonObject payload;
    payload["command"] = command;
    payload["params"] = params;
    payload["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    
    QJsonDocument doc(payload);
    QNetworkReply *reply = m_networkManager->post(request, doc.toJson());
    
    connect(reply, &QNetworkReply::finished, [this, reply]() {
        if (reply->error() == QNetworkReply::NoError) {
            QByteArray response = reply->readAll();
            QJsonDocument doc = QJsonDocument::fromJson(response);
            emit commandResponse(reply->property("command").toString(), doc.object());
        } else {
            logMessage("ERROR", "Command failed: " + reply->errorString());
        }
        reply->deleteLater();
    });
}

void Qt611BackendBridge::requestData(const QString &endpoint)
{
    QUrl url(m_backendUrl + endpoint);
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    QNetworkReply *reply = m_networkManager->get(request);
    
    connect(reply, &QNetworkReply::finished, [this, reply, endpoint]() {
        if (reply->error() == QNetworkReply::NoError) {
            QByteArray response = reply->readAll();
            QJsonDocument doc = QJsonDocument::fromJson(response);
            
            if (endpoint == "/api/processes") {
                emit processesDataReceived(doc.array());
            } else if (endpoint == "/api/network") {
                emit networkDataReceived(doc.array());
            } else if (endpoint == "/api/telemetry") {
                emit telemetryDataReceived(doc.object());
            } else if (endpoint == "/api/incidents") {
                emit incidentsDataReceived(doc.array());
            } else if (endpoint == "/api/firewall/rules") {
                emit firewallRulesReceived(doc.array());
            } else if (endpoint == "/api/av/status") {
                emit antivirusStatusReceived(doc.object());
            } else if (endpoint == "/api/threats") {
                emit threatIndicatorsReceived(doc.array());
            }
        } else {
            logMessage("ERROR", "Request failed: " + reply->errorString());
        }
        reply->deleteLater();
    });
}

void Qt611BackendBridge::onPingTimer()
{
    if (m_connected) {
        requestData("/api/status");
    }
}

void Qt611BackendBridge::onReconnectTimer()
{
    if (!m_connected && m_autoReconnect) {
        connectToBackend();
    }
}

void Qt611BackendBridge::onPerformanceTimer()
{
    // Performance monitoring
}

void Qt611BackendBridge::onNetworkReplyFinished(QNetworkReply *reply)
{
    // Handled in individual request handlers
}

void Qt611BackendBridge::logMessage(const QString &level, const QString &message)
{
    qDebug() << "[" << level << "] BackendBridge:" << message;
    emit logMessageReceived(level, message);
}

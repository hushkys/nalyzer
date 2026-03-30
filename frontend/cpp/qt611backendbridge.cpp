#include "qt611backendbridge.h"
#include <QJsonArray>
#include <QDebug>
#include <QDateTime>
#include <QUuid>
#include <QEventLoop>
#include <QTimer>
#include <QNetworkRequest>
#include <QHttpMultiPart>

// Qt 6.11 TaskTree includes
#include <QtTaskTree/Task>
#include <QtTaskTree/TaskTree>

// Qt 6.11 OpenAPI includes
#include <QtOpenAPI/Generator>
#include <QtOpenAPI/Client>

Qt611BackendBridge::Qt611BackendBridge(QObject *parent)
    : QObject(parent)
    , m_connected(false)
    , m_backendUrl("ws://localhost:8080")
    , m_realTimeUpdates(true)
    , m_connectionStatus(0)
    , m_lastUpdateTimestamp(0)
    , m_webSocket(nullptr)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_pingTimer(new QTimer(this))
    , m_reconnectTimer(new QTimer(this))
    , m_performanceTimer(new QTimer(this))
    , m_taskTree(nullptr)
    , m_openApi(nullptr)
    , m_connectionTimeout(DEFAULT_CONNECTION_TIMEOUT)
    , m_retryAttempts(DEFAULT_RETRY_ATTEMPTS)
    , m_currentRetryCount(0)
    , m_autoReconnect(true)
    , m_performanceMonitoring(false)
    , m_detailedLogging(false)
    , m_batchMode(false)
{
    // Initialize WebSocket
    m_webSocket = new QWebSocket();
    
    // Connect WebSocket signals
    connect(m_webSocket, &QWebSocket::connected, this, &Qt611BackendBridge::onConnected);
    connect(m_webSocket, &QWebSocket::disconnected, this, &Qt611BackendBridge::onDisconnected);
    connect(m_webSocket, &QWebSocket::textMessageReceived, this, &Qt611BackendBridge::onTextMessageReceived);
    connect(m_webSocket, &QWebSocket::binaryMessageReceived, this, &Qt611BackendBridge::onBinaryMessageReceived);
    connect(m_webSocket, QOverload<QAbstractSocket::SocketError>::of(&QWebSocket::error), this, &Qt611BackendBridge::onError);
    connect(m_webSocket, &QWebSocket::stateChanged, this, &Qt611BackendBridge::onStateChanged);
    
    // Setup timers
    connect(m_pingTimer, &QTimer::timeout, this, &Qt611BackendBridge::onPingTimer);
    connect(m_reconnectTimer, &QTimer::timeout, this, &Qt611BackendBridge::onReconnectTimer);
    connect(m_performanceTimer, &QTimer::timeout, this, &Qt611BackendBridge::onPerformanceTimer);
    
    // Setup network manager
    connect(m_networkManager, &QNetworkAccessManager::finished, this, &Qt611BackendBridge::onNetworkReplyFinished);
    
    // Initialize Qt 6.11 components
    createTaskTree();
    setupOpenAPI();
    
    // Start performance monitoring if enabled
    if (m_performanceMonitoring) {
        m_performanceTimer->start(PERFORMANCE_INTERVAL);
    }
    
    logMessage("INFO", "Qt611BackendBridge initialized");
}

Qt611BackendBridge::~Qt611BackendBridge()
{
    disconnectFromBackend();
    
    // Clean up Qt 6.11 components
    if (m_taskTree) {
        delete m_taskTree;
    }
    
    if (m_openApi) {
        delete m_openApi;
    }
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
        
        if (enabled && m_connected) {
            m_pingTimer->start(PING_INTERVAL);
        } else {
            m_pingTimer->stop();
        }
    }
}

void Qt611BackendBridge::connectToBackend()
{
    if (m_connected) {
        return;
    }
    
    logMessage("INFO", QString("Connecting to backend: %1").arg(m_backendUrl));
    
    // Set connection status
    m_connectionStatus = 1; // Connecting
    emit connectionStatusChanged();
    
    // Connect with timeout
    m_webSocket->open(QUrl(m_backendUrl));
    
    // Setup connection timeout
    QTimer::singleShot(m_connectionTimeout, this, [this]() {
        if (!m_connected) {
            setError("Connection timeout");
            handleConnectionError();
        }
    });
}

void Qt611BackendBridge::disconnectFromBackend()
{
    if (!m_connected) {
        return;
    }
    
    logMessage("INFO", "Disconnecting from backend");
    
    m_autoReconnect = false;
    m_webSocket->close();
    m_pingTimer->stop();
    m_reconnectTimer->stop();
}

void Qt611BackendBridge::reconnectToBackend()
{
    if (m_connected) {
        disconnectFromBackend();
    }
    
    m_currentRetryCount = 0;
    m_autoReconnect = true;
    connectToBackend();
}

void Qt611BackendBridge::startAsyncOperation(const QString &operation, const QJsonObject &params)
{
    QString operationId = QUuid::createUuid().toString();
    
    logMessage("INFO", QString("Starting async operation: %1 (ID: %2)").arg(operation, operationId));
    
    // Create Qt 6.11 TaskTree task
    Task *task = new Task();
    task->setId(operationId);
    task->setName(operation);
    task->setData(params);
    
    // Connect task signals
    connect(task, &Task::started, this, [this, operationId]() {
        emit asyncOperationStarted(operationId);
        emit operationStarted(operationId, "Async Operation");
    });
    
    connect(task, &Task::progress, this, [this, operationId](int progress) {
        emit asyncOperationProgress(operationId, progress);
        emit operationProgress(operationId, progress);
    });
    
    connect(task, &Task::finished, this, [this, operationId, operation]() {
        QJsonObject result;
        result["operation"] = operation;
        result["status"] = "completed";
        result["timestamp"] = QDateTime::currentMSecsSinceEpoch();
        
        emit asyncOperationCompleted(operationId, result);
        emit operationCompleted(operationId, result);
        
        // Clean up task
        Task *task = m_activeTasks.take(operationId);
        if (task) {
            delete task;
        }
    });
    
    connect(task, &Task::failed, this, [this, operationId, operation](const QString &error) {
        emit asyncOperationFailed(operationId, error);
        emit operationFailed(operationId, error);
        
        // Clean up task
        Task *task = m_activeTasks.take(operationId);
        if (task) {
            delete task;
        }
    });
    
    // Add to active tasks
    m_activeTasks[operationId] = task;
    
    // Add to task tree
    m_taskTree->addTask(task);
    
    // Start the task
    task->start();
    
    // Process the operation
    processAsyncOperation(operationId, params);
}

void Qt611BackendBridge::cancelAsyncOperation(const QString &operationId)
{
    Task *task = m_activeTasks.value(operationId);
    if (task) {
        logMessage("INFO", QString("Cancelling async operation: %1").arg(operationId));
        task->cancel();
    }
}

void Qt611BackendBridge::pauseAsyncOperation(const QString &operationId)
{
    Task *task = m_activeTasks.value(operationId);
    if (task) {
        logMessage("INFO", QString("Pausing async operation: %1").arg(operationId));
        task->pause();
    }
}

void Qt611BackendBridge::resumeAsyncOperation(const QString &operationId)
{
    Task *task = m_activeTasks.value(operationId);
    if (task) {
        logMessage("INFO", QString("Resuming async operation: %1").arg(operationId));
        task->resume();
    }
}

void Qt611BackendBridge::getSystemStatus()
{
    sendHttpRequest("/api/system/status");
}

void Qt611BackendBridge::getTelemetry()
{
    sendHttpRequest("/api/telemetry");
}

void Qt611BackendBridge::getProcesses()
{
    sendHttpRequest("/api/processes");
}

void Qt611BackendBridge::getNetworkConnections()
{
    sendHttpRequest("/api/network");
}

void Qt611BackendBridge::getIncidents()
{
    sendHttpRequest("/api/incidents");
}

void Qt611BackendBridge::getLogs()
{
    sendHttpRequest("/api/logs");
}

void Qt611BackendBridge::getFirewallRules()
{
    sendHttpRequest("/api/firewall/rules");
}

void Qt611BackendBridge::blockIp(const QString &ip, const QString &label)
{
    QJsonObject params;
    params["ip"] = ip;
    params["label"] = label;
    sendHttpRequest("/api/firewall/block_ip", params);
}

void Qt611BackendBridge::blockApplication(const QString &appPath)
{
    QJsonObject params;
    params["appPath"] = appPath;
    sendHttpRequest("/api/firewall/block", params);
}

void Qt611BackendBridge::unblockApplication(const QString &appPath)
{
    QJsonObject params;
    params["appPath"] = appPath;
    sendHttpRequest("/api/firewall/unblock", params);
}

void Qt611BackendBridge::killProcess(quint32 pid)
{
    QJsonObject params;
    params["pid"] = pid;
    sendHttpRequest("/api/processes/kill", params);
}

void Qt611BackendBridge::startAntivirusScan(const QString &mode)
{
    QJsonObject params;
    params["mode"] = mode;
    sendHttpRequest("/api/antivirus/scan", params);
}

void Qt611BackendBridge::getSecurityPosture()
{
    sendHttpRequest("/api/security/posture");
}

void Qt611BackendBridge::mitigateVulnerability(const QString &action)
{
    QJsonObject params;
    params["action"] = action;
    sendHttpRequest("/api/security/mitigate", params);
}

void Qt611BackendBridge::generateApiClient(const QString &specUrl)
{
    if (!m_openApi) {
        setError("OpenAPI not initialized");
        return;
    }
    
    logMessage("INFO", QString("Generating API client from: %1").arg(specUrl));
    
    // Use Qt 6.11 OpenAPI generator
    OpenAPI::Generator *generator = new OpenAPI::Generator(this);
    
    connect(generator, &OpenAPI::Generator::finished, this, [this, specUrl](const QJsonObject &client) {
        m_apiSpecs[specUrl] = client;
        logMessage("INFO", "API client generated successfully");
    });
    
    connect(generator, &OpenAPI::Generator::error, this, [this](const QString &error) {
        setError(QString("API client generation failed: %1").arg(error));
    });
    
    generator->generateFromUrl(specUrl);
}

void Qt611BackendBridge::callApiMethod(const QString &method, const QJsonObject &params)
{
    if (!m_openApi) {
        setError("OpenAPI not initialized");
        return;
    }
    
    // Use Qt 6.11 OpenAPI client
    OpenAPI::Client *client = new OpenAPI::Client(this);
    
    connect(client, &OpenAPI::Client::finished, this, [this, method](const QJsonObject &response) {
        handleApiResponse(response);
        emit operationCompleted(method, response);
    });
    
    connect(client, &OpenAPI::Client::error, this, [this, method](const QString &error) {
        setError(QString("API call failed: %1").arg(error));
        emit operationFailed(method, error);
    });
    
    client->call(method, params);
}

void Qt611BackendBridge::validateApiResponse(const QJsonObject &response)
{
    if (!m_openApi) {
        setError("OpenAPI not initialized");
        return;
    }
    
    // Use Qt 6.11 OpenAPI validation
    bool isValid = m_openApi->validateResponse(response);
    
    QJsonObject result;
    result["valid"] = isValid;
    result["timestamp"] = QDateTime::currentMSecsSinceEpoch();
    
    if (isValid) {
        logMessage("INFO", "API response validation passed");
    } else {
        logMessage("WARNING", "API response validation failed");
    }
    
    emit operationCompleted("validateApiResponse", result);
}

void Qt611BackendBridge::enablePerformanceMonitoring(bool enabled)
{
    if (m_performanceMonitoring != enabled) {
        m_performanceMonitoring = enabled;
        
        if (enabled) {
            m_performanceTimer->start(PERFORMANCE_INTERVAL);
            logMessage("INFO", "Performance monitoring enabled");
        } else {
            m_performanceTimer->stop();
            logMessage("INFO", "Performance monitoring disabled");
        }
    }
}

void Qt611BackendBridge::enableDetailedLogging(bool enabled)
{
    m_detailedLogging = enabled;
    logMessage("INFO", QString("Detailed logging %1").arg(enabled ? "enabled" : "disabled"));
}

void Qt611BackendBridge::setConnectionTimeout(int timeout)
{
    m_connectionTimeout = timeout;
    logMessage("INFO", QString("Connection timeout set to %1ms").arg(timeout));
}

void Qt611BackendBridge::setRetryAttempts(int attempts)
{
    m_retryAttempts = attempts;
    logMessage("INFO", QString("Retry attempts set to %1").arg(attempts));
}

void Qt611BackendBridge::setBatchMode(bool enabled)
{
    m_batchMode = enabled;
    logMessage("INFO", QString("Batch mode %1").arg(enabled ? "enabled" : "disabled"));
}

QJsonObject Qt611BackendBridge::getConnectionStats()
{
    updateConnectionStats();
    return m_connectionStats;
}

QJsonObject Qt611BackendBridge::getPerformanceStats()
{
    updatePerformanceStats();
    return m_performanceStats;
}

QJsonObject Qt611BackendBridge::getOperationQueue()
{
    QJsonObject queue;
    queue["size"] = m_operationQueue.size();
    queue["maxSize"] = MAX_OPERATION_QUEUE_SIZE;
    queue["batchMode"] = m_batchMode;
    
    QJsonArray operations;
    for (const auto &op : m_operationQueue) {
        operations.append(op);
    }
    queue["operations"] = operations;
    
    return queue;
}

void Qt611BackendBridge::clearStats()
{
    m_performanceStats = QJsonObject();
    m_connectionStats = QJsonObject();
    logMessage("INFO", "Statistics cleared");
}

void Qt611BackendBridge::onConnected()
{
    m_connected = true;
    m_connectionStatus = 2; // Connected
    m_currentRetryCount = 0;
    
    emit connectedChanged();
    emit connectionStatusChanged();
    
    logMessage("INFO", "Connected to backend");
    
    // Start real-time updates
    if (m_realTimeUpdates) {
        m_pingTimer->start(PING_INTERVAL);
    }
    
    // Request initial data
    getSystemStatus();
    getTelemetry();
}

void Qt611BackendBridge::onDisconnected()
{
    m_connected = false;
    m_connectionStatus = 0; // Disconnected
    
    emit connectedChanged();
    emit connectionStatusChanged();
    
    logMessage("INFO", "Disconnected from backend");
    
    // Stop timers
    m_pingTimer->stop();
    
    // Auto-reconnect if enabled
    if (m_autoReconnect && m_currentRetryCount < m_retryAttempts) {
        m_currentRetryCount++;
        m_reconnectTimer->start(5000); // Retry after 5 seconds
    }
}

void Qt611BackendBridge::onTextMessageReceived(const QString &message)
{
    QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8());
    if (doc.isObject()) {
        processMessage(doc.object());
    }
    
    m_lastUpdateTimestamp = QDateTime::currentMSecsSinceEpoch();
    emit lastUpdateTimestampChanged();
}

void Qt611BackendBridge::onBinaryMessageReceived(const QByteArray &message)
{
    // Handle binary messages (e.g., large data, images)
    logMessage("INFO", QString("Received binary message: %1 bytes").arg(message.size()));
}

void Qt611BackendBridge::onError()
{
    QString errorString = m_webSocket->errorString();
    setError(errorString);
    handleConnectionError();
}

void Qt611BackendBridge::onStateChanged()
{
    QAbstractSocket::SocketState state = m_webSocket->state();
    logMessage("INFO", QString("WebSocket state changed: %1").arg(state));
}

void Qt611BackendBridge::onPingTimer()
{
    if (m_connected) {
        QJsonObject ping;
        ping["type"] = "ping";
        ping["timestamp"] = QDateTime::currentMSecsSinceEpoch();
        sendWebSocketMessage(ping);
    }
}

void Qt611BackendBridge::onReconnectTimer()
{
    m_reconnectTimer->stop();
    connectToBackend();
}

void Qt611BackendBridge::onPerformanceTimer()
{
    if (m_performanceMonitoring) {
        updatePerformanceStats();
        emit performanceMetricsUpdated(m_performanceStats);
    }
}

void Qt611BackendBridge::onTaskStarted(const QString &taskId)
{
    logMessage("INFO", QString("Task started: %1").arg(taskId));
}

void Qt611BackendBridge::onTaskProgress(const QString &taskId, int progress)
{
    logMessage("DEBUG", QString("Task progress: %1 - %2%").arg(taskId).arg(progress));
}

void Qt611BackendBridge::onTaskCompleted(const QString &taskId, const QJsonObject &result)
{
    logMessage("INFO", QString("Task completed: %1").arg(taskId));
}

void Qt611BackendBridge::onTaskFailed(const QString &taskId, const QString &error)
{
    logMessage("ERROR", QString("Task failed: %1 - %2").arg(taskId).arg(error));
}

void Qt611BackendBridge::onNetworkReplyFinished()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) {
        return;
    }
    
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        
        if (doc.isObject()) {
            processMessage(doc.object());
        }
    } else {
        setError(QString("Network error: %1").arg(reply->errorString()));
    }
    
    reply->deleteLater();
}

void Qt611BackendBridge::onNetworkReplyError(QNetworkReply::NetworkError error)
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (reply) {
        setError(QString("Network error: %1").arg(reply->errorString()));
    }
}

void Qt611BackendBridge::sendHttpRequest(const QString &endpoint, const QJsonObject &params)
{
    QString url = m_backendUrl.replace("ws://", "http://").replace("wss://", "https://") + endpoint;
    QNetworkRequest request(QUrl(url));
    
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    QJsonDocument doc(params);
    QByteArray data = doc.toJson();
    
    if (m_detailedLogging) {
        logMessage("DEBUG", QString("HTTP Request: %1").arg(url));
    }
    
    m_networkManager->post(request, data);
}

void Qt611BackendBridge::sendWebSocketMessage(const QJsonObject &message)
{
    if (m_connected) {
        QJsonDocument doc(message);
        m_webSocket->sendTextMessage(doc.toJson());
        
        if (m_detailedLogging) {
            logMessage("DEBUG", QString("WebSocket message sent: %1").arg(QString(doc.toJson())));
        }
    }
}

void Qt611BackendBridge::processMessage(const QJsonObject &message)
{
    QString type = message["type"].toString();
    
    if (type == "systemStatus") {
        emit systemStatusReceived(message);
    } else if (type == "telemetry") {
        emit telemetryReceived(message);
    } else if (type == "processes") {
        emit processesReceived(message["processes"].toArray());
    } else if (type == "network") {
        emit networkConnectionsReceived(message["connections"].toArray());
    } else if (type == "incidents") {
        emit incidentsReceived(message["incidents"].toArray());
    } else if (type == "logs") {
        emit logsReceived(message["logs"].toArray());
    } else if (type == "firewallRules") {
        emit firewallRulesReceived(message["rules"].toArray());
    } else if (type == "operationResult") {
        QString operationId = message["operationId"].toString();
        QJsonObject result = message["result"].toObject();
        emit operationCompleted(operationId, result);
    } else if (type == "operationError") {
        QString operationId = message["operationId"].toString();
        QString error = message["error"].toString();
        emit operationFailed(operationId, error);
    } else {
        logMessage("WARNING", QString("Unknown message type: %1").arg(type));
    }
}

void Qt611BackendBridge::updateConnectionStats()
{
    m_connectionStats["connected"] = m_connected;
    m_connectionStats["status"] = m_connectionStatus;
    m_connectionStats["url"] = m_backendUrl;
    m_connectionStats["lastUpdate"] = m_lastUpdateTimestamp;
    m_connectionStats["retryCount"] = m_currentRetryCount;
    m_connectionStats["autoReconnect"] = m_autoReconnect;
}

void Qt611BackendBridge::updatePerformanceStats()
{
    m_performanceStats["timestamp"] = QDateTime::currentMSecsSinceEpoch();
    m_performanceStats["activeTasks"] = m_activeTasks.size();
    m_performanceStats["queueSize"] = m_operationQueue.size();
    m_performanceStats["realTimeUpdates"] = m_realTimeUpdates;
    m_performanceStats["performanceMonitoring"] = m_performanceMonitoring;
}

void Qt611BackendBridge::logMessage(const QString &level, const QString &message)
{
    if (m_detailedLogging || level == "ERROR" || level == "WARNING") {
        QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
        qDebug() << QString("[%1] [%2] Qt611BackendBridge: %3").arg(timestamp, level, message);
    }
}

void Qt611BackendBridge::createTaskTree()
{
    m_taskTree = new TaskTree(this);
    
    // Configure task tree
    m_taskTree->setMaxConcurrentTasks(5);
    m_taskTree->setRetryAttempts(3);
    m_taskTree->setTimeout(30000);
    
    logMessage("INFO", "Qt 6.11 TaskTree created");
}

void Qt611BackendBridge::setupOpenAPI()
{
    m_openApi = new OpenAPI(this);
    
    // Configure OpenAPI
    m_openApi->setValidationEnabled(true);
    m_openApi->setCacheEnabled(true);
    
    logMessage("INFO", "Qt 6.11 OpenAPI setup completed");
}

void Qt611BackendBridge::processAsyncOperation(const QString &operationId, const QJsonObject &params)
{
    // Process different types of async operations
    QString operation = params["operation"].toString();
    
    if (operation == "batchScan") {
        // Example: Batch antivirus scan
        startAsyncOperation("antivirusScan", params);
    } else if (operation == "bulkBlock") {
        // Example: Bulk IP blocking
        startAsyncOperation("bulkIpBlock", params);
    } else {
        // Default operation processing
        logMessage("INFO", QString("Processing async operation: %1").arg(operation));
    }
}

void Qt611BackendBridge::handleApiResponse(const QJsonObject &response)
{
    // Handle Qt 6.11 OpenAPI responses
    logMessage("INFO", "API response handled successfully");
}

void Qt611BackendBridge::setError(const QString &error)
{
    m_lastError = error;
    emit lastErrorChanged();
    logMessage("ERROR", error);
}

void Qt611BackendBridge::clearError()
{
    if (!m_lastError.isEmpty()) {
        m_lastError.clear();
        emit lastErrorChanged();
    }
}

void Qt611BackendBridge::handleConnectionError()
{
    m_connectionStatus = 3; // Error
    emit connectionStatusChanged();
    
    // Schedule reconnect if auto-reconnect is enabled
    if (m_autoReconnect && m_currentRetryCount < m_retryAttempts) {
        m_reconnectTimer->start(5000);
    }
}

void Qt611BackendBridge::handleOperationError(const QString &operationId, const QString &error)
{
    logMessage("ERROR", QString("Operation %1 failed: %2").arg(operationId).arg(error));
}

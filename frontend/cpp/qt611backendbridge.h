#ifndef QT611BACKENDBRIDGE_H
#define QT611BACKENDBRIDGE_H

#include <QObject>
#include <QWebSocket>
#include <QNetworkAccessManager>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTimer>
#include <QNetworkReply>
#include <QThread>
#include <QMutex>
#include <QQueue>

// Qt 6.11 TaskTree support
#include <QtTaskTree/TaskTree>

// Qt 6.11 OpenAPI support
#include <QtOpenAPI/OpenAPI>

class Qt611BackendBridge : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool connected READ connected NOTIFY connectedChanged)
    Q_PROPERTY(QString backendUrl READ backendUrl WRITE setBackendUrl NOTIFY backendUrlChanged)
    Q_PROPERTY(bool realTimeUpdates READ realTimeUpdates WRITE setRealTimeUpdates NOTIFY realTimeUpdatesChanged)
    Q_PROPERTY(int connectionStatus READ connectionStatus NOTIFY connectionStatusChanged)
    Q_PROPERTY(QString lastError READ lastError NOTIFY lastErrorChanged)
    Q_PROPERTY(qint64 lastUpdateTimestamp READ lastUpdateTimestamp NOTIFY lastUpdateTimestampChanged)

public:
    explicit Qt611BackendBridge(QObject *parent = nullptr);
    ~Qt611BackendBridge();

    // Property getters
    bool connected() const { return m_connected; }
    QString backendUrl() const { return m_backendUrl; }
    bool realTimeUpdates() const { return m_realTimeUpdates; }
    int connectionStatus() const { return m_connectionStatus; }
    QString lastError() const { return m_lastError; }
    qint64 lastUpdateTimestamp() const { return m_lastUpdateTimestamp; }

    // Property setters
    void setBackendUrl(const QString &url);
    void setRealTimeUpdates(bool enabled);

    // Connection management
    Q_INVOKABLE void connectToBackend();
    Q_INVOKABLE void disconnectFromBackend();
    Q_INVOKABLE void reconnectToBackend();

    // Qt 6.11 TaskTree async operations
    Q_INVOKABLE void startAsyncOperation(const QString &operation, const QJsonObject &params);
    Q_INVOKABLE void cancelAsyncOperation(const QString &operationId);
    Q_INVOKABLE void pauseAsyncOperation(const QString &operationId);
    Q_INVOKABLE void resumeAsyncOperation(const QString &operationId);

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

    // Qt 6.11 OpenAPI methods
    Q_INVOKABLE void generateApiClient(const QString &specUrl);
    Q_INVOKABLE void callApiMethod(const QString &method, const QJsonObject &params);
    Q_INVOKABLE void validateApiResponse(const QJsonObject &response);

    // Advanced features
    Q_INVOKABLE void enablePerformanceMonitoring(bool enabled);
    Q_INVOKABLE void enableDetailedLogging(bool enabled);
    Q_INVOKABLE void setConnectionTimeout(int timeout);
    Q_INVOKABLE void setRetryAttempts(int attempts);
    Q_INVOKABLE void setBatchMode(bool enabled);

    // Statistics and monitoring
    Q_INVOKABLE QJsonObject getConnectionStats();
    Q_INVOKABLE QJsonObject getPerformanceStats();
    Q_INVOKABLE QJsonObject getOperationQueue();
    Q_INVOKABLE void clearStats();

signals:
    void connectedChanged();
    void backendUrlChanged();
    void realTimeUpdatesChanged();
    void connectionStatusChanged();
    void lastErrorChanged();
    void lastUpdateTimestampChanged();

    // Data signals
    void systemStatusReceived(const QJsonObject &status);
    void telemetryReceived(const QJsonObject &telemetry);
    void processesReceived(const QJsonArray &processes);
    void networkConnectionsReceived(const QJsonArray &connections);
    void incidentsReceived(const QJsonArray &incidents);
    void logsReceived(const QJsonArray &logs);
    void firewallRulesReceived(const QJsonArray &rules);

    // Operation signals
    void operationStarted(const QString &operationId, const QString &operation);
    void operationProgress(const QString &operationId, int progress);
    void operationCompleted(const QString &operationId, const QJsonObject &result);
    void operationFailed(const QString &operationId, const QString &error);

    // Qt 6.11 specific signals
    void asyncOperationStarted(const QString &operationId);
    void asyncOperationProgress(const QString &operationId, int progress);
    void asyncOperationCompleted(const QString &operationId, const QJsonObject &result);
    void asyncOperationFailed(const QString &operationId, const QString &error);

    // Performance signals
    void performanceMetricsUpdated(const QJsonObject &metrics);
    void connectionMetricsUpdated(const QJsonObject &metrics);

private slots:
    void onConnected();
    void onDisconnected();
    void onTextMessageReceived(const QString &message);
    void onBinaryMessageReceived(const QByteArray &message);
    void onError();
    void onStateChanged();
    void onPingTimer();
    void onReconnectTimer();
    void onPerformanceTimer();

    // Qt 6.11 TaskTree slots
    void onTaskStarted(const QString &taskId);
    void onTaskProgress(const QString &taskId, int progress);
    void onTaskCompleted(const QString &taskId, const QJsonObject &result);
    void onTaskFailed(const QString &taskId, const QString &error);

    // Network slots
    void onNetworkReplyFinished();
    void onNetworkReplyError(QNetworkReply::NetworkError error);

private:
    // Core properties
    bool m_connected;
    QString m_backendUrl;
    bool m_realTimeUpdates;
    int m_connectionStatus;
    QString m_lastError;
    qint64 m_lastUpdateTimestamp;

    // WebSocket and network
    QWebSocket *m_webSocket;
    QNetworkAccessManager *m_networkManager;
    QTimer *m_pingTimer;
    QTimer *m_reconnectTimer;
    QTimer *m_performanceTimer;

    // Qt 6.11 TaskTree
    TaskTree *m_taskTree;
    QHash<QString, Task*> m_activeTasks;

    // Qt 6.11 OpenAPI
    OpenAPI *m_openApi;
    QHash<QString, QJsonObject> m_apiSpecs;

    // Connection management
    int m_connectionTimeout;
    int m_retryAttempts;
    int m_currentRetryCount;
    bool m_autoReconnect;

    // Performance monitoring
    bool m_performanceMonitoring;
    bool m_detailedLogging;
    QJsonObject m_performanceStats;
    QJsonObject m_connectionStats;

    // Operation queue
    QQueue<QJsonObject> m_operationQueue;
    QMutex m_queueMutex;
    bool m_batchMode;

    // Utility methods
    void sendHttpRequest(const QString &endpoint, const QJsonObject &params = QJsonObject());
    void sendWebSocketMessage(const QJsonObject &message);
    void processMessage(const QJsonObject &message);
    void updateConnectionStats();
    void updatePerformanceStats();
    void logMessage(const QString &level, const QString &message);
    
    // Qt 6.11 specific methods
    void createTaskTree();
    void setupOpenAPI();
    void processAsyncOperation(const QString &operationId, const QJsonObject &params);
    void handleApiResponse(const QJsonObject &response);
    
    // Error handling
    void setError(const QString &error);
    void clearError();
    void handleConnectionError();
    void handleOperationError(const QString &operationId, const QString &error);

    // Constants
    static const int DEFAULT_CONNECTION_TIMEOUT = 30000;
    static const int DEFAULT_RETRY_ATTEMPTS = 3;
    static const int PING_INTERVAL = 30000;
    static const int PERFORMANCE_INTERVAL = 1000;
    static const int MAX_OPERATION_QUEUE_SIZE = 100;
};

#endif // QT611BACKENDBRIDGE_H

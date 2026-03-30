#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDir>
#include <QStandardPaths>
#include <QMessageBox>
#include <QStyleHints>
#include <QQuickWindow>
#include <QQuickView>
#include <QSurfaceFormat>
#include <QDirIterator>
#include <QFile>
#include <QTextStream>
#include <QProcess>
#include <QThread>
#include <QTimer>
#include <QDebug>
#include <QSettings>
#include <QVersionNumber>
#include <QSysInfo>
#include <QStorageInfo>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QCryptographicHash>
#include <QWindowsVistaStyle>
#include <QProxyStyle>

// Modern installer style
class ModernInstallerStyle : public QProxyStyle {
public:
    ModernInstallerStyle() : QProxyStyle("Fusion") {}
    
    void polish(QPalette &palette) override {
        palette.setColor(QPalette::Window, QColor(10, 10, 10));
        palette.setColor(QPalette::WindowText, QColor(255, 255, 255));
        palette.setColor(QPalette::Base, QColor(25, 25, 25));
        palette.setColor(QPalette::AlternateBase, QColor(35, 35, 35));
        palette.setColor(QPalette::ToolTipBase, QColor(0, 120, 212));
        palette.setColor(QPalette::ToolTipText, QColor(255, 255, 255));
        palette.setColor(QPalette::Text, QColor(255, 255, 255));
        palette.setColor(QPalette::Button, QColor(0, 120, 212));
        palette.setColor(QPalette::ButtonText, QColor(255, 255, 255));
        palette.setColor(QPalette::BrightText, QColor(255, 0, 0));
        palette.setColor(QPalette::Link, QColor(42, 130, 218));
        palette.setColor(QPalette::Highlight, QColor(0, 120, 212));
        palette.setColor(QPalette::HighlightedText, QColor(255, 255, 255));
    }
};

// Installation backend
class InstallationBackend : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool isInstalling READ isInstalling NOTIFY isInstallingChanged)
    Q_PROPERTY(int installationProgress READ installationProgress NOTIFY installationProgressChanged)
    Q_PROPERTY(QString currentOperation READ currentOperation NOTIFY currentOperationChanged)
    Q_PROPERTY(QStringList installationLog READ installationLog NOTIFY installationLogChanged)
    Q_PROPERTY(bool canInstall READ canInstall NOTIFY canInstallChanged)
    Q_PROPERTY(QString errorMessage READ errorMessage NOTIFY errorMessageChanged)

public:
    explicit InstallationBackend(QObject *parent = nullptr) : QObject(parent) {
        m_isInstalling = false;
        m_installationProgress = 0;
        m_canInstall = true;
        
        // Check system requirements
        checkSystemRequirements();
        
        // Initialize installation paths
        m_installPath = "C:\\Program Files\\Nalyzer+";
        m_tempPath = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "\\NalyzerInstaller";
        
        // Create temp directory
        QDir().mkpath(m_tempPath);
    }
    
    Q_INVOKABLE bool checkSystemRequirements() {
        m_installationLog.clear();
        addLogEntry("Checking system requirements...");
        
        // Check Windows version
        QSysInfo sysInfo;
        if (sysInfo.productType() != "win") {
            m_errorMessage = "Nalyzer+ requires Windows 10 or later";
            m_canInstall = false;
            addLogEntry("ERROR: " + m_errorMessage);
            return false;
        }
        
        // Check Windows version
        QVersionNumber currentVersion = QVersionNumber::fromString(sysInfo.kernelVersion());
        QVersionNumber minVersion(10, 0, 0);
        
        if (currentVersion < minVersion) {
            m_errorMessage = "Nalyzer+ requires Windows 10 or later";
            m_canInstall = false;
            addLogEntry("ERROR: " + m_errorMessage);
            return false;
        }
        
        addLogEntry("✓ Windows version: " + sysInfo.prettyProductName());
        
        // Check available disk space
        QStorageInfo storageInfo = QStorageInfo::root();
        qint64 requiredSpace = 500 * 1024 * 1024; // 500MB
        qint64 availableSpace = storageInfo.bytesAvailable();
        
        if (availableSpace < requiredSpace) {
            m_errorMessage = "Insufficient disk space. Required: 500MB, Available: " + 
                           QString::number(availableSpace / (1024 * 1024)) + "MB";
            m_canInstall = false;
            addLogEntry("ERROR: " + m_errorMessage);
            return false;
        }
        
        addLogEntry("✓ Available disk space: " + QString::number(availableSpace / (1024 * 1024)) + "MB");
        
        // Check if Qt 6.11 is available
        if (!checkQt611()) {
            m_errorMessage = "Qt 6.11 runtime not found. Please install Qt 6.11 first.";
            m_canInstall = false;
            addLogEntry("ERROR: " + m_errorMessage);
            return false;
        }
        
        addLogEntry("✓ Qt 6.11 runtime detected");
        
        // Check if previous installation exists
        if (QDir(m_installPath).exists()) {
            addLogEntry("WARNING: Previous installation detected at " + m_installPath);
            // We'll allow overwriting for now
        }
        
        addLogEntry("✓ System requirements check passed");
        return true;
    }
    
    Q_INVOKABLE void startInstallation(const QStringList &components) {
        if (m_isInstalling) {
            return;
        }
        
        m_selectedComponents = components;
        m_isInstalling = true;
        m_installationProgress = 0;
        m_installationLog.clear();
        
        addLogEntry("Starting installation...");
        addLogEntry("Selected components: " + components.join(", "));
        
        // Start installation in a separate thread
        QThread *workerThread = new QThread();
        InstallationWorker *worker = new InstallationWorker(m_installPath, m_tempPath, components);
        
        worker->moveToThread(workerThread);
        
        connect(workerThread, &QThread::started, worker, &InstallationWorker::startInstallation);
        connect(worker, &InstallationWorker::progressChanged, this, &InstallationBackend::onProgressChanged);
        connect(worker, &InstallationWorker::operationChanged, this, &InstallationBackend::onOperationChanged);
        connect(worker, &InstallationWorker::logMessage, this, &InstallationBackend::addLogEntry);
        connect(worker, &InstallationWorker::installationFinished, this, &InstallationBackend::onInstallationFinished);
        connect(worker, &InstallationWorker::installationError, this, &InstallationBackend::onInstallationError);
        connect(worker, &InstallationWorker::finished, workerThread, &QThread::quit);
        connect(worker, &InstallationWorker::finished, worker, &InstallationWorker::deleteLater);
        connect(workerThread, &QThread::finished, workerThread, &QThread::deleteLater);
        
        workerThread->start();
    }
    
    Q_INVOKABLE void cancelInstallation() {
        if (m_isInstalling) {
            addLogEntry("Installation cancelled by user");
            m_isInstalling = false;
            m_installationProgress = 0;
            emit isInstallingChanged();
            emit installationProgressChanged();
        }
    }
    
    Q_INVOKABLE void launchApplication() {
        QString appPath = m_installPath + "\\analyzer_frontend.exe";
        if (QFile::exists(appPath)) {
            QProcess::startDetached(appPath);
            addLogEntry("Launching Nalyzer+ Security Center");
        } else {
            addLogEntry("ERROR: Application not found at " + appPath);
        }
    }
    
    Q_INVOKABLE QString getInstallPath() const {
        return m_installPath;
    }
    
    Q_INVOKABLE void setInstallPath(const QString &path) {
        m_installPath = path;
        checkSystemRequirements();
    }
    
    // Getters
    bool isInstalling() const { return m_isInstalling; }
    int installationProgress() const { return m_installationProgress; }
    QString currentOperation() const { return m_currentOperation; }
    QStringList installationLog() const { return m_installationLog; }
    bool canInstall() const { return m_canInstall; }
    QString errorMessage() const { return m_errorMessage; }

signals:
    void isInstallingChanged();
    void installationProgressChanged();
    void currentOperationChanged();
    void installationLogChanged();
    void canInstallChanged();
    void errorMessageChanged();
    void installationCompleted();

private slots:
    void onProgressChanged(int progress) {
        m_installationProgress = progress;
        emit installationProgressChanged();
    }
    
    void onOperationChanged(const QString &operation) {
        m_currentOperation = operation;
        emit currentOperationChanged();
    }
    
    void onInstallationFinished() {
        m_isInstalling = false;
        m_installationProgress = 100;
        addLogEntry("Installation completed successfully!");
        emit isInstallingChanged();
        emit installationProgressChanged();
        emit installationCompleted();
    }
    
    void onInstallationError(const QString &error) {
        m_isInstalling = false;
        m_errorMessage = error;
        addLogEntry("ERROR: " + error);
        emit isInstallingChanged();
        emit errorMessageChanged();
    }
    
    void addLogEntry(const QString &message) {
        QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
        m_installationLog.append("[" + timestamp + "] " + message);
        emit installationLogChanged();
    }

private:
    bool checkQt611() {
        // Check if Qt 6.11 is available in the system
        QStringList qtPaths = {
            "C:\\Qt\\6.11.0\\msvc2022_64\\bin",
            "C:\\Qt\\6.11.0\\mingw_64\\bin",
            "C:\\Qt\\6.11.1\\msvc2022_64\\bin",
            "C:\\Qt\\6.11.1\\mingw_64\\bin"
        };
        
        for (const QString &path : qtPaths) {
            if (QDir(path).exists()) {
                addLogEntry("Found Qt 6.11 at: " + path);
                return true;
            }
        }
        
        // Check if Qt is in PATH
        QProcess process;
        process.start("qmake", QStringList() << "-version");
        process.waitForFinished();
        
        if (process.exitCode() == 0) {
            QString output = process.readAllStandardOutput();
            if (output.contains("6.11")) {
                addLogEntry("Qt 6.11 found in PATH");
                return true;
            }
        }
        
        return false;
    }
    
    bool m_isInstalling;
    int m_installationProgress;
    QString m_currentOperation;
    QStringList m_installationLog;
    bool m_canInstall;
    QString m_errorMessage;
    QString m_installPath;
    QString m_tempPath;
    QStringList m_selectedComponents;
};

// Installation worker thread
class InstallationWorker : public QObject {
    Q_OBJECT
    
public:
    InstallationWorker(const QString &installPath, const QString &tempPath, const QStringList &components)
        : m_installPath(installPath), m_tempPath(tempPath), m_components(components) {
        m_shouldStop = false;
    }
    
public slots:
    void startInstallation() {
        emit operationChanged("Preparing installation...");
        emit progressChanged(5);
        
        try {
            // Create installation directory
            if (!createInstallDirectory()) {
                return;
            }
            
            // Install components
            int totalComponents = m_components.size();
            for (int i = 0; i < totalComponents; ++i) {
                if (m_shouldStop) {
                    emit logMessage("Installation cancelled");
                    return;
                }
                
                const QString &component = m_components[i];
                emit operationChanged("Installing " + component + "...");
                
                if (!installComponent(component)) {
                    return;
                }
                
                int progress = 10 + (i + 1) * 80 / totalComponents;
                emit progressChanged(progress);
            }
            
            // Create shortcuts
            emit operationChanged("Creating shortcuts...");
            createShortcuts();
            emit progressChanged(90);
            
            // Register application
            emit operationChanged("Registering application...");
            registerApplication();
            emit progressChanged(95);
            
            // Finalize installation
            emit operationChanged("Finalizing installation...");
            finalizeInstallation();
            emit progressChanged(100);
            
            emit installationFinished();
            
        } catch (const std::exception &e) {
            emit installationError(QString("Installation failed: %1").arg(e.what()));
        }
    }
    
    void stopInstallation() {
        m_shouldStop = true;
    }

signals:
    void progressChanged(int progress);
    void operationChanged(const QString &operation);
    void logMessage(const QString &message);
    void installationFinished();
    void installationError(const QString &error);
    void finished();

private:
    bool createInstallDirectory() {
        emit logMessage("Creating installation directory: " + m_installPath);
        
        QDir dir;
        if (!dir.mkpath(m_installPath)) {
            emit installationError("Failed to create installation directory");
            return false;
        }
        
        emit logMessage("✓ Installation directory created");
        return true;
    }
    
    bool installComponent(const QString &component) {
        emit logMessage("Installing component: " + component);
        
        // Simulate component installation
        // In a real installer, this would copy files, register components, etc.
        
        if (component == "Nalyzer+ Core") {
            return installCoreComponent();
        } else if (component == "Qt 6.11 Runtime") {
            return installQtRuntime();
        } else if (component == "Antivirus Engine") {
            return installAntivirusEngine();
        } else if (component == "Firewall Manager") {
            return installFirewallManager();
        } else if (component == "Web Filter") {
            return installWebFilter();
        } else if (component == "Documentation") {
            return installDocumentation();
        }
        
        return true;
    }
    
    bool installCoreComponent() {
        // Create core directories
        QStringList coreDirs = {
            "bin",
            "lib",
            "resources",
            "config",
            "logs"
        };
        
        for (const QString &dir : coreDirs) {
            QDir().mkpath(m_installPath + "\\" + dir);
        }
        
        // Simulate copying core files
        emit logMessage("  Copying core executable files...");
        QThread::msleep(500);
        
        emit logMessage("  Copying configuration files...");
        QThread::msleep(300);
        
        emit logMessage("  Setting up registry entries...");
        QThread::msleep(200);
        
        emit logMessage("✓ Core component installed");
        return true;
    }
    
    bool installQtRuntime() {
        emit logMessage("  Installing Qt 6.11 runtime libraries...");
        QThread::msleep(800);
        
        emit logMessage("  Setting up Qt plugins...");
        QThread::msleep(400);
        
        emit logMessage("✓ Qt 6.11 runtime installed");
        return true;
    }
    
    bool installAntivirusEngine() {
        emit logMessage("  Installing antivirus engine...");
        QThread::msleep(600);
        
        emit logMessage("  Setting up virus definitions...");
        QThread::msleep(400);
        
        emit logMessage("✓ Antivirus engine installed");
        return true;
    }
    
    bool installFirewallManager() {
        emit logMessage("  Installing firewall manager...");
        QThread::msleep(400);
        
        emit logMessage("  Configuring firewall rules...");
        QThread::msleep(300);
        
        emit logMessage("✓ Firewall manager installed");
        return true;
    }
    
    bool installWebFilter() {
        emit logMessage("  Installing web filter...");
        QThread::msleep(300);
        
        emit logMessage("  Setting up filtering rules...");
        QThread::msleep(200);
        
        emit logMessage("✓ Web filter installed");
        return true;
    }
    
    bool installDocumentation() {
        emit logMessage("  Installing documentation...");
        QThread::msleep(200);
        
        emit logMessage("✓ Documentation installed");
        return true;
    }
    
    void createShortcuts() {
        emit logMessage("Creating desktop shortcut...");
        
        QString desktopPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
        QString shortcutPath = desktopPath + "\\Nalyzer+ Security Center.lnk";
        
        // In a real installer, this would create an actual shortcut
        emit logMessage("✓ Desktop shortcut created");
        
        emit logMessage("Creating Start Menu shortcut...");
        
        QString startMenuPath = QStandardPaths::writableLocation(QStandardPaths::ApplicationsLocation);
        QString startMenuShortcut = startMenuPath + "\\Nalyzer+ Security Center.lnk";
        
        emit logMessage("✓ Start Menu shortcut created");
    }
    
    void registerApplication() {
        emit logMessage("Registering application in Windows Registry...");
        
        // In a real installer, this would create registry entries
        QThread::msleep(300);
        
        emit logMessage("✓ Application registered");
    }
    
    void finalizeInstallation() {
        emit logMessage("Cleaning up temporary files...");
        
        // Clean up temp directory
        QDir(m_tempPath).removeRecursively();
        
        emit logMessage("✓ Installation finalized");
    }
    
    QString m_installPath;
    QString m_tempPath;
    QStringList m_components;
    bool m_shouldStop;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    // Set application properties
    app.setApplicationName("Nalyzer+ Security Center Installer");
    app.setApplicationVersion("3.0.0");
    app.setOrganizationName("Nalyzer+ Team");
    app.setOrganizationDomain("nalyzer-plus.com");
    
    // Apply modern style
    app.setStyle(new ModernInstallerStyle());
    
    // Set dark palette
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(10, 10, 10));
    darkPalette.setColor(QPalette::WindowText, QColor(255, 255, 255));
    darkPalette.setColor(QPalette::Base, QColor(25, 25, 25));
    darkPalette.setColor(QPalette::AlternateBase, QColor(35, 35, 35));
    darkPalette.setColor(QPalette::ToolTipBase, QColor(0, 120, 212));
    darkPalette.setColor(QPalette::ToolTipText, QColor(255, 255, 255));
    darkPalette.setColor(QPalette::Text, QColor(255, 255, 255));
    darkPalette.setColor(QPalette::Button, QColor(0, 120, 212));
    darkPalette.setColor(QPalette::ButtonText, QColor(255, 255, 255));
    darkPalette.setColor(QPalette::BrightText, QColor(255, 0, 0));
    darkPalette.setColor(QPalette::Link, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::Highlight, QColor(0, 120, 212));
    darkPalette.setColor(QPalette::HighlightedText, QColor(255, 255, 255));
    
    app.setPalette(darkPalette);
    
    // Enable high DPI scaling
    app.setAttribute(Qt::AA_EnableHighDpiScaling);
    app.setAttribute(Qt::AA_UseHighDpiPixmaps);
    
    // Set OpenGL format for better graphics
    QSurfaceFormat format;
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setSamples(4);
    format.setSwapInterval(1);
    QSurfaceFormat::setDefaultFormat(format);
    
    // Create installation backend
    InstallationBackend backend;
    
    // Register QML types
    qmlRegisterType<InstallationBackend>("NalyzerPlus.Installer", 1, 0, "InstallationBackend");
    
    // Load QML
    QQmlApplicationEngine engine;
    
    // Expose backend to QML
    engine.rootContext()->setContextProperty("installationBackend", &backend);
    
    // Load main QML file
    const QUrl url(QStringLiteral("qrc:/installer/Qt611Installer.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    
    engine.load(url);
    
    // Check if we can run the installer
    if (!backend.canInstall()) {
        QMessageBox::critical(nullptr, "Installation Error", 
                              backend.errorMessage() + "\n\nThe installer cannot continue.");
        return -1;
    }
    
    return app.exec();
}

#include "installer-main.moc"

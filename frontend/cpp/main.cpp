#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QDir>
#include <QStandardPaths>
#include <QQuickStyle>
#include <QIcon>
#include <QLoggingCategory>

#include "backendbridge.h"
#include "telemetrymodel.h"
#include "processmodel.h"
#include "networkmodel.h"
#include "settingsmanager.h"

Q_LOGGING_CATEGORY(appMain, "nalyzer.main")

int main(int argc, char *argv[])
{
    // Enable high DPI scaling
    QGuiApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QGuiApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    
    QGuiApplication app(argc, argv);
    
    // Set application properties
    app.setApplicationName("Nalyzer+");
    app.setApplicationVersion("3.0.0");
    app.setApplicationDisplayName("Nalyzer+ Security Center");
    app.setOrganizationName("Nalyzer");
    app.setOrganizationDomain("nalyzer.com");
    
    // Set application icon
    app.setWindowIcon(QIcon(":/icons/nalyzer.png"));
    
    // Use modern Qt Quick style
    QQuickStyle::setStyle("Universal");
    
    // Register C++ types for QML
    qmlRegisterType<BackendBridge>("NalyzerPlus.Backend", 1, 0, "BackendBridge");
    qmlRegisterType<TelemetryModel>("NalyzerPlus.Models", 1, 0, "TelemetryModel");
    qmlRegisterType<ProcessModel>("NalyzerPlus.Models", 1, 0, "ProcessModel");
    qmlRegisterType<NetworkModel>("NalyzerPlus.Models", 1, 0, "NetworkModel");
    qmlRegisterType<SettingsManager>("NalyzerPlus.Core", 1, 0, "SettingsManager");
    
    // Create backend bridge
    BackendBridge backendBridge;
    backendBridge.connectToBackend();
    
    // Create models
    TelemetryModel telemetryModel;
    ProcessModel processModel;
    NetworkModel networkModel;
    SettingsManager settingsManager;
    
    // Set up QML engine
    QQmlApplicationEngine engine;
    
    // Expose C++ objects to QML
    engine.rootContext()->setContextProperty("backendBridge", &backendBridge);
    engine.rootContext()->setContextProperty("telemetryModel", &telemetryModel);
    engine.rootContext()->setContextProperty("processModel", &processModel);
    engine.rootContext()->setContextProperty("networkModel", &networkModel);
    engine.rootContext()->setContextProperty("settingsManager", &settingsManager);
    
    // Load main QML file
    const QUrl url(QStringLiteral("qrc:/qml/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl) {
            QCoreApplication::exit(-1);
        }
    }, Qt::QueuedConnection);
    
    engine.load(url);
    
    qCInfo(appMain) << "Nalyzer+ Frontend started successfully";
    
    return app.exec();
}

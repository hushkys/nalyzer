#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QProcess>
#include <QDir>
#include <QDebug>
#include <QTimer>
#include <iostream>

#include "qt611backendbridge.h"
#include "settingsmanager.h"
#include "themehelper.h"
#include "utilshelper.h"

int main(int argc, char *argv[]) {
    std::cerr << "[NALYZER] Starting..." << std::endl;

    QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
    QGuiApplication app(argc, argv);
    app.setOrganizationName("NalyzerPlus");
    app.setApplicationName("Nalyzer+ Security Center");
    app.setApplicationVersion("3.0.0");

    std::cerr << "[NALYZER] App created" << std::endl;

    // Start backend process
    QString appDir = QCoreApplication::applicationDirPath();
    QString backendPath = appDir + "/nalyzer_backend.exe";
    std::cerr << "[NALYZER] Backend path: " << backendPath.toStdString() << std::endl;

    QProcess *backendProcess = new QProcess();
    backendProcess->setWorkingDirectory(appDir);
    if (QFile::exists(backendPath)) {
        std::cerr << "[NALYZER] Starting backend..." << std::endl;
        backendProcess->start(backendPath, {});
        if (!backendProcess->waitForStarted(3000)) {
            std::cerr << "[NALYZER] WARNING: Backend failed to start" << std::endl;
        } else {
            std::cerr << "[NALYZER] Backend started OK" << std::endl;
        }
    } else {
        std::cerr << "[NALYZER] ERROR: Backend not found at: " << backendPath.toStdString() << std::endl;
    }

    Qt611BackendBridge backendBridge;
    SettingsManager settingsManager;
    ThemeHelper theme;
    AppUtils utils;

    std::cerr << "[NALYZER] Objects created" << std::endl;

    QTimer::singleShot(2000, [&backendBridge]() {
        backendBridge.connectToBackend();
    });

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("backendBridge", &backendBridge);
    engine.rootContext()->setContextProperty("settingsManager", &settingsManager);
    engine.rootContext()->setContextProperty("theme", &theme);
    engine.rootContext()->setContextProperty("utils", &utils);

    std::cerr << "[NALYZER] QML engine created, loading..." << std::endl;

    // Capture QML warnings
    QObject::connect(&engine, &QQmlApplicationEngine::warnings, [](const QList<QQmlError> &warnings) {
        for (const auto &w : warnings) {
            std::cerr << "[QML WARNING] " << w.toString().toStdString() << std::endl;
        }
    });

    // Always load from embedded QRC resources (QML is compiled into binary)
    QUrl url(QStringLiteral("qrc:/qml/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl) {
            std::cerr << "[NALYZER] ERROR: QML failed to load!" << std::endl;
            QCoreApplication::exit(-1);
        } else {
            std::cerr << "[NALYZER] QML loaded OK" << std::endl;
        }
    }, Qt::QueuedConnection);

    engine.load(url);

    std::cerr << "[NALYZER] Entering event loop" << std::endl;

    QObject::connect(&app, &QGuiApplication::aboutToQuit, [backendProcess]() {
        if (backendProcess->state() == QProcess::Running) {
            backendProcess->terminate();
            backendProcess->waitForFinished(3000);
            if (backendProcess->state() == QProcess::Running)
                backendProcess->kill();
        }
    });

    return app.exec();
}

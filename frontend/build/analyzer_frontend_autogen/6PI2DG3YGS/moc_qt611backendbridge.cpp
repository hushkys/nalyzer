/****************************************************************************
** Meta object code from reading C++ file 'qt611backendbridge.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../backend/src/qt611backendbridge.h"
#include <QtNetwork/QSslError>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'qt611backendbridge.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN18Qt611BackendBridgeE_t {};
} // unnamed namespace

template <> constexpr inline auto Qt611BackendBridge::qt_create_metaobjectdata<qt_meta_tag_ZN18Qt611BackendBridgeE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "Qt611BackendBridge",
        "connectedChanged",
        "",
        "backendUrlChanged",
        "realTimeUpdatesChanged",
        "systemStatusReceived",
        "QJsonObject",
        "status",
        "telemetryReceived",
        "telemetry",
        "processesReceived",
        "QJsonArray",
        "processes",
        "networkConnectionsReceived",
        "connections",
        "incidentsReceived",
        "incidents",
        "logsReceived",
        "logs",
        "firewallRulesReceived",
        "rules",
        "operationCompleted",
        "operationId",
        "result",
        "operationFailed",
        "error",
        "onPingTimer",
        "onReconnectTimer",
        "onNetworkReplyFinished",
        "QNetworkReply*",
        "reply",
        "setRealTimeUpdates",
        "enabled",
        "connectToBackend",
        "disconnectFromBackend",
        "getSystemStatus",
        "getTelemetry",
        "getProcesses",
        "getNetworkConnections",
        "getIncidents",
        "getLogs",
        "getFirewallRules",
        "killProcess",
        "pid",
        "blockIp",
        "ip",
        "label",
        "blockApplication",
        "appPath",
        "unblockApplication",
        "startAntivirusScan",
        "mode",
        "sendCommand",
        "command",
        "params",
        "requestData",
        "endpoint",
        "connected",
        "backendUrl",
        "realTimeUpdates"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'connectedChanged'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'backendUrlChanged'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'realTimeUpdatesChanged'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'systemStatusReceived'
        QtMocHelpers::SignalData<void(const QJsonObject &)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 6, 7 },
        }}),
        // Signal 'telemetryReceived'
        QtMocHelpers::SignalData<void(const QJsonObject &)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 6, 9 },
        }}),
        // Signal 'processesReceived'
        QtMocHelpers::SignalData<void(const QJsonArray &)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 11, 12 },
        }}),
        // Signal 'networkConnectionsReceived'
        QtMocHelpers::SignalData<void(const QJsonArray &)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 11, 14 },
        }}),
        // Signal 'incidentsReceived'
        QtMocHelpers::SignalData<void(const QJsonArray &)>(15, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 11, 16 },
        }}),
        // Signal 'logsReceived'
        QtMocHelpers::SignalData<void(const QJsonArray &)>(17, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 11, 18 },
        }}),
        // Signal 'firewallRulesReceived'
        QtMocHelpers::SignalData<void(const QJsonArray &)>(19, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 11, 20 },
        }}),
        // Signal 'operationCompleted'
        QtMocHelpers::SignalData<void(const QString &, const QJsonObject &)>(21, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 22 }, { 0x80000000 | 6, 23 },
        }}),
        // Signal 'operationFailed'
        QtMocHelpers::SignalData<void(const QString &, const QString &)>(24, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 22 }, { QMetaType::QString, 25 },
        }}),
        // Slot 'onPingTimer'
        QtMocHelpers::SlotData<void()>(26, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onReconnectTimer'
        QtMocHelpers::SlotData<void()>(27, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onNetworkReplyFinished'
        QtMocHelpers::SlotData<void(QNetworkReply *)>(28, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 29, 30 },
        }}),
        // Method 'setRealTimeUpdates'
        QtMocHelpers::MethodData<void(bool)>(31, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 32 },
        }}),
        // Method 'connectToBackend'
        QtMocHelpers::MethodData<void()>(33, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'disconnectFromBackend'
        QtMocHelpers::MethodData<void()>(34, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'getSystemStatus'
        QtMocHelpers::MethodData<void()>(35, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'getTelemetry'
        QtMocHelpers::MethodData<void()>(36, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'getProcesses'
        QtMocHelpers::MethodData<void()>(37, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'getNetworkConnections'
        QtMocHelpers::MethodData<void()>(38, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'getIncidents'
        QtMocHelpers::MethodData<void()>(39, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'getLogs'
        QtMocHelpers::MethodData<void()>(40, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'getFirewallRules'
        QtMocHelpers::MethodData<void()>(41, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'killProcess'
        QtMocHelpers::MethodData<void(quint32)>(42, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::UInt, 43 },
        }}),
        // Method 'blockIp'
        QtMocHelpers::MethodData<void(const QString &, const QString &)>(44, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 45 }, { QMetaType::QString, 46 },
        }}),
        // Method 'blockIp'
        QtMocHelpers::MethodData<void(const QString &)>(44, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { QMetaType::QString, 45 },
        }}),
        // Method 'blockApplication'
        QtMocHelpers::MethodData<void(const QString &)>(47, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 48 },
        }}),
        // Method 'unblockApplication'
        QtMocHelpers::MethodData<void(const QString &)>(49, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 48 },
        }}),
        // Method 'startAntivirusScan'
        QtMocHelpers::MethodData<void(const QString &)>(50, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 51 },
        }}),
        // Method 'sendCommand'
        QtMocHelpers::MethodData<void(const QString &, const QJsonObject &)>(52, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 53 }, { 0x80000000 | 6, 54 },
        }}),
        // Method 'sendCommand'
        QtMocHelpers::MethodData<void(const QString &)>(52, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { QMetaType::QString, 53 },
        }}),
        // Method 'requestData'
        QtMocHelpers::MethodData<void(const QString &)>(55, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 56 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'connected'
        QtMocHelpers::PropertyData<bool>(57, QMetaType::Bool, QMC::DefaultPropertyFlags, 0),
        // property 'backendUrl'
        QtMocHelpers::PropertyData<QString>(58, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 1),
        // property 'realTimeUpdates'
        QtMocHelpers::PropertyData<bool>(59, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 2),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<Qt611BackendBridge, qt_meta_tag_ZN18Qt611BackendBridgeE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject Qt611BackendBridge::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18Qt611BackendBridgeE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18Qt611BackendBridgeE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN18Qt611BackendBridgeE_t>.metaTypes,
    nullptr
} };

void Qt611BackendBridge::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Qt611BackendBridge *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->connectedChanged(); break;
        case 1: _t->backendUrlChanged(); break;
        case 2: _t->realTimeUpdatesChanged(); break;
        case 3: _t->systemStatusReceived((*reinterpret_cast<std::add_pointer_t<QJsonObject>>(_a[1]))); break;
        case 4: _t->telemetryReceived((*reinterpret_cast<std::add_pointer_t<QJsonObject>>(_a[1]))); break;
        case 5: _t->processesReceived((*reinterpret_cast<std::add_pointer_t<QJsonArray>>(_a[1]))); break;
        case 6: _t->networkConnectionsReceived((*reinterpret_cast<std::add_pointer_t<QJsonArray>>(_a[1]))); break;
        case 7: _t->incidentsReceived((*reinterpret_cast<std::add_pointer_t<QJsonArray>>(_a[1]))); break;
        case 8: _t->logsReceived((*reinterpret_cast<std::add_pointer_t<QJsonArray>>(_a[1]))); break;
        case 9: _t->firewallRulesReceived((*reinterpret_cast<std::add_pointer_t<QJsonArray>>(_a[1]))); break;
        case 10: _t->operationCompleted((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QJsonObject>>(_a[2]))); break;
        case 11: _t->operationFailed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 12: _t->onPingTimer(); break;
        case 13: _t->onReconnectTimer(); break;
        case 14: _t->onNetworkReplyFinished((*reinterpret_cast<std::add_pointer_t<QNetworkReply*>>(_a[1]))); break;
        case 15: _t->setRealTimeUpdates((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 16: _t->connectToBackend(); break;
        case 17: _t->disconnectFromBackend(); break;
        case 18: _t->getSystemStatus(); break;
        case 19: _t->getTelemetry(); break;
        case 20: _t->getProcesses(); break;
        case 21: _t->getNetworkConnections(); break;
        case 22: _t->getIncidents(); break;
        case 23: _t->getLogs(); break;
        case 24: _t->getFirewallRules(); break;
        case 25: _t->killProcess((*reinterpret_cast<std::add_pointer_t<quint32>>(_a[1]))); break;
        case 26: _t->blockIp((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 27: _t->blockIp((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 28: _t->blockApplication((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 29: _t->unblockApplication((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 30: _t->startAntivirusScan((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 31: _t->sendCommand((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QJsonObject>>(_a[2]))); break;
        case 32: _t->sendCommand((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 33: _t->requestData((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 14:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QNetworkReply* >(); break;
            }
            break;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (Qt611BackendBridge::*)()>(_a, &Qt611BackendBridge::connectedChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (Qt611BackendBridge::*)()>(_a, &Qt611BackendBridge::backendUrlChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (Qt611BackendBridge::*)()>(_a, &Qt611BackendBridge::realTimeUpdatesChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (Qt611BackendBridge::*)(const QJsonObject & )>(_a, &Qt611BackendBridge::systemStatusReceived, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (Qt611BackendBridge::*)(const QJsonObject & )>(_a, &Qt611BackendBridge::telemetryReceived, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (Qt611BackendBridge::*)(const QJsonArray & )>(_a, &Qt611BackendBridge::processesReceived, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (Qt611BackendBridge::*)(const QJsonArray & )>(_a, &Qt611BackendBridge::networkConnectionsReceived, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (Qt611BackendBridge::*)(const QJsonArray & )>(_a, &Qt611BackendBridge::incidentsReceived, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (Qt611BackendBridge::*)(const QJsonArray & )>(_a, &Qt611BackendBridge::logsReceived, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (Qt611BackendBridge::*)(const QJsonArray & )>(_a, &Qt611BackendBridge::firewallRulesReceived, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (Qt611BackendBridge::*)(const QString & , const QJsonObject & )>(_a, &Qt611BackendBridge::operationCompleted, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (Qt611BackendBridge::*)(const QString & , const QString & )>(_a, &Qt611BackendBridge::operationFailed, 11))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<bool*>(_v) = _t->connected(); break;
        case 1: *reinterpret_cast<QString*>(_v) = _t->backendUrl(); break;
        case 2: *reinterpret_cast<bool*>(_v) = _t->realTimeUpdates(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 1: _t->setBackendUrl(*reinterpret_cast<QString*>(_v)); break;
        case 2: _t->setRealTimeUpdates(*reinterpret_cast<bool*>(_v)); break;
        default: break;
        }
    }
}

const QMetaObject *Qt611BackendBridge::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Qt611BackendBridge::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18Qt611BackendBridgeE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Qt611BackendBridge::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 34)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 34;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 34)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 34;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}

// SIGNAL 0
void Qt611BackendBridge::connectedChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void Qt611BackendBridge::backendUrlChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void Qt611BackendBridge::realTimeUpdatesChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void Qt611BackendBridge::systemStatusReceived(const QJsonObject & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void Qt611BackendBridge::telemetryReceived(const QJsonObject & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}

// SIGNAL 5
void Qt611BackendBridge::processesReceived(const QJsonArray & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void Qt611BackendBridge::networkConnectionsReceived(const QJsonArray & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void Qt611BackendBridge::incidentsReceived(const QJsonArray & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void Qt611BackendBridge::logsReceived(const QJsonArray & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1);
}

// SIGNAL 9
void Qt611BackendBridge::firewallRulesReceived(const QJsonArray & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1);
}

// SIGNAL 10
void Qt611BackendBridge::operationCompleted(const QString & _t1, const QJsonObject & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1, _t2);
}

// SIGNAL 11
void Qt611BackendBridge::operationFailed(const QString & _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1, _t2);
}
QT_WARNING_POP

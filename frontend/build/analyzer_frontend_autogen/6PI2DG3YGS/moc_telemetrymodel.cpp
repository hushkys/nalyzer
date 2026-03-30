/****************************************************************************
** Meta object code from reading C++ file 'telemetrymodel.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../backend/src/telemetrymodel.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'telemetrymodel.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN14TelemetryModelE_t {};
} // unnamed namespace

template <> constexpr inline auto TelemetryModel::qt_create_metaobjectdata<qt_meta_tag_ZN14TelemetryModelE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "TelemetryModel",
        "currentCpuChanged",
        "",
        "currentRamChanged",
        "diskUsageChanged",
        "processCountChanged",
        "socketCountChanged",
        "systemHealthChanged",
        "systemUptimeChanged",
        "telemetryUpdated",
        "TelemetryData",
        "data",
        "updateTelemetry",
        "QJsonObject",
        "telemetry",
        "clearData",
        "currentCpu",
        "currentRam",
        "diskUsage",
        "processCount",
        "socketCount",
        "isSystemHealthy",
        "systemUptime"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'currentCpuChanged'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'currentRamChanged'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'diskUsageChanged'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'processCountChanged'
        QtMocHelpers::SignalData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'socketCountChanged'
        QtMocHelpers::SignalData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'systemHealthChanged'
        QtMocHelpers::SignalData<void()>(7, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'systemUptimeChanged'
        QtMocHelpers::SignalData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'telemetryUpdated'
        QtMocHelpers::SignalData<void(const TelemetryData &)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 10, 11 },
        }}),
        // Slot 'updateTelemetry'
        QtMocHelpers::SlotData<void(const QJsonObject &)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 13, 14 },
        }}),
        // Slot 'clearData'
        QtMocHelpers::SlotData<void()>(15, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'currentCpu'
        QtMocHelpers::PropertyData<int>(16, QMetaType::Int, QMC::DefaultPropertyFlags, 0),
        // property 'currentRam'
        QtMocHelpers::PropertyData<int>(17, QMetaType::Int, QMC::DefaultPropertyFlags, 1),
        // property 'diskUsage'
        QtMocHelpers::PropertyData<QString>(18, QMetaType::QString, QMC::DefaultPropertyFlags, 2),
        // property 'processCount'
        QtMocHelpers::PropertyData<int>(19, QMetaType::Int, QMC::DefaultPropertyFlags, 3),
        // property 'socketCount'
        QtMocHelpers::PropertyData<int>(20, QMetaType::Int, QMC::DefaultPropertyFlags, 4),
        // property 'isSystemHealthy'
        QtMocHelpers::PropertyData<bool>(21, QMetaType::Bool, QMC::DefaultPropertyFlags, 5),
        // property 'systemUptime'
        QtMocHelpers::PropertyData<qint64>(22, QMetaType::LongLong, QMC::DefaultPropertyFlags, 6),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<TelemetryModel, qt_meta_tag_ZN14TelemetryModelE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject TelemetryModel::staticMetaObject = { {
    QMetaObject::SuperData::link<QAbstractTableModel::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14TelemetryModelE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14TelemetryModelE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN14TelemetryModelE_t>.metaTypes,
    nullptr
} };

void TelemetryModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<TelemetryModel *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->currentCpuChanged(); break;
        case 1: _t->currentRamChanged(); break;
        case 2: _t->diskUsageChanged(); break;
        case 3: _t->processCountChanged(); break;
        case 4: _t->socketCountChanged(); break;
        case 5: _t->systemHealthChanged(); break;
        case 6: _t->systemUptimeChanged(); break;
        case 7: _t->telemetryUpdated((*reinterpret_cast<std::add_pointer_t<TelemetryData>>(_a[1]))); break;
        case 8: _t->updateTelemetry((*reinterpret_cast<std::add_pointer_t<QJsonObject>>(_a[1]))); break;
        case 9: _t->clearData(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (TelemetryModel::*)()>(_a, &TelemetryModel::currentCpuChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (TelemetryModel::*)()>(_a, &TelemetryModel::currentRamChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (TelemetryModel::*)()>(_a, &TelemetryModel::diskUsageChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (TelemetryModel::*)()>(_a, &TelemetryModel::processCountChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (TelemetryModel::*)()>(_a, &TelemetryModel::socketCountChanged, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (TelemetryModel::*)()>(_a, &TelemetryModel::systemHealthChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (TelemetryModel::*)()>(_a, &TelemetryModel::systemUptimeChanged, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (TelemetryModel::*)(const TelemetryData & )>(_a, &TelemetryModel::telemetryUpdated, 7))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<int*>(_v) = _t->currentCpu(); break;
        case 1: *reinterpret_cast<int*>(_v) = _t->currentRam(); break;
        case 2: *reinterpret_cast<QString*>(_v) = _t->diskUsage(); break;
        case 3: *reinterpret_cast<int*>(_v) = _t->processCount(); break;
        case 4: *reinterpret_cast<int*>(_v) = _t->socketCount(); break;
        case 5: *reinterpret_cast<bool*>(_v) = _t->isSystemHealthy(); break;
        case 6: *reinterpret_cast<qint64*>(_v) = _t->systemUptime(); break;
        default: break;
        }
    }
}

const QMetaObject *TelemetryModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *TelemetryModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14TelemetryModelE_t>.strings))
        return static_cast<void*>(this);
    return QAbstractTableModel::qt_metacast(_clname);
}

int TelemetryModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QAbstractTableModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 10;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    }
    return _id;
}

// SIGNAL 0
void TelemetryModel::currentCpuChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void TelemetryModel::currentRamChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void TelemetryModel::diskUsageChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void TelemetryModel::processCountChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void TelemetryModel::socketCountChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void TelemetryModel::systemHealthChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void TelemetryModel::systemUptimeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void TelemetryModel::telemetryUpdated(const TelemetryData & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}
QT_WARNING_POP

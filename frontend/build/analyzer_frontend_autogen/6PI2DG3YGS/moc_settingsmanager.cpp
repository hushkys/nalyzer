/****************************************************************************
** Meta object code from reading C++ file 'settingsmanager.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../backend/src/settingsmanager.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'settingsmanager.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN15SettingsManagerE_t {};
} // unnamed namespace

template <> constexpr inline auto SettingsManager::qt_create_metaobjectdata<qt_meta_tag_ZN15SettingsManagerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "SettingsManager",
        "protectionEnabledChanged",
        "",
        "firewallEnabledChanged",
        "webfilterEnabledChanged",
        "antivirusEnabledChanged",
        "siemEnabledChanged",
        "xdrEnabledChanged",
        "monitoringEnabledChanged",
        "dynfwEnabledChanged",
        "autoBlockThreatsChanged",
        "xdrAutoRemediateChanged",
        "themeChanged",
        "accentColorChanged",
        "logRetentionDaysChanged",
        "logVerbosityChanged",
        "telemetryIntervalSecChanged",
        "fontSizeChanged",
        "animationSpeedChanged",
        "soundEnabledChanged",
        "startMinimizedChanged",
        "minimizeToTrayChanged",
        "showNotificationsChanged",
        "settingsUpdated",
        "loadSettings",
        "saveSettings",
        "resetToDefaults",
        "exportSettings",
        "filePath",
        "importSettings",
        "applySettingsFromJson",
        "QJsonObject",
        "settings",
        "protectionEnabled",
        "firewallEnabled",
        "webfilterEnabled",
        "antivirusEnabled",
        "siemEnabled",
        "xdrEnabled",
        "monitoringEnabled",
        "dynfwEnabled",
        "autoBlockThreats",
        "xdrAutoRemediate",
        "theme",
        "accentColor",
        "logRetentionDays",
        "logVerbosity",
        "telemetryIntervalSec",
        "fontSize",
        "animationSpeed",
        "soundEnabled",
        "startMinimized",
        "minimizeToTray",
        "showNotifications"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'protectionEnabledChanged'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'firewallEnabledChanged'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'webfilterEnabledChanged'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'antivirusEnabledChanged'
        QtMocHelpers::SignalData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'siemEnabledChanged'
        QtMocHelpers::SignalData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'xdrEnabledChanged'
        QtMocHelpers::SignalData<void()>(7, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'monitoringEnabledChanged'
        QtMocHelpers::SignalData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'dynfwEnabledChanged'
        QtMocHelpers::SignalData<void()>(9, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'autoBlockThreatsChanged'
        QtMocHelpers::SignalData<void()>(10, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'xdrAutoRemediateChanged'
        QtMocHelpers::SignalData<void()>(11, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'themeChanged'
        QtMocHelpers::SignalData<void()>(12, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'accentColorChanged'
        QtMocHelpers::SignalData<void()>(13, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'logRetentionDaysChanged'
        QtMocHelpers::SignalData<void()>(14, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'logVerbosityChanged'
        QtMocHelpers::SignalData<void()>(15, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'telemetryIntervalSecChanged'
        QtMocHelpers::SignalData<void()>(16, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'fontSizeChanged'
        QtMocHelpers::SignalData<void()>(17, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'animationSpeedChanged'
        QtMocHelpers::SignalData<void()>(18, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'soundEnabledChanged'
        QtMocHelpers::SignalData<void()>(19, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'startMinimizedChanged'
        QtMocHelpers::SignalData<void()>(20, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'minimizeToTrayChanged'
        QtMocHelpers::SignalData<void()>(21, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'showNotificationsChanged'
        QtMocHelpers::SignalData<void()>(22, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'settingsUpdated'
        QtMocHelpers::SignalData<void()>(23, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'loadSettings'
        QtMocHelpers::SlotData<void()>(24, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'saveSettings'
        QtMocHelpers::SlotData<void()>(25, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'resetToDefaults'
        QtMocHelpers::SlotData<void()>(26, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'exportSettings'
        QtMocHelpers::SlotData<void(const QString &)>(27, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 28 },
        }}),
        // Slot 'importSettings'
        QtMocHelpers::SlotData<void(const QString &)>(29, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 28 },
        }}),
        // Slot 'applySettingsFromJson'
        QtMocHelpers::SlotData<void(const QJsonObject &)>(30, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 31, 32 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'protectionEnabled'
        QtMocHelpers::PropertyData<bool>(33, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'firewallEnabled'
        QtMocHelpers::PropertyData<bool>(34, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 1),
        // property 'webfilterEnabled'
        QtMocHelpers::PropertyData<bool>(35, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 2),
        // property 'antivirusEnabled'
        QtMocHelpers::PropertyData<bool>(36, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 3),
        // property 'siemEnabled'
        QtMocHelpers::PropertyData<bool>(37, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 4),
        // property 'xdrEnabled'
        QtMocHelpers::PropertyData<bool>(38, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 5),
        // property 'monitoringEnabled'
        QtMocHelpers::PropertyData<bool>(39, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 6),
        // property 'dynfwEnabled'
        QtMocHelpers::PropertyData<bool>(40, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 7),
        // property 'autoBlockThreats'
        QtMocHelpers::PropertyData<bool>(41, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 8),
        // property 'xdrAutoRemediate'
        QtMocHelpers::PropertyData<bool>(42, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 9),
        // property 'theme'
        QtMocHelpers::PropertyData<QString>(43, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 10),
        // property 'accentColor'
        QtMocHelpers::PropertyData<QString>(44, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 11),
        // property 'logRetentionDays'
        QtMocHelpers::PropertyData<int>(45, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 12),
        // property 'logVerbosity'
        QtMocHelpers::PropertyData<QString>(46, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 13),
        // property 'telemetryIntervalSec'
        QtMocHelpers::PropertyData<int>(47, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 14),
        // property 'fontSize'
        QtMocHelpers::PropertyData<QString>(48, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 15),
        // property 'animationSpeed'
        QtMocHelpers::PropertyData<QString>(49, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 16),
        // property 'soundEnabled'
        QtMocHelpers::PropertyData<bool>(50, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 17),
        // property 'startMinimized'
        QtMocHelpers::PropertyData<bool>(51, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 18),
        // property 'minimizeToTray'
        QtMocHelpers::PropertyData<bool>(52, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 19),
        // property 'showNotifications'
        QtMocHelpers::PropertyData<bool>(53, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 20),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<SettingsManager, qt_meta_tag_ZN15SettingsManagerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject SettingsManager::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15SettingsManagerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15SettingsManagerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN15SettingsManagerE_t>.metaTypes,
    nullptr
} };

void SettingsManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<SettingsManager *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->protectionEnabledChanged(); break;
        case 1: _t->firewallEnabledChanged(); break;
        case 2: _t->webfilterEnabledChanged(); break;
        case 3: _t->antivirusEnabledChanged(); break;
        case 4: _t->siemEnabledChanged(); break;
        case 5: _t->xdrEnabledChanged(); break;
        case 6: _t->monitoringEnabledChanged(); break;
        case 7: _t->dynfwEnabledChanged(); break;
        case 8: _t->autoBlockThreatsChanged(); break;
        case 9: _t->xdrAutoRemediateChanged(); break;
        case 10: _t->themeChanged(); break;
        case 11: _t->accentColorChanged(); break;
        case 12: _t->logRetentionDaysChanged(); break;
        case 13: _t->logVerbosityChanged(); break;
        case 14: _t->telemetryIntervalSecChanged(); break;
        case 15: _t->fontSizeChanged(); break;
        case 16: _t->animationSpeedChanged(); break;
        case 17: _t->soundEnabledChanged(); break;
        case 18: _t->startMinimizedChanged(); break;
        case 19: _t->minimizeToTrayChanged(); break;
        case 20: _t->showNotificationsChanged(); break;
        case 21: _t->settingsUpdated(); break;
        case 22: _t->loadSettings(); break;
        case 23: _t->saveSettings(); break;
        case 24: _t->resetToDefaults(); break;
        case 25: _t->exportSettings((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 26: _t->importSettings((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 27: _t->applySettingsFromJson((*reinterpret_cast<std::add_pointer_t<QJsonObject>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::protectionEnabledChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::firewallEnabledChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::webfilterEnabledChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::antivirusEnabledChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::siemEnabledChanged, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::xdrEnabledChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::monitoringEnabledChanged, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::dynfwEnabledChanged, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::autoBlockThreatsChanged, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::xdrAutoRemediateChanged, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::themeChanged, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::accentColorChanged, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::logRetentionDaysChanged, 12))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::logVerbosityChanged, 13))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::telemetryIntervalSecChanged, 14))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::fontSizeChanged, 15))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::animationSpeedChanged, 16))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::soundEnabledChanged, 17))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::startMinimizedChanged, 18))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::minimizeToTrayChanged, 19))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::showNotificationsChanged, 20))
            return;
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::settingsUpdated, 21))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<bool*>(_v) = _t->protectionEnabled(); break;
        case 1: *reinterpret_cast<bool*>(_v) = _t->firewallEnabled(); break;
        case 2: *reinterpret_cast<bool*>(_v) = _t->webfilterEnabled(); break;
        case 3: *reinterpret_cast<bool*>(_v) = _t->antivirusEnabled(); break;
        case 4: *reinterpret_cast<bool*>(_v) = _t->siemEnabled(); break;
        case 5: *reinterpret_cast<bool*>(_v) = _t->xdrEnabled(); break;
        case 6: *reinterpret_cast<bool*>(_v) = _t->monitoringEnabled(); break;
        case 7: *reinterpret_cast<bool*>(_v) = _t->dynfwEnabled(); break;
        case 8: *reinterpret_cast<bool*>(_v) = _t->autoBlockThreats(); break;
        case 9: *reinterpret_cast<bool*>(_v) = _t->xdrAutoRemediate(); break;
        case 10: *reinterpret_cast<QString*>(_v) = _t->theme(); break;
        case 11: *reinterpret_cast<QString*>(_v) = _t->accentColor(); break;
        case 12: *reinterpret_cast<int*>(_v) = _t->logRetentionDays(); break;
        case 13: *reinterpret_cast<QString*>(_v) = _t->logVerbosity(); break;
        case 14: *reinterpret_cast<int*>(_v) = _t->telemetryIntervalSec(); break;
        case 15: *reinterpret_cast<QString*>(_v) = _t->fontSize(); break;
        case 16: *reinterpret_cast<QString*>(_v) = _t->animationSpeed(); break;
        case 17: *reinterpret_cast<bool*>(_v) = _t->soundEnabled(); break;
        case 18: *reinterpret_cast<bool*>(_v) = _t->startMinimized(); break;
        case 19: *reinterpret_cast<bool*>(_v) = _t->minimizeToTray(); break;
        case 20: *reinterpret_cast<bool*>(_v) = _t->showNotifications(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setProtectionEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 1: _t->setFirewallEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 2: _t->setWebfilterEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 3: _t->setAntivirusEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 4: _t->setSiemEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 5: _t->setXdrEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 6: _t->setMonitoringEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 7: _t->setDynfwEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 8: _t->setAutoBlockThreats(*reinterpret_cast<bool*>(_v)); break;
        case 9: _t->setXdrAutoRemediate(*reinterpret_cast<bool*>(_v)); break;
        case 10: _t->setTheme(*reinterpret_cast<QString*>(_v)); break;
        case 11: _t->setAccentColor(*reinterpret_cast<QString*>(_v)); break;
        case 12: _t->setLogRetentionDays(*reinterpret_cast<int*>(_v)); break;
        case 13: _t->setLogVerbosity(*reinterpret_cast<QString*>(_v)); break;
        case 14: _t->setTelemetryIntervalSec(*reinterpret_cast<int*>(_v)); break;
        case 15: _t->setFontSize(*reinterpret_cast<QString*>(_v)); break;
        case 16: _t->setAnimationSpeed(*reinterpret_cast<QString*>(_v)); break;
        case 17: _t->setSoundEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 18: _t->setStartMinimized(*reinterpret_cast<bool*>(_v)); break;
        case 19: _t->setMinimizeToTray(*reinterpret_cast<bool*>(_v)); break;
        case 20: _t->setShowNotifications(*reinterpret_cast<bool*>(_v)); break;
        default: break;
        }
    }
}

const QMetaObject *SettingsManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *SettingsManager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15SettingsManagerE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int SettingsManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 28)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 28;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 28)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 28;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 21;
    }
    return _id;
}

// SIGNAL 0
void SettingsManager::protectionEnabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void SettingsManager::firewallEnabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void SettingsManager::webfilterEnabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void SettingsManager::antivirusEnabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void SettingsManager::siemEnabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void SettingsManager::xdrEnabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void SettingsManager::monitoringEnabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void SettingsManager::dynfwEnabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void SettingsManager::autoBlockThreatsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void SettingsManager::xdrAutoRemediateChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 9, nullptr);
}

// SIGNAL 10
void SettingsManager::themeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 10, nullptr);
}

// SIGNAL 11
void SettingsManager::accentColorChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 11, nullptr);
}

// SIGNAL 12
void SettingsManager::logRetentionDaysChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 12, nullptr);
}

// SIGNAL 13
void SettingsManager::logVerbosityChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 13, nullptr);
}

// SIGNAL 14
void SettingsManager::telemetryIntervalSecChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 14, nullptr);
}

// SIGNAL 15
void SettingsManager::fontSizeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 15, nullptr);
}

// SIGNAL 16
void SettingsManager::animationSpeedChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 16, nullptr);
}

// SIGNAL 17
void SettingsManager::soundEnabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 17, nullptr);
}

// SIGNAL 18
void SettingsManager::startMinimizedChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 18, nullptr);
}

// SIGNAL 19
void SettingsManager::minimizeToTrayChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 19, nullptr);
}

// SIGNAL 20
void SettingsManager::showNotificationsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 20, nullptr);
}

// SIGNAL 21
void SettingsManager::settingsUpdated()
{
    QMetaObject::activate(this, &staticMetaObject, 21, nullptr);
}
QT_WARNING_POP

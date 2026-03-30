/****************************************************************************
** Meta object code from reading C++ file 'utils.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../backend/src/utils.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'utils.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN5UtilsE_t {};
} // unnamed namespace

template <> constexpr inline auto Utils::qt_create_metaobjectdata<qt_meta_tag_ZN5UtilsE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "Utils",
        "formatBytes",
        "",
        "bytes",
        "formatDuration",
        "seconds",
        "formatPercentage",
        "value",
        "decimals",
        "formatTimestamp",
        "timestamp",
        "format",
        "formatFileSize",
        "getStatusColor",
        "status",
        "getSeverityColor",
        "severity",
        "getCpuColor",
        "cpuUsage",
        "getRamColor",
        "ramUsage",
        "getDiskColor",
        "diskUsage",
        "isValidIpAddress",
        "ip",
        "isValidDomain",
        "domain",
        "isValidPort",
        "port",
        "getOperatingSystem",
        "getSystemArchitecture",
        "isAdministrator",
        "mergeJsonObjects",
        "QJsonObject",
        "obj1",
        "obj2",
        "filterJsonArray",
        "QJsonArray",
        "array",
        "key",
        "QVariant",
        "getJsonValue",
        "obj",
        "defaultValue",
        "getAnimationDuration",
        "speed",
        "getEasingCurve",
        "type",
        "getCurrentTheme",
        "isDarkTheme",
        "getContrastColor",
        "backgroundColor",
        "hashString",
        "input",
        "isSecureConnection",
        "url",
        "generateSecureToken"
    };

    QtMocHelpers::UintData qt_methods {
        // Method 'formatBytes'
        QtMocHelpers::MethodData<QString(qint64)>(1, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::LongLong, 3 },
        }}),
        // Method 'formatDuration'
        QtMocHelpers::MethodData<QString(qint64)>(4, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::LongLong, 5 },
        }}),
        // Method 'formatPercentage'
        QtMocHelpers::MethodData<QString(double, int)>(6, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::Double, 7 }, { QMetaType::Int, 8 },
        }}),
        // Method 'formatPercentage'
        QtMocHelpers::MethodData<QString(double)>(6, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::QString, {{
            { QMetaType::Double, 7 },
        }}),
        // Method 'formatTimestamp'
        QtMocHelpers::MethodData<QString(const QDateTime &, const QString &)>(9, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::QDateTime, 10 }, { QMetaType::QString, 11 },
        }}),
        // Method 'formatTimestamp'
        QtMocHelpers::MethodData<QString(const QDateTime &)>(9, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::QString, {{
            { QMetaType::QDateTime, 10 },
        }}),
        // Method 'formatFileSize'
        QtMocHelpers::MethodData<QString(qint64)>(12, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::LongLong, 3 },
        }}),
        // Method 'getStatusColor'
        QtMocHelpers::MethodData<QString(const QString &)>(13, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::QString, 14 },
        }}),
        // Method 'getSeverityColor'
        QtMocHelpers::MethodData<QString(const QString &)>(15, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::QString, 16 },
        }}),
        // Method 'getCpuColor'
        QtMocHelpers::MethodData<QString(double)>(17, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::Double, 18 },
        }}),
        // Method 'getRamColor'
        QtMocHelpers::MethodData<QString(double)>(19, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::Double, 20 },
        }}),
        // Method 'getDiskColor'
        QtMocHelpers::MethodData<QString(double)>(21, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::Double, 22 },
        }}),
        // Method 'isValidIpAddress'
        QtMocHelpers::MethodData<bool(const QString &)>(23, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 24 },
        }}),
        // Method 'isValidDomain'
        QtMocHelpers::MethodData<bool(const QString &)>(25, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 26 },
        }}),
        // Method 'isValidPort'
        QtMocHelpers::MethodData<bool(int)>(27, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 28 },
        }}),
        // Method 'getOperatingSystem'
        QtMocHelpers::MethodData<QString()>(29, 2, QMC::AccessPublic, QMetaType::QString),
        // Method 'getSystemArchitecture'
        QtMocHelpers::MethodData<QString()>(30, 2, QMC::AccessPublic, QMetaType::QString),
        // Method 'isAdministrator'
        QtMocHelpers::MethodData<bool()>(31, 2, QMC::AccessPublic, QMetaType::Bool),
        // Method 'mergeJsonObjects'
        QtMocHelpers::MethodData<QJsonObject(const QJsonObject &, const QJsonObject &)>(32, 2, QMC::AccessPublic, 0x80000000 | 33, {{
            { 0x80000000 | 33, 34 }, { 0x80000000 | 33, 35 },
        }}),
        // Method 'filterJsonArray'
        QtMocHelpers::MethodData<QJsonArray(const QJsonArray &, const QString &, const QVariant &)>(36, 2, QMC::AccessPublic, 0x80000000 | 37, {{
            { 0x80000000 | 37, 38 }, { QMetaType::QString, 39 }, { 0x80000000 | 40, 7 },
        }}),
        // Method 'getJsonValue'
        QtMocHelpers::MethodData<QVariant(const QJsonObject &, const QString &, const QVariant &)>(41, 2, QMC::AccessPublic, 0x80000000 | 40, {{
            { 0x80000000 | 33, 42 }, { QMetaType::QString, 39 }, { 0x80000000 | 40, 43 },
        }}),
        // Method 'getJsonValue'
        QtMocHelpers::MethodData<QVariant(const QJsonObject &, const QString &)>(41, 2, QMC::AccessPublic | QMC::MethodCloned, 0x80000000 | 40, {{
            { 0x80000000 | 33, 42 }, { QMetaType::QString, 39 },
        }}),
        // Method 'getAnimationDuration'
        QtMocHelpers::MethodData<int(const QString &)>(44, 2, QMC::AccessPublic, QMetaType::Int, {{
            { QMetaType::QString, 45 },
        }}),
        // Method 'getEasingCurve'
        QtMocHelpers::MethodData<qreal(const QString &)>(46, 2, QMC::AccessPublic, QMetaType::QReal, {{
            { QMetaType::QString, 47 },
        }}),
        // Method 'getCurrentTheme'
        QtMocHelpers::MethodData<QString()>(48, 2, QMC::AccessPublic, QMetaType::QString),
        // Method 'isDarkTheme'
        QtMocHelpers::MethodData<bool()>(49, 2, QMC::AccessPublic, QMetaType::Bool),
        // Method 'getContrastColor'
        QtMocHelpers::MethodData<QString(const QString &)>(50, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::QString, 51 },
        }}),
        // Method 'hashString'
        QtMocHelpers::MethodData<QString(const QString &)>(52, 2, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::QString, 53 },
        }}),
        // Method 'isSecureConnection'
        QtMocHelpers::MethodData<bool(const QString &)>(54, 2, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 55 },
        }}),
        // Method 'generateSecureToken'
        QtMocHelpers::MethodData<QString()>(56, 2, QMC::AccessPublic, QMetaType::QString),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<Utils, qt_meta_tag_ZN5UtilsE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject Utils::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN5UtilsE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN5UtilsE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN5UtilsE_t>.metaTypes,
    nullptr
} };

void Utils::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Utils *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: { QString _r = _t->formatBytes((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 1: { QString _r = _t->formatDuration((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 2: { QString _r = _t->formatPercentage((*reinterpret_cast<std::add_pointer_t<double>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 3: { QString _r = _t->formatPercentage((*reinterpret_cast<std::add_pointer_t<double>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 4: { QString _r = _t->formatTimestamp((*reinterpret_cast<std::add_pointer_t<QDateTime>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 5: { QString _r = _t->formatTimestamp((*reinterpret_cast<std::add_pointer_t<QDateTime>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 6: { QString _r = _t->formatFileSize((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 7: { QString _r = _t->getStatusColor((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 8: { QString _r = _t->getSeverityColor((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 9: { QString _r = _t->getCpuColor((*reinterpret_cast<std::add_pointer_t<double>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 10: { QString _r = _t->getRamColor((*reinterpret_cast<std::add_pointer_t<double>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 11: { QString _r = _t->getDiskColor((*reinterpret_cast<std::add_pointer_t<double>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 12: { bool _r = _t->isValidIpAddress((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 13: { bool _r = _t->isValidDomain((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 14: { bool _r = _t->isValidPort((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 15: { QString _r = _t->getOperatingSystem();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 16: { QString _r = _t->getSystemArchitecture();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 17: { bool _r = _t->isAdministrator();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 18: { QJsonObject _r = _t->mergeJsonObjects((*reinterpret_cast<std::add_pointer_t<QJsonObject>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QJsonObject>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QJsonObject*>(_a[0]) = std::move(_r); }  break;
        case 19: { QJsonArray _r = _t->filterJsonArray((*reinterpret_cast<std::add_pointer_t<QJsonArray>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QVariant>>(_a[3])));
            if (_a[0]) *reinterpret_cast<QJsonArray*>(_a[0]) = std::move(_r); }  break;
        case 20: { QVariant _r = _t->getJsonValue((*reinterpret_cast<std::add_pointer_t<QJsonObject>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QVariant>>(_a[3])));
            if (_a[0]) *reinterpret_cast<QVariant*>(_a[0]) = std::move(_r); }  break;
        case 21: { QVariant _r = _t->getJsonValue((*reinterpret_cast<std::add_pointer_t<QJsonObject>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QVariant*>(_a[0]) = std::move(_r); }  break;
        case 22: { int _r = _t->getAnimationDuration((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 23: { qreal _r = _t->getEasingCurve((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<qreal*>(_a[0]) = std::move(_r); }  break;
        case 24: { QString _r = _t->getCurrentTheme();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 25: { bool _r = _t->isDarkTheme();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 26: { QString _r = _t->getContrastColor((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 27: { QString _r = _t->hashString((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 28: { bool _r = _t->isSecureConnection((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 29: { QString _r = _t->generateSecureToken();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
}

const QMetaObject *Utils::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Utils::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN5UtilsE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Utils::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 30)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 30;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 30)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 30;
    }
    return _id;
}
QT_WARNING_POP

#ifndef THEMEHELPER_H
#define THEMEHELPER_H

#include <QObject>
#include <QString>

class ThemeHelper : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString textPrimary READ textPrimary CONSTANT)
    Q_PROPERTY(QString textSecondary READ textSecondary CONSTANT)
    Q_PROPERTY(QString accent READ accent CONSTANT)
    Q_PROPERTY(QString bg READ bg CONSTANT)
    Q_PROPERTY(QString card READ card CONSTANT)
    Q_PROPERTY(QString border READ border CONSTANT)
    Q_PROPERTY(QString success READ success CONSTANT)
    Q_PROPERTY(QString error READ error CONSTANT)
    Q_PROPERTY(QString warning READ warning CONSTANT)
    Q_PROPERTY(QString fontFamily READ fontFamily CONSTANT)
public:
    explicit ThemeHelper(QObject *parent = nullptr) : QObject(parent) {}
    QString textPrimary() const { return "#FFFFFF"; }
    QString textSecondary() const { return "#A0A0A0"; }
    QString accent() const { return "#0078D4"; }
    QString bg() const { return "#1a1a1a"; }
    QString card() const { return "#252525"; }
    QString border() const { return "#333333"; }
    QString success() const { return "#34D399"; }
    QString error() const { return "#EF4444"; }
    QString warning() const { return "#F59E0B"; }
    QString fontFamily() const { return "Segoe UI"; }
};

#endif

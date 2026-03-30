#ifndef GLASSBUTTON_H
#define GLASSBUTTON_H

#include <QObject>
#include <QQmlParserStatus>

class GlassButton : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)
    Q_PROPERTY(QString icon READ icon WRITE setIcon NOTIFY iconChanged)
    Q_PROPERTY(bool highlighted READ highlighted WRITE setHighlighted NOTIFY highlightedChanged)
    Q_PROPERTY(QString accent READ accent WRITE setAccent NOTIFY accentChanged)
    Q_PROPERTY(bool flat READ flat WRITE setFlat NOTIFY flatChanged)
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)

public:
    explicit GlassButton(QObject *parent = nullptr);

    // Property getters
    QString text() const { return m_text; }
    QString icon() const { return m_icon; }
    bool highlighted() const { return m_highlighted; }
    QString accent() const { return m_accent; }
    bool flat() const { return m_flat; }
    bool enabled() const { return m_enabled; }

    // Property setters
    void setText(const QString &text);
    void setIcon(const QString &icon);
    void setHighlighted(bool highlighted);
    void setAccent(const QString &accent);
    void setFlat(bool flat);
    void setEnabled(bool enabled);

signals:
    void textChanged();
    void iconChanged();
    void highlightedChanged();
    void accentChanged();
    void flatChanged();
    void enabledChanged();
    void clicked();

public slots:

private:
    QString m_text;
    QString m_icon;
    bool m_highlighted;
    QString m_accent;
    bool m_flat;
    bool m_enabled;
};

#endif // GLASSBUTTON_H

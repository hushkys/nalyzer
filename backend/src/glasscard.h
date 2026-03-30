#ifndef GLASSCARD_H
#define GLASSCARD_H

#include <QObject>
#include <QQmlParserStatus>

class GlassCard : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString text READ text WRITE setText NOTIFY textChanged)
    Q_PROPERTY(QString icon READ icon WRITE setIcon NOTIFY iconChanged)
    Q_PROPERTY(QString title READ title WRITE setTitle NOTIFY titleChanged)
    Q_PROPERTY(bool highlighted READ highlighted WRITE setHighlighted NOTIFY highlightedChanged)
    Q_PROPERTY(QString accentColor READ accentColor WRITE setAccentColor NOTIFY accentColorChanged)
    Q_PROPERTY(qreal blurAmount READ blurAmount WRITE setBlurAmount NOTIFY blurAmountChanged)
    Q_PROPERTY(qreal opacity READ opacity WRITE setOpacity NOTIFY opacityChanged)
    Q_PROPERTY(int borderRadius READ borderRadius WRITE setBorderRadius NOTIFY borderRadiusChanged)

public:
    explicit GlassCard(QObject *parent = nullptr);

    // Property getters
    QString text() const { return m_text; }
    QString icon() const { return m_icon; }
    QString title() const { return m_title; }
    bool highlighted() const { return m_highlighted; }
    QString accentColor() const { return m_accentColor; }
    qreal blurAmount() const { return m_blurAmount; }
    qreal opacity() const { return m_opacity; }
    int borderRadius() const { return m_borderRadius; }

    // Property setters
    void setText(const QString &text);
    void setIcon(const QString &icon);
    void setTitle(const QString &title);
    void setHighlighted(bool highlighted);
    void setAccentColor(const QString &color);
    void setBlurAmount(qreal amount);
    void setOpacity(qreal opacity);
    void setBorderRadius(int radius);

signals:
    void textChanged();
    void iconChanged();
    void titleChanged();
    void highlightedChanged();
    void accentColorChanged();
    void blurAmountChanged();
    void opacityChanged();
    void borderRadiusChanged();

private:
    QString m_text;
    QString m_icon;
    QString m_title;
    bool m_highlighted;
    QString m_accentColor;
    qreal m_blurAmount;
    qreal m_opacity;
    int m_borderRadius;
};

#endif // GLASSCARD_H

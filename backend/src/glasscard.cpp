#include "glasscard.h"

GlassCard::GlassCard(QObject *parent)
    : QObject(parent)
    , m_highlighted(false)
    , m_accentColor("#0078D4")
    , m_blurAmount(20.0)
    , m_opacity(0.1)
    , m_borderRadius(12)
{
}

void GlassCard::setText(const QString &text)
{
    if (m_text != text) {
        m_text = text;
        emit textChanged();
    }
}

void GlassCard::setIcon(const QString &icon)
{
    if (m_icon != icon) {
        m_icon = icon;
        emit iconChanged();
    }
}

void GlassCard::setTitle(const QString &title)
{
    if (m_title != title) {
        m_title = title;
        emit titleChanged();
    }
}

void GlassCard::setHighlighted(bool highlighted)
{
    if (m_highlighted != highlighted) {
        m_highlighted = highlighted;
        emit highlightedChanged();
    }
}

void GlassCard::setAccentColor(const QString &color)
{
    if (m_accentColor != color) {
        m_accentColor = color;
        emit accentColorChanged();
    }
}

void GlassCard::setBlurAmount(qreal amount)
{
    if (m_blurAmount != amount) {
        m_blurAmount = amount;
        emit blurAmountChanged();
    }
}

void GlassCard::setOpacity(qreal opacity)
{
    if (m_opacity != opacity) {
        m_opacity = opacity;
        emit opacityChanged();
    }
}

void GlassCard::setBorderRadius(int radius)
{
    if (m_borderRadius != radius) {
        m_borderRadius = radius;
        emit borderRadiusChanged();
    }
}

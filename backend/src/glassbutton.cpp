#include "glassbutton.h"

GlassButton::GlassButton(QObject *parent)
    : QObject(parent)
    , m_highlighted(false)
    , m_accent("#0078D4")
    , m_flat(false)
    , m_enabled(true)
{
}

void GlassButton::setText(const QString &text)
{
    if (m_text != text) {
        m_text = text;
        emit textChanged();
    }
}

void GlassButton::setIcon(const QString &icon)
{
    if (m_icon != icon) {
        m_icon = icon;
        emit iconChanged();
    }
}

void GlassButton::setHighlighted(bool highlighted)
{
    if (m_highlighted != highlighted) {
        m_highlighted = highlighted;
        emit highlightedChanged();
    }
}

void GlassButton::setAccent(const QString &accent)
{
    if (m_accent != accent) {
        m_accent = accent;
        emit accentChanged();
    }
}

void GlassButton::setFlat(bool flat)
{
    if (m_flat != flat) {
        m_flat = flat;
        emit flatChanged();
    }
}

void GlassButton::setEnabled(bool enabled)
{
    if (m_enabled != enabled) {
        m_enabled = enabled;
        emit enabledChanged();
    }
}

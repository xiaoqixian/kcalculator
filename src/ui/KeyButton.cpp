#include "KeyButton.h"

namespace kcalc {

KeyButton::KeyButton(const QString& text, InputAction action, QWidget* parent)
    : QPushButton(text, parent)
    , m_action(action)
{
    setMinimumSize(56, 48);
    setCursor(Qt::PointingHandCursor);
}

InputAction KeyButton::action() const
{
    return m_action;
}

void KeyButton::applyTheme(const ThemeConfig& theme, const QString& category)
{
    m_theme = theme;
    m_category = category;
    updateStyle(category, QStringLiteral("normal"));
}

void KeyButton::updateStyle(const QString& category, const QString& state)
{
    QColor bg;
    QColor text;

    if (state == QStringLiteral("pressed")) {
        bg = m_theme.buttonPressed;
        text = m_theme.buttonText;
    } else if (state == QStringLiteral("hover")) {
        bg = m_theme.buttonHover;
        text = m_theme.buttonText;
    } else {
        if (category == QStringLiteral("number")) {
            bg = m_theme.numberButtonBg;
            text = m_theme.numberButtonText;
        } else if (category == QStringLiteral("operator")) {
            bg = m_theme.operatorButtonBg;
            text = m_theme.operatorButtonText;
        } else if (category == QStringLiteral("equals")) {
            bg = m_theme.equalsButtonBg;
            text = m_theme.equalsButtonText;
        } else if (category == QStringLiteral("function")) {
            bg = m_theme.functionButtonBg;
            text = m_theme.functionButtonText;
        } else if (category == QStringLiteral("memory")) {
            bg = m_theme.memoryButtonBg;
            text = m_theme.memoryButtonText;
        } else if (category == QStringLiteral("clear")) {
            bg = m_theme.clearButtonBg;
            text = m_theme.clearButtonText;
        } else {
            bg = m_theme.buttonBackground;
            text = m_theme.buttonText;
        }
    }

    QString style = QString(
        "QPushButton {"
        "  background-color: %1;"
        "  color: %2;"
        "  border: none;"
        "  border-radius: %3px;"
        "  font-family: '%4';"
        "  font-size: %5pt;"
        "  min-width: 56px;"
        "  min-height: 48px;"
        "}"
    ).arg(bg.name(), text.name())
     .arg(m_theme.borderRadius)
     .arg(m_theme.fontFamily)
     .arg(m_theme.buttonFontSize);

    setStyleSheet(style);
}

void KeyButton::enterEvent(QEvent* event)
{
    Q_UNUSED(event);
    updateStyle(m_category, QStringLiteral("hover"));
}

void KeyButton::leaveEvent(QEvent* event)
{
    Q_UNUSED(event);
    updateStyle(m_category, QStringLiteral("normal"));
}

void KeyButton::mousePressEvent(QMouseEvent* event)
{
    Q_UNUSED(event);
    updateStyle(m_category, QStringLiteral("pressed"));
    QPushButton::mousePressEvent(event);
}

void KeyButton::mouseReleaseEvent(QMouseEvent* event)
{
    Q_UNUSED(event);
    updateStyle(m_category, QStringLiteral("normal"));
    QPushButton::mouseReleaseEvent(event);
}

} // namespace kcalc

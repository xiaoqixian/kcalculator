#include "calculator_button.h"

CalculatorButton::CalculatorButton(const QString &text, ButtonType type, QWidget *parent)
    : QPushButton(text, parent)
    , m_type(type)
{
    setupStyle();
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMinimumSize(48, 36);
    setCursor(Qt::PointingHandCursor);
}

void CalculatorButton::setButtonType(ButtonType type)
{
    m_type = type;
    setupStyle();
}

CalculatorButton::ButtonType CalculatorButton::buttonType() const
{
    return m_type;
}

void CalculatorButton::setupStyle()
{
    QString bgColor = buttonColor();
    QString hoverColor = buttonHoverColor();
    QString pressedColor = buttonPressedColor();
    QString textColor = buttonTextColor();

    QString style;
    if (m_type == Memory) {
        // Memory buttons: borderless, panel background, matching hover
        style = QString(R"(
            QPushButton {
                background-color: %1;
                color: %4;
                border: none;
                border-radius: 4px;
                font-size: 11px;
                font-weight: 400;
                padding: 1px;
                margin: 1px;
            }
            QPushButton:hover {
                background-color: %2;
            }
            QPushButton:pressed {
                background-color: %3;
            }
        )").arg(bgColor, hoverColor, pressedColor, textColor);
    } else {
        style = QString(R"(
            QPushButton {
                background-color: %1;
                color: %4;
                border: 1px solid #d0d0d0;
                border-radius: 4px;
                font-size: 16px;
                font-weight: 400;
                padding: 4px;
                margin: 1px;
            }
            QPushButton:hover {
                background-color: %2;
                border: 1px solid #b0b0b0;
            }
            QPushButton:pressed {
                background-color: %3;
            }
        )").arg(bgColor, hoverColor, pressedColor, textColor);
    }

    // Adjust font size for different button types
    if (m_type == Function) {
        style.replace("font-size: 16px", "font-size: 15px");
    } else if (m_type == Clear) {
        style.replace("font-size: 16px", "font-size: 15px");
    } else if (m_type == Operator) {
        style.replace("font-size: 16px", "font-size: 20px");
    } else if (m_type == Equals) {
        style.replace("font-size: 16px", "font-size: 20px");
    }

    setStyleSheet(style);
}

QString CalculatorButton::buttonColor() const
{
    switch (m_type) {
    case Number:
    case Zero:
        return "#ffffff";       // White for numbers
    case Operator:
        return "#ffffff";       // White for operators
    case Equals:
        return "#0067c0";       // Blue for equals (Windows 11 accent)
    case Function:
        return "#f0f0f0";       // Light gray for functions
    case Clear:
        return "#f0f0f0";       // Light gray for clear buttons
    case Memory:
        return "#f0f0f0";       // Light gray for memory buttons
    default:
        return "#ffffff";
    }
}

QString CalculatorButton::buttonHoverColor() const
{
    switch (m_type) {
    case Number:
    case Zero:
        return "#e5e5e5";
    case Operator:
        return "#e5e5e5";
    case Equals:
        return "#0058a0";
    case Function:
        return "#e0e0e0";
    case Clear:
        return "#e0e0e0";
    case Memory:
        return "#e0e0e0";
    default:
        return "#e5e5e5";
    }
}

QString CalculatorButton::buttonPressedColor() const
{
    switch (m_type) {
    case Number:
    case Zero:
        return "#d5d5d5";
    case Operator:
        return "#d5d5d5";
    case Equals:
        return "#004a80";
    case Function:
        return "#d0d0d0";
    case Clear:
        return "#d0d0d0";
    case Memory:
        return "#d0d0d0";
    default:
        return "#d5d5d5";
    }
}

QString CalculatorButton::buttonTextColor() const
{
    switch (m_type) {
    case Equals:
        return "#ffffff";       // White text on blue equals button
    default:
        return "#1a1a1a";       // Dark text on light buttons
    }
}


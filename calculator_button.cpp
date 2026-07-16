// Date:   Thu Jul 16 21:32:44 2026
// Mail:   lunar_ubuntu@qq.com
// Author: https://github.com/xiaoqixian
#include "calculator_button.h"

CalculatorButton::CalculatorButton(const QString &text, ButtonType type, QWidget *parent)
    : QPushButton(text, parent)
    , m_type(type)
{
    setupStyle();
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMinimumSize(64, 48);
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

    QString style = QString(R"(
        QPushButton {
            background-color: %1;
            color: #ffffff;
            border: none;
            border-radius: 4px;
            font-size: 18px;
            font-weight: 400;
            padding: 8px;
            margin: 3px;
        }
        QPushButton:hover {
            background-color: %2;
        }
        QPushButton:pressed {
            background-color: %3;
        }
    )").arg(bgColor, hoverColor, pressedColor);

    // Adjust font size for different button types
    if (m_type == Function || m_type == Memory) {
        style.replace("font-size: 18px", "font-size: 14px");
    } else if (m_type == Clear) {
        style.replace("font-size: 18px", "font-size: 15px");
    } else if (m_type == Operator) {
        style.replace("font-size: 18px", "font-size: 20px");
    } else if (m_type == Equals) {
        style.replace("font-size: 18px", "font-size: 22px");
    }

    setStyleSheet(style);
}

QString CalculatorButton::buttonColor() const
{
    switch (m_type) {
    case Number:
    case Zero:
        return "#323234";       // Dark gray for numbers
    case Operator:
        return "#323234";       // Dark gray for operators
    case Equals:
        return "#005a9e";       // Blue for equals
    case Function:
        return "#252526";       // Darker for functions
    case Clear:
        return "#252526";       // Darker for clear buttons
    case Memory:
        return "#1e1e1e";       // Darkest for memory buttons
    default:
        return "#323234";
    }
}

QString CalculatorButton::buttonHoverColor() const
{
    switch (m_type) {
    case Number:
    case Zero:
        return "#4a4a4d";
    case Operator:
        return "#4a4a4d";
    case Equals:
        return "#004578";
    case Function:
        return "#3a3a3d";
    case Clear:
        return "#3a3a3d";
    case Memory:
        return "#3a3a3d";
    default:
        return "#4a4a4d";
    }
}

QString CalculatorButton::buttonPressedColor() const
{
    switch (m_type) {
    case Number:
    case Zero:
        return "#2b2b2d";
    case Operator:
        return "#2b2b2d";
    case Equals:
        return "#003b6e";
    case Function:
        return "#1e1e1e";
    case Clear:
        return "#1e1e1e";
    case Memory:
        return "#1e1e1e";
    default:
        return "#2b2b2d";
    }
}



#include "CalculatorKeypad.h"

namespace kcalc {

CalculatorKeypad::CalculatorKeypad(QWidget* parent)
    : QWidget(parent)
{
    m_layout = new QGridLayout(this);
    m_layout->setContentsMargins(4, 4, 4, 4);
    m_layout->setSpacing(2);

    createButtons();
}

void CalculatorKeypad::createButtons()
{
    // Structure: { text, action, row, col, colSpan }
    struct ButtonDef {
        QString text;
        InputAction action;
        int row;
        int col;
    };

    const ButtonDef definitions[] = {
        // Row 0: Memory
        { QStringLiteral("MC"),  InputAction::MemoryClear,    0, 0 },
        { QStringLiteral("MR"),  InputAction::MemoryRecall,   0, 1 },
        { QStringLiteral("M+"),  InputAction::MemoryAdd,      0, 2 },
        { QStringLiteral("M-"),  InputAction::MemorySubtract, 0, 3 },
        { QStringLiteral("MS"),  InputAction::MemoryStore,    0, 4 },

        // Row 1: Clear / Entry / Backspace / Parens
        { QStringLiteral("C"),   InputAction::Clear,          1, 0 },
        { QStringLiteral("CE"),  InputAction::ClearEntry,     1, 1 },
        { QStringLiteral("⌫"),   InputAction::Backspace,      1, 2 },
        { QStringLiteral("("),   InputAction::LeftParen,      1, 3 },
        { QStringLiteral(")"),   InputAction::RightParen,     1, 4 },

        // Row 2: 7 8 9 ÷ x²
        { QStringLiteral("7"),   InputAction::Digit7,         2, 0 },
        { QStringLiteral("8"),   InputAction::Digit8,         2, 1 },
        { QStringLiteral("9"),   InputAction::Digit9,         2, 2 },
        { QStringLiteral("÷"),   InputAction::Divide,         2, 3 },
        { QStringLiteral("x²"),  InputAction::Square,         2, 4 },

        // Row 3: 4 5 6 × √
        { QStringLiteral("4"),   InputAction::Digit4,         3, 0 },
        { QStringLiteral("5"),   InputAction::Digit5,         3, 1 },
        { QStringLiteral("6"),   InputAction::Digit6,         3, 2 },
        { QStringLiteral("×"),   InputAction::Multiply,       3, 3 },
        { QStringLiteral("√"),   InputAction::SquareRoot,     3, 4 },

        // Row 4: 1 2 3 - 1/x
        { QStringLiteral("1"),   InputAction::Digit1,         4, 0 },
        { QStringLiteral("2"),   InputAction::Digit2,         4, 1 },
        { QStringLiteral("3"),   InputAction::Digit3,         4, 2 },
        { QStringLiteral("-"),   InputAction::Subtract,       4, 3 },
        { QStringLiteral("1/x"), InputAction::Reciprocal,     4, 4 },

        // Row 5: 0 . % + =
        { QStringLiteral("0"),   InputAction::Digit0,         5, 0 },
        { QStringLiteral("."),   InputAction::Decimal,        5, 1 },
        { QStringLiteral("%"),   InputAction::Percent,        5, 2 },
        { QStringLiteral("+"),   InputAction::Add,            5, 3 },
        { QStringLiteral("="),   InputAction::Equals,         5, 4 },
    };

    for (const auto& def : definitions) {
        KeyButton* btn = new KeyButton(def.text, def.action, this);
        m_layout->addWidget(btn, def.row, def.col);
        connect(btn, &QPushButton::clicked, this, &CalculatorKeypad::onButtonClicked);
        m_buttons.append(btn);
    }

    // Set equal stretch for all columns
    for (int c = 0; c < 5; ++c) {
        m_layout->setColumnStretch(c, 1);
    }
}

void CalculatorKeypad::onButtonClicked()
{
    KeyButton* btn = qobject_cast<KeyButton*>(sender());
    if (btn) {
        emit actionTriggered(static_cast<int>(btn->action()));
    }
}

void CalculatorKeypad::applyTheme(const ThemeConfig& theme)
{
    for (KeyButton* btn : m_buttons) {
        btn->applyTheme(theme, categoryForAction(btn->action()));
    }
}

QString CalculatorKeypad::categoryForAction(InputAction action) const
{
    switch (action) {
    case InputAction::Digit0:
    case InputAction::Digit1:
    case InputAction::Digit2:
    case InputAction::Digit3:
    case InputAction::Digit4:
    case InputAction::Digit5:
    case InputAction::Digit6:
    case InputAction::Digit7:
    case InputAction::Digit8:
    case InputAction::Digit9:
    case InputAction::Decimal:
        return QStringLiteral("number");

    case InputAction::Add:
    case InputAction::Subtract:
    case InputAction::Multiply:
    case InputAction::Divide:
        return QStringLiteral("operator");

    case InputAction::Equals:
        return QStringLiteral("equals");

    case InputAction::Square:
    case InputAction::SquareRoot:
    case InputAction::Reciprocal:
    case InputAction::Percent:
    case InputAction::Negate:
        return QStringLiteral("function");

    case InputAction::MemoryStore:
    case InputAction::MemoryRecall:
    case InputAction::MemoryAdd:
    case InputAction::MemorySubtract:
    case InputAction::MemoryClear:
        return QStringLiteral("memory");

    case InputAction::Clear:
    case InputAction::ClearEntry:
    case InputAction::Backspace:
        return QStringLiteral("clear");

    default:
        return QStringLiteral("number");
    }
}

} // namespace kcalc

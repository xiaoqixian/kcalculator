#pragma once

#include <QString>

namespace kcalc {

enum class InputAction {
    // 数字
    Digit0,
    Digit1,
    Digit2,
    Digit3,
    Digit4,
    Digit5,
    Digit6,
    Digit7,
    Digit8,
    Digit9,

    // 运算符
    Add,
    Subtract,
    Multiply,
    Divide,

    // 小数点 / 括号
    Decimal,
    LeftParen,
    RightParen,

    // 控制
    Equals,
    Clear,
    ClearEntry,
    Backspace,

    // 一元运算
    Square,
    SquareRoot,
    Reciprocal,
    Percent,
    Negate,

    // 内存
    MemoryStore,
    MemoryRecall,
    MemoryAdd,
    MemorySubtract,
    MemoryClear,
};

inline QString actionToText(InputAction action) {
    switch (action) {
    case InputAction::Digit0:       return QStringLiteral("0");
    case InputAction::Digit1:       return QStringLiteral("1");
    case InputAction::Digit2:       return QStringLiteral("2");
    case InputAction::Digit3:       return QStringLiteral("3");
    case InputAction::Digit4:       return QStringLiteral("4");
    case InputAction::Digit5:       return QStringLiteral("5");
    case InputAction::Digit6:       return QStringLiteral("6");
    case InputAction::Digit7:       return QStringLiteral("7");
    case InputAction::Digit8:       return QStringLiteral("8");
    case InputAction::Digit9:       return QStringLiteral("9");
    case InputAction::Add:          return QStringLiteral("+");
    case InputAction::Subtract:     return QStringLiteral("-");
    case InputAction::Multiply:     return QStringLiteral("×");
    case InputAction::Divide:       return QStringLiteral("÷");
    case InputAction::Decimal:      return QStringLiteral(".");
    case InputAction::LeftParen:    return QStringLiteral("(");
    case InputAction::RightParen:   return QStringLiteral(")");
    case InputAction::Equals:       return QStringLiteral("=");
    case InputAction::Clear:        return QStringLiteral("C");
    case InputAction::ClearEntry:   return QStringLiteral("CE");
    case InputAction::Backspace:    return QStringLiteral("⌫");
    case InputAction::Square:       return QStringLiteral("x²");
    case InputAction::SquareRoot:   return QStringLiteral("√");
    case InputAction::Reciprocal:   return QStringLiteral("1/x");
    case InputAction::Percent:      return QStringLiteral("%");
    case InputAction::Negate:       return QStringLiteral("±");
    case InputAction::MemoryStore:  return QStringLiteral("MS");
    case InputAction::MemoryRecall: return QStringLiteral("MR");
    case InputAction::MemoryAdd:    return QStringLiteral("M+");
    case InputAction::MemorySubtract: return QStringLiteral("M-");
    case InputAction::MemoryClear:  return QStringLiteral("MC");
    }
    return QString();
}

inline bool isDigit(InputAction action) {
    return action >= InputAction::Digit0 && action <= InputAction::Digit9;
}

} // namespace kcalc

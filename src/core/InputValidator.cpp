#include "InputValidator.h"

#include "../common/Constants.h"

namespace kcalc {

CalcError InputValidator::validate(InputAction action, const InputContext& context) {
    // Backspace / Clear / Equals 总是合法
    if (action == InputAction::Backspace || action == InputAction::Clear ||
        action == InputAction::ClearEntry || action == InputAction::Equals) {
        return CalcError::ok();
    }

    const QString& operand = context.currentOperand;
    const QString& expr = context.fullExpression;

    // 总输入长度检查
    if (expr.length() + operand.length() >= kMaxInputLength) {
        return CalcError(ErrorCode::InputTooLong,
                         QStringLiteral("输入过长，最大长度为 %1").arg(kMaxInputLength));
    }

    // 数字: 检查 currentOperand 长度，不允许前导零后跟非零数字
    if (isDigit(action)) {
        int digit = static_cast<int>(action) - static_cast<int>(InputAction::Digit0);
        if (operand.length() >= kMaxInputLength) {
            return CalcError(ErrorCode::InputTooLong,
                             QStringLiteral("数字过长，最大长度为 %1").arg(kMaxInputLength));
        }
        // 前导零检查: 如果 currentOperand 是 "0" 且不含小数点，新的非零数字不允许
        if (operand == QStringLiteral("0") && digit != 0) {
            return CalcError(ErrorCode::InvalidCharacter,
                             QStringLiteral("不允许前导零后跟非零数字"));
        }
        return CalcError::ok();
    }

    // 运算符: 检查不允许连续运算符（fullExpression 末尾是运算符且 currentOperand 为空）
    if (action == InputAction::Add || action == InputAction::Subtract ||
        action == InputAction::Multiply || action == InputAction::Divide) {
        if (!expr.isEmpty() && operand.isEmpty()) {
            QChar last = expr.at(expr.length() - 1);
            if (last == QLatin1Char('+') || last == QLatin1Char('-') ||
                last == QChar(0x00D7) || last == QChar(0x00F7)) {
                return CalcError(ErrorCode::ConsecutiveOperators,
                                 QStringLiteral("不允许连续输入运算符"));
            }
        }
        return CalcError::ok();
    }

    // 小数点: 检查 currentOperand 中是否已经有小数点
    if (action == InputAction::Decimal) {
        if (operand.contains(QLatin1Char('.'))) {
            return CalcError(ErrorCode::ConsecutiveDots,
                             QStringLiteral("小数部分已包含小数点"));
        }
        return CalcError::ok();
    }

    // 左括号: 允许在表达式开头、运算符后、左括号后
    if (action == InputAction::LeftParen) {
        if (expr.isEmpty() || operand.isEmpty()) {
            if (!expr.isEmpty()) {
                QChar last = expr.at(expr.length() - 1);
                // 允许在左括号后
                if (last == QLatin1Char('('))
                    return CalcError::ok();
            }
            // 允许在表达式开头或运算符后
            return CalcError::ok();
        }
        // currentOperand 不为空时不允许直接跟 "("
        return CalcError(ErrorCode::InvalidCharacter,
                         QStringLiteral("数字后不能直接跟左括号"));
    }

    // 右括号: 检查 parenDepth > 0
    if (action == InputAction::RightParen) {
        if (context.parenDepth <= 0) {
            return CalcError(ErrorCode::UnmatchedParenthesis,
                             QStringLiteral("括号不匹配"));
        }
        return CalcError::ok();
    }

    // 一元运算 / 内存操作 — 不作额外输入校验（由 Engine 处理）
    return CalcError::ok();
}

} // namespace kcalc

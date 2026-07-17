#include "ExpressionEvaluator.h"

#include <cmath>
#include <QStack>

#include "../common/ErrorCode.h"

namespace kcalc {

QPair<double, CalcError> ExpressionEvaluator::evaluate(const QVector<Token>& rpnTokens)
{
    QStack<double> stack;

    for (const Token& tok : rpnTokens) {
        switch (tok.type) {
        case TokenType::Number: {
            bool ok = false;
            double val = tok.value.toDouble(&ok);
            if (!ok) {
                return {0.0, CalcError(ErrorCode::ParseError,
                    QStringLiteral("无效数字: ") + tok.value, tok.position)};
            }
            stack.push(val);
            break;
        }

        case TokenType::Operator: {
            if (stack.size() < 2) {
                return {0.0, CalcError(ErrorCode::ParseError,
                    QStringLiteral("表达式错误: 缺少操作数"), tok.position)};
            }
            double b = stack.pop();
            double a = stack.pop();
            auto opResult = applyOperator(tok, a, b);
            if (opResult.second.isError()) {
                return {0.0, opResult.second};
            }
            stack.push(opResult.first);
            break;
        }

        case TokenType::UnaryOp: {
            if (stack.isEmpty()) {
                return {0.0, CalcError(ErrorCode::ParseError,
                    QStringLiteral("表达式错误: 缺少操作数"), tok.position)};
            }
            double a = stack.pop();
            auto unaryResult = applyUnaryOp(tok, a);
            if (unaryResult.second.isError()) {
                return {0.0, unaryResult.second};
            }
            stack.push(unaryResult.first);
            break;
        }

        default:
            return {0.0, CalcError(ErrorCode::ParseError,
                QStringLiteral("表达式错误: 意外的 Token"), tok.position)};
        }
    }

    if (stack.isEmpty()) {
        return {0.0, CalcError::ok()};
    }

    if (stack.size() != 1) {
        return {0.0, CalcError(ErrorCode::ParseError,
            QStringLiteral("表达式错误: 多余的操作数"), -1)};
    }

    return {stack.top(), CalcError::ok()};
}

QPair<double, CalcError> ExpressionEvaluator::applyOperator(const Token& op, double a, double b)
{
    if (op.value == QStringLiteral("+")) {
        return {a + b, CalcError::ok()};
    }
    if (op.value == QStringLiteral("-")) {
        return {a - b, CalcError::ok()};
    }
    if (op.value == QStringLiteral("*")) {
        return {a * b, CalcError::ok()};
    }
    if (op.value == QStringLiteral("/")) {
        if (b == 0.0) {
            return {0.0, CalcError(ErrorCode::DivisionByZero,
                QString::fromUtf8("除数不能为零"), op.position)};
        }
        return {a / b, CalcError::ok()};
    }
    return {0.0, CalcError(ErrorCode::UnknownOperator,
        QStringLiteral("未知运算符: ") + op.value, op.position)};
}

QPair<double, CalcError> ExpressionEvaluator::applyUnaryOp(const Token& op, double a)
{
    if (op.value == QStringLiteral("sqrt")) {
        if (a < 0.0) {
            return {0.0, CalcError(ErrorCode::NegativeSquareRoot,
                QStringLiteral("不能对负数开平方根"), op.position)};
        }
        return {std::sqrt(a), CalcError::ok()};
    }
    if (op.value == QStringLiteral("sqr")) {
        return {a * a, CalcError::ok()};
    }
    if (op.value == QStringLiteral("neg")) {
        return {-a, CalcError::ok()};
    }
    if (op.value == QStringLiteral("1/x")) {
        if (a == 0.0) {
            return {0.0, CalcError(ErrorCode::ReciprocalOfZero,
                QStringLiteral("不能对零取倒数"), op.position)};
        }
        return {1.0 / a, CalcError::ok()};
    }
    if (op.value == QStringLiteral("%")) {
        return {a / 100.0, CalcError::ok()};
    }
    return {0.0, CalcError(ErrorCode::UnknownOperator,
        QStringLiteral("未知一元运算符: ") + op.value, op.position)};
}

} // namespace kcalc

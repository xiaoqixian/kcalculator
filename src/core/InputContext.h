#pragma once

#include <QString>

namespace kcalc {

struct InputContext {
    QString fullExpression;     // 完整表达式，如 "12+3*"
    QString currentOperand;     // 当前正在输入的数字，如 "3"
    double lastResult = 0.0;    // 上次计算结果
    bool justEvaluated = false; // 刚求值完，下次输入决定覆盖还是续算
    int parenDepth = 0;         // 括号嵌套深度

    void reset() {
        fullExpression.clear();
        currentOperand.clear();
        lastResult = 0.0;
        justEvaluated = false;
        parenDepth = 0;
    }

    QString displayExpression() const {
        return fullExpression + currentOperand;
    }

    QString displayResult() const {
        if (!justEvaluated)
            return QString();
        // 去掉末尾多余的 0
        QString str = QString::number(lastResult, 'g', 15);
        return str;
    }

    bool isEmpty() const {
        return fullExpression.isEmpty() && currentOperand.isEmpty() && lastResult == 0.0;
    }
};

} // namespace kcalc

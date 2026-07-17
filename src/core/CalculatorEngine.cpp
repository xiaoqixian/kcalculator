#include "CalculatorEngine.h"

#include <QtMath>
#include <cmath>

#include "../common/CalcError.h"
#include "../common/Constants.h"
#include "../common/ErrorCode.h"
#include "../history/HistoryManager.h"
#include "../memory/MemoryManager.h"
#include "../parser/ExpressionEvaluator.h"
#include "../parser/ExpressionParser.h"
#include "InputValidator.h"

namespace kcalc {

CalculatorEngine::CalculatorEngine(QObject* parent)
    : QObject(parent) {}

CalculatorEngine::~CalculatorEngine() = default;

void CalculatorEngine::setValidator(InputValidator* v) { m_validator = v; }
void CalculatorEngine::setParser(ExpressionParser* p) { m_parser = p; }
void CalculatorEngine::setEvaluator(ExpressionEvaluator* e) { m_evaluator = e; }
void CalculatorEngine::setMemory(MemoryManager* m) { m_memory = m; }
void CalculatorEngine::setHistory(HistoryManager* h) { m_history = h; }

// ============================================================================
// 公共槽：接收 InputAction 枚举值（int 传递跨模块）
// ============================================================================
void CalculatorEngine::onActionTriggered(int actionEnum) {
    InputAction action = static_cast<InputAction>(actionEnum);

    // 校验
    if (m_validator) {
        CalcError err = m_validator->validate(action, m_context);
        if (err.isError()) {
            emit errorOccurred(err.message());
            return;
        }
    }

    // 分发
    if (isDigit(action)) {
        processDigit(static_cast<int>(action) - static_cast<int>(InputAction::Digit0));
    } else {
        switch (action) {
        case InputAction::Add:
            processOperator(QStringLiteral("+"), QStringLiteral("+"));
            break;
        case InputAction::Subtract:
            processOperator(QStringLiteral("-"), QStringLiteral("-"));
            break;
        case InputAction::Multiply:
            processOperator(QStringLiteral("*"), QStringLiteral("×"));
            break;
        case InputAction::Divide:
            processOperator(QStringLiteral("/"), QStringLiteral("÷"));
            break;
        case InputAction::Decimal:
            processDecimal();
            break;
        case InputAction::LeftParen:
            processLeftParen();
            break;
        case InputAction::RightParen:
            processRightParen();
            break;
        case InputAction::Equals:
            processEquals();
            break;
        case InputAction::Clear:
            processClear();
            break;
        case InputAction::ClearEntry:
            processClearEntry();
            break;
        case InputAction::Backspace:
            processBackspace();
            break;
        case InputAction::Square:
            processUnary(QStringLiteral("x²"),
                         [](double x) { return x * x; });
            break;
        case InputAction::SquareRoot:
            processUnary(QStringLiteral("√"),
                         [](double x) -> double {
                             return std::sqrt(x);
                         });
            break;
        case InputAction::Reciprocal:
            processUnary(QStringLiteral("1/x"),
                         [](double x) -> double {
                             return 1.0 / x;
                         });
            break;
        case InputAction::Percent:
            processUnary(QStringLiteral("%"),
                         [](double x) { return x / 100.0; });
            break;
        case InputAction::Negate:
            processUnary(QStringLiteral("±"),
                         [](double x) { return -x; });
            break;
        case InputAction::MemoryStore:
        case InputAction::MemoryRecall:
        case InputAction::MemoryAdd:
        case InputAction::MemorySubtract:
        case InputAction::MemoryClear:
            processMemory(action);
            break;
        default:
            break;
        }
    }
}

// ============================================================================
// 内部处理方法
// ============================================================================

void CalculatorEngine::processDigit(int digit) {
    if (m_context.justEvaluated) {
        // 刚求值完，清空表达式从数字开始
        m_context.reset();
    }
    m_context.currentOperand += QChar('0' + digit);
    emitExpressionAndContext();
}

void CalculatorEngine::processOperator(const QString& opStr, const QString& opDisplay) {
    if (m_context.justEvaluated) {
        // 从上次结果开始续算
        QString lastResultStr = QString::number(m_context.lastResult, 'g', 15);
        m_context.fullExpression = lastResultStr;
        m_context.currentOperand.clear();
        m_context.justEvaluated = false;
        m_context.parenDepth = 0;
    }

    if (!m_context.currentOperand.isEmpty()) {
        // 先把当前操作数拼到表达式
        m_context.fullExpression += m_context.currentOperand;
        m_context.currentOperand.clear();
    }

    // 追加运算符显示字符到表达式
    m_context.fullExpression += opDisplay;
    emitExpressionAndContext();
}

void CalculatorEngine::processDecimal() {
    if (m_context.justEvaluated) {
        m_context.reset();
    }
    if (m_context.currentOperand.isEmpty()) {
        m_context.currentOperand = QStringLiteral("0.");
    } else {
        m_context.currentOperand += QLatin1Char('.');
    }
    emitExpressionAndContext();
}

void CalculatorEngine::processLeftParen() {
    if (m_context.justEvaluated) {
        m_context.reset();
    }

    if (!m_context.currentOperand.isEmpty()) {
        m_context.fullExpression += m_context.currentOperand;
        m_context.currentOperand.clear();
    }

    m_context.fullExpression += QLatin1Char('(');
    m_context.parenDepth++;
    emitExpressionAndContext();
}

void CalculatorEngine::processRightParen() {
    if (!m_context.currentOperand.isEmpty()) {
        m_context.fullExpression += m_context.currentOperand;
        m_context.currentOperand.clear();
    }

    m_context.fullExpression += QLatin1Char(')');
    m_context.parenDepth--;
    emitExpressionAndContext();
}

void CalculatorEngine::processEquals() {
    // 如果 fullExpression 末尾是运算符且 currentOperand 为空：去掉末尾运算符
    if (!m_context.fullExpression.isEmpty() && m_context.currentOperand.isEmpty()) {
        QChar last = m_context.fullExpression.at(m_context.fullExpression.length() - 1);
        if (last == QLatin1Char('+') || last == QLatin1Char('-') ||
            last == QChar(0x00D7) || last == QChar(0x00F7)) {
            m_context.fullExpression.chop(1);
        }
    }

    // 如果有 currentOperand，拼接到 fullExpression
    if (!m_context.currentOperand.isEmpty()) {
        m_context.fullExpression += m_context.currentOperand;
        m_context.currentOperand.clear();
    }

    // 构建最终表达式字符串，将显示运算符转换回解析器运算符
    QString expression = m_context.fullExpression;
    expression.replace(QStringLiteral("×"), QStringLiteral("*"));
    expression.replace(QStringLiteral("÷"), QStringLiteral("/"));
    if (expression.isEmpty()) {
        emit errorOccurred(QStringLiteral("表达式为空"));
        return;
    }

    // 调用 parser
    if (!m_parser) {
        emit errorOccurred(QStringLiteral("解析器未初始化"));
        return;
    }
    auto parseResult = m_parser->parseWithError(expression);
    if (parseResult.second.isError()) {
        emit errorOccurred(parseResult.second.message());
        return;
    }

    // 调用 evaluator
    if (!m_evaluator) {
        emit errorOccurred(QStringLiteral("求值器未初始化"));
        return;
    }
    auto evalResult = m_evaluator->evaluate(parseResult.first);
    if (evalResult.second.isError()) {
        emit errorOccurred(evalResult.second.message());
        return;
    }

    double result = evalResult.first;
    QString resultStr = QString::number(result, 'g', 15);

    // 记录到历史
    if (m_history) {
        m_history->addEntry(expression, resultStr);
    }

    // 更新上下文
    m_context.lastResult = result;
    m_context.justEvaluated = true;
    m_context.fullExpression.clear();
    m_context.currentOperand.clear();
    m_context.parenDepth = 0;

    emit resultChanged(resultStr);
    emit contextChanged();
}

void CalculatorEngine::processClear() {
    m_context.reset();
    emit expressionChanged(QString());
    emit resultChanged(QStringLiteral("0"));
    emit contextChanged();
}

void CalculatorEngine::processClearEntry() {
    m_context.currentOperand.clear();
    emitExpressionAndContext();
}

void CalculatorEngine::processBackspace() {
    // 如果刚求值完：相当于 Clear
    if (m_context.justEvaluated) {
        processClear();
        return;
    }

    // 如果 currentOperand 不为空：删最后一个字符
    if (!m_context.currentOperand.isEmpty()) {
        m_context.currentOperand.chop(1);
        emitExpressionAndContext();
        return;
    }

    // 如果 currentOperand 为空且 fullExpression 不为空：删 fullExpression 最后一个字符
    if (!m_context.fullExpression.isEmpty()) {
        QChar removed = m_context.fullExpression.at(m_context.fullExpression.length() - 1);
        m_context.fullExpression.chop(1);
        // 如果删除的是括号，更新 parenDepth
        if (removed == QLatin1Char('(')) {
            m_context.parenDepth--;
        } else if (removed == QLatin1Char(')')) {
            m_context.parenDepth++;
        }
        emitExpressionAndContext();
        return;
    }

    // 都为空，设显示为 "0"
    emit expressionChanged(QStringLiteral("0"));
    emit contextChanged();
}

void CalculatorEngine::processUnary(const QString& funcName,
                                    std::function<double(double)> func) {
    // 获取操作数
    double operand;
    if (!m_context.currentOperand.isEmpty()) {
        bool ok = false;
        operand = m_context.currentOperand.toDouble(&ok);
        if (!ok) {
            emit errorOccurred(QStringLiteral("无效的数字: %1").arg(m_context.currentOperand));
            return;
        }
    } else if (m_context.justEvaluated) {
        operand = m_context.lastResult;
    } else {
        // 尝试从 fullExpression 末尾获取最近操作数（针对百分比等场景）
        emit errorOccurred(QStringLiteral("无可用的操作数"));
        return;
    }

    // 执行一元运算
    double result = func(operand);

    // 错误检查
    if (funcName == QStringLiteral("1/x") && operand == 0.0) {
        emit errorOccurred(QStringLiteral("0 不能取倒数"));
        return;
    }
    if (funcName == QStringLiteral("√") && operand < 0.0) {
        emit errorOccurred(QStringLiteral("不能对负数开平方"));
        return;
    }

    if (std::isinf(result) || std::isnan(result)) {
        emit errorOccurred(QStringLiteral("数值溢出"));
        return;
    }

    // 更新上下文：将结果转为当前操作数
    QString resultStr = QString::number(result, 'g', 15);
    if (!m_context.currentOperand.isEmpty()) {
        // 直接在数字上运算：替换 currentOperand
        m_context.currentOperand = resultStr;
    } else if (m_context.justEvaluated) {
        // 对上回结果运算
        m_context.lastResult = result;
        emit resultChanged(resultStr);
        emit contextChanged();
        return;
    }

    emitExpressionAndContext();
}

void CalculatorEngine::processMemory(InputAction action) {
    if (!m_memory) {
        emit errorOccurred(QStringLiteral("内存管理器未初始化"));
        return;
    }

    switch (action) {
    case InputAction::MemoryStore: {
        // 取当前显示的值存入内存
        double value = 0.0;
        if (!m_context.currentOperand.isEmpty()) {
            value = m_context.currentOperand.toDouble();
        } else if (m_context.justEvaluated) {
            value = m_context.lastResult;
        }
        m_memory->store(value);
        emit memoryStateChanged(m_memory->hasValue());
        break;
    }
    case InputAction::MemoryRecall: {
        auto recallResult = m_memory->recallWithError();
        if (recallResult.second.isError()) {
            emit errorOccurred(recallResult.second.message());
            return;
        }
        if (m_context.justEvaluated) {
            m_context.reset();
        }
        m_context.currentOperand = QString::number(recallResult.first, 'g', 15);
        emitExpressionAndContext();
        break;
    }
    case InputAction::MemoryAdd: {
        double value = 0.0;
        if (!m_context.currentOperand.isEmpty()) {
            value = m_context.currentOperand.toDouble();
        } else if (m_context.justEvaluated) {
            value = m_context.lastResult;
        }
        m_memory->add(value);
        emit memoryStateChanged(m_memory->hasValue());
        break;
    }
    case InputAction::MemorySubtract: {
        double value = 0.0;
        if (!m_context.currentOperand.isEmpty()) {
            value = m_context.currentOperand.toDouble();
        } else if (m_context.justEvaluated) {
            value = m_context.lastResult;
        }
        m_memory->subtract(value);
        emit memoryStateChanged(m_memory->hasValue());
        break;
    }
    case InputAction::MemoryClear:
        m_memory->clear();
        emit memoryStateChanged(m_memory->hasValue());
        break;
    default:
        break;
    }
}

void CalculatorEngine::emitExpressionAndContext() {
    emit expressionChanged(m_context.displayExpression());
    emit contextChanged();
}

} // namespace kcalc

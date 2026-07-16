// Date:   Thu Jul 16 21:32:33 2026
// Mail:   lunar_ubuntu@qq.com
// Author: https://github.com/xiaoqixian
#include "calculator_logic.h"
#include <cmath>
#include <limits>

CalculatorLogic::CalculatorLogic(QObject *parent)
    : QObject(parent)
    , m_currentValue(0.0)
    , m_previousValue(0.0)
    , m_memoryValue(0.0)
    , m_currentOperation(OpNone)
    , m_pendingOperation(OpNone)
    , m_hasPendingOperation(false)
    , m_newInput(true)
    , m_hasDecimal(false)
    , m_hasError(false)
{
    updateDisplay();
}

void CalculatorLogic::inputDigit(int digit)
{
    if (m_hasError) {
        clear();
    }

    if (m_newInput) {
        m_currentValue = digit;
        m_newInput = false;
        m_hasDecimal = false;
    } else {
        // Limit input length to prevent overflow
        if (m_displayText.length() < 16) {
            if (m_hasDecimal) {
                m_currentValue = m_currentValue * 10 + digit;
            } else {
                m_currentValue = m_currentValue * 10 + digit;
            }
        }
    }

    updateDisplay();
}

void CalculatorLogic::inputDecimal()
{
    if (m_hasError) {
        clear();
    }

    if (m_newInput) {
        m_currentValue = 0.0;
        m_newInput = false;
        m_hasDecimal = true;
        m_displayText = "0.";
        emit displayUpdated(m_displayText, m_expressionText);
        return;
    }

    if (!m_hasDecimal) {
        m_hasDecimal = true;
    }

    updateDisplay();
}

void CalculatorLogic::setOperation(Operation op)
{
    if (m_hasError) {
        clear();
    }

    if (m_hasPendingOperation) {
        calculate();
    }

    m_previousValue = m_currentValue;
    m_currentOperation = op;
    m_pendingOperation = op;
    m_hasPendingOperation = true;
    m_newInput = true;
    m_hasDecimal = false;

    // Build expression text
    QString opStr;
    switch (op) {
    case OpAdd:      opStr = " + "; break;
    case OpSubtract: opStr = " - "; break;
    case OpMultiply: opStr = " × "; break;
    case OpDivide:   opStr = " ÷ "; break;
    default:         opStr = " "; break;
    }
    m_expressionText = formatNumber(m_previousValue) + opStr;

    updateDisplay();
}

void CalculatorLogic::calculate()
{
    if (!m_hasPendingOperation) {
        return;
    }

    double result = m_previousValue;
    operate(result, m_currentValue, m_pendingOperation);

    if (std::isinf(result) || std::isnan(result)) {
        m_hasError = true;
        m_displayText = "Cannot divide by zero";
        m_expressionText = "";
        emit displayUpdated(m_displayText, m_expressionText);
        return;
    }

    m_expressionText = formatNumber(m_previousValue);
    switch (m_pendingOperation) {
    case OpAdd:      m_expressionText += " + "; break;
    case OpSubtract: m_expressionText += " - "; break;
    case OpMultiply: m_expressionText += " × "; break;
    case OpDivide:   m_expressionText += " ÷ "; break;
    default: break;
    }
    m_expressionText += formatNumber(m_currentValue) + " =";

    m_currentValue = result;
    m_hasPendingOperation = false;
    m_pendingOperation = OpNone;
    m_newInput = true;
    m_hasDecimal = false;

    updateDisplay();
}

void CalculatorLogic::clear()
{
    m_currentValue = 0.0;
    m_previousValue = 0.0;
    m_currentOperation = OpNone;
    m_pendingOperation = OpNone;
    m_hasPendingOperation = false;
    m_newInput = true;
    m_hasDecimal = false;
    m_hasError = false;
    m_displayText = "0";
    m_expressionText = "";
    emit displayUpdated(m_displayText, m_expressionText);
}

void CalculatorLogic::clearEntry()
{
    m_currentValue = 0.0;
    m_newInput = true;
    m_hasDecimal = false;
    updateDisplay();
}

void CalculatorLogic::backspace()
{
    if (m_hasError || m_newInput) {
        return;
    }

    QString text = m_displayText;
    if (text.length() > 1) {
        QChar lastChar = text.back();
        text.chop(1);
        if (lastChar == '.') {
            m_hasDecimal = false;
        }

        bool ok;
        double val = text.toDouble(&ok);
        if (ok) {
            m_currentValue = val;
        }
        m_displayText = text;
    } else {
        m_currentValue = 0.0;
        m_displayText = "0";
        m_newInput = true;
        m_hasDecimal = false;
    }

    emit displayUpdated(m_displayText, m_expressionText);
}

void CalculatorLogic::negate()
{
    if (m_hasError) {
        return;
    }

    m_currentValue = -m_currentValue;
    updateDisplay();
}

void CalculatorLogic::percent()
{
    if (m_hasError) {
        return;
    }

    if (m_hasPendingOperation && m_previousValue != 0.0) {
        m_currentValue = (m_previousValue * m_currentValue) / 100.0;
    } else {
        m_currentValue = m_currentValue / 100.0;
    }

    updateDisplay();
}


void CalculatorLogic::reciprocal()
{
    if (m_hasError) {
        return;
    }

    if (m_currentValue == 0.0) {
        m_hasError = true;
        m_displayText = "Cannot divide by zero";
        m_expressionText = "";
        emit displayUpdated(m_displayText, m_expressionText);
        return;
    }

    m_expressionText = "1/( " + formatNumber(m_currentValue) + " ) =";
    m_currentValue = 1.0 / m_currentValue;
    m_newInput = true;
    m_hasDecimal = false;
    updateDisplay();
}

void CalculatorLogic::square()
{
    if (m_hasError) {
        return;
    }

    m_expressionText = "sqr( " + formatNumber(m_currentValue) + " ) =";
    m_currentValue = m_currentValue * m_currentValue;
    m_newInput = true;
    m_hasDecimal = false;
    updateDisplay();
}

void CalculatorLogic::squareRoot()
{
    if (m_hasError) {
        return;
    }

    if (m_currentValue < 0.0) {
        m_hasError = true;
        m_displayText = "Invalid input";
        m_expressionText = "";
        emit displayUpdated(m_displayText, m_expressionText);
        return;
    }

    m_expressionText = "√( " + formatNumber(m_currentValue) + " ) =";
    m_currentValue = std::sqrt(m_currentValue);
    m_newInput = true;
    m_hasDecimal = false;
    updateDisplay();
}

void CalculatorLogic::memoryClear()
{
    m_memoryValue = 0.0;
    emit displayUpdated(m_displayText, m_expressionText);
}

void CalculatorLogic::memoryRecall()
{
    if (m_hasError) {
        return;
    }

    m_currentValue = m_memoryValue;
    m_newInput = true;
    m_hasDecimal = false;
    updateDisplay();
}

void CalculatorLogic::memoryAdd()
{
    m_memoryValue += m_currentValue;
    emit displayUpdated(m_displayText, m_expressionText);
}

void CalculatorLogic::memorySubtract()
{
    m_memoryValue -= m_currentValue;
    emit displayUpdated(m_displayText, m_expressionText);
}

void CalculatorLogic::memoryStore()
{
    m_memoryValue = m_currentValue;
    emit displayUpdated(m_displayText, m_expressionText);
}

bool CalculatorLogic::hasMemory() const
{
    return std::abs(m_memoryValue) > std::numeric_limits<double>::epsilon();
}

QString CalculatorLogic::getDisplayText() const
{
    return m_displayText;
}

QString CalculatorLogic::getExpressionText() const
{
    return m_expressionText;
}

void CalculatorLogic::updateDisplay()
{
    m_displayText = formatNumber(m_currentValue);
    emit displayUpdated(m_displayText, m_expressionText);
}

void CalculatorLogic::operate(double &result, double operand, Operation op)
{
    switch (op) {
    case OpAdd:
        result += operand;
        break;
    case OpSubtract:
        result -= operand;
        break;
    case OpMultiply:
        result *= operand;
        break;
    case OpDivide:
        if (operand == 0.0) {
            result = std::numeric_limits<double>::quiet_NaN();
        } else {
            result /= operand;
        }
        break;
    default:
        result = operand;
        break;
    }
}

QString CalculatorLogic::formatNumber(double value) const
{
    if (std::isinf(value) || std::isnan(value)) {
        return "Error";
    }

    // For very large/small numbers, use scientific notation
    if (std::abs(value) >= 1e15 || (std::abs(value) < 1e-10 && value != 0.0)) {
        return QString::number(value, 'g', 10);
    }

    // Convert to string with appropriate precision
    QString text = QString::number(value, 'f', 10);

    // Remove trailing zeros
    while (text.contains('.') && (text.back() == '0')) {
        text.chop(1);
    }

    // Remove trailing decimal point
    if (text.back() == '.') {
        text.chop(1);
    }

    // Limit display length
    if (text.length() > 16) {
        text = QString::number(value, 'g', 10);
    }

    return text;
}



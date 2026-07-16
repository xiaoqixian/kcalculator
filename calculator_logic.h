// Date:   Thu Jul 16 21:32:21 2026
// Mail:   lunar_ubuntu@qq.com
// Author: https://github.com/xiaoqixian
#ifndef CALCULATOR_LOGIC_H
#define CALCULATOR_LOGIC_H

#include <QObject>
#include <QString>

class CalculatorLogic : public QObject
{
    Q_OBJECT

public:
    enum Operation {
        OpNone,
        OpAdd,
        OpSubtract,
        OpMultiply,
        OpDivide
    };

    explicit CalculatorLogic(QObject *parent = nullptr);

    // Input methods
    void inputDigit(int digit);
    void inputDecimal();
    void setOperation(Operation op);
    void calculate();
    void clear();
    void clearEntry();
    void backspace();
    void negate();
    void percent();
    void reciprocal();
    void square();
    void squareRoot();

    // Memory functions
    void memoryClear();
    void memoryRecall();
    void memoryAdd();
    void memorySubtract();
    void memoryStore();

    // Getters
    QString getDisplayText() const;
    QString getExpressionText() const;
    bool hasMemory() const;

signals:
    void displayUpdated(const QString &displayText, const QString &expressionText);

private:
    void updateDisplay();
    void operate(double &result, double operand, Operation op);
    QString formatNumber(double value) const;
    bool isDoubleInteger(double value) const;

    // State
    double m_currentValue;
    double m_previousValue;
    double m_memoryValue;
    Operation m_currentOperation;
    Operation m_pendingOperation;
    bool m_hasPendingOperation;
    bool m_newInput;
    bool m_hasDecimal;
    bool m_hasError;

    // Display
    QString m_displayText;
    QString m_expressionText;
};

#endif // CALCULATOR_LOGIC_H



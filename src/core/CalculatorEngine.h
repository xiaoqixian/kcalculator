#pragma once

#include <QObject>
#include <functional>

#include "InputAction.h"
#include "InputContext.h"

namespace kcalc {

class InputValidator;
class ExpressionParser;
class ExpressionEvaluator;
class MemoryManager;
class HistoryManager;

class CalculatorEngine : public QObject {
    Q_OBJECT

public:
    explicit CalculatorEngine(QObject* parent = nullptr);
    ~CalculatorEngine() override;

    void setValidator(InputValidator* v);
    void setParser(ExpressionParser* p);
    void setEvaluator(ExpressionEvaluator* e);
    void setMemory(MemoryManager* m);
    void setHistory(HistoryManager* h);

public slots:
    void onActionTriggered(int actionEnum);

signals:
    void expressionChanged(const QString& expression);
    void resultChanged(const QString& result);
    void errorOccurred(const QString& errorMessage);
    void contextChanged();
    void memoryStateChanged(bool hasValue);

private:
    void processDigit(int digit);
    void processOperator(const QString& opStr, const QString& opDisplay);
    void processDecimal();
    void processLeftParen();
    void processRightParen();
    void processEquals();
    void processClear();
    void processClearEntry();
    void processBackspace();
    void processUnary(const QString& funcName, std::function<double(double)> func);
    void processMemory(InputAction action);

    void emitExpressionAndContext();

    InputValidator* m_validator = nullptr;
    ExpressionParser* m_parser = nullptr;
    ExpressionEvaluator* m_evaluator = nullptr;
    MemoryManager* m_memory = nullptr;
    HistoryManager* m_history = nullptr;
    InputContext m_context;
};

} // namespace kcalc

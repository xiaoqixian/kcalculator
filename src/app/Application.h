#pragma once

#include <QObject>
#include <memory>

namespace kcalc {

class MainWindow;
class CalculatorEngine;
class InputValidator;
class ExpressionParser;
class ExpressionEvaluator;
class MemoryManager;
class HistoryManager;
class ThemeManager;

class Application : public QObject {
    Q_OBJECT

public:
    explicit Application(QObject* parent = nullptr);
    ~Application();

    int run();

private:
    void createSubsystems();
    void wireConnections();
    void showMainWindow();

    // 子系统
    std::unique_ptr<InputValidator> m_validator;
    std::unique_ptr<ExpressionParser> m_parser;
    std::unique_ptr<ExpressionEvaluator> m_evaluator;
    std::unique_ptr<MemoryManager> m_memory;
    std::unique_ptr<HistoryManager> m_history;
    std::unique_ptr<ThemeManager> m_theme;
    std::unique_ptr<CalculatorEngine> m_engine;

    // UI
    std::unique_ptr<MainWindow> m_mainWindow;
};

} // namespace kcalc

#include "Application.h"

#include <QApplication>

#include "../ui/MainWindow.h"
#include "../core/CalculatorEngine.h"
#include "../core/InputValidator.h"
#include "../parser/ExpressionParser.h"
#include "../parser/ExpressionEvaluator.h"
#include "../memory/MemoryManager.h"
#include "../history/HistoryManager.h"
#include "../theme/ThemeManager.h"

namespace kcalc {

Application::Application(QObject* parent)
    : QObject(parent)
{
    createSubsystems();
    wireConnections();
    showMainWindow();
}

Application::~Application() = default;

void Application::createSubsystems()
{
    m_validator = std::make_unique<InputValidator>();
    m_parser    = std::make_unique<ExpressionParser>();
    m_evaluator = std::make_unique<ExpressionEvaluator>();
    m_memory    = std::make_unique<MemoryManager>();
    m_history   = std::make_unique<HistoryManager>();
    m_theme     = std::make_unique<ThemeManager>();

    m_engine = std::make_unique<CalculatorEngine>();
    m_engine->setValidator(m_validator.get());
    m_engine->setParser(m_parser.get());
    m_engine->setEvaluator(m_evaluator.get());
    m_engine->setMemory(m_memory.get());
    m_engine->setHistory(m_history.get());

    m_mainWindow = std::make_unique<MainWindow>();
    m_mainWindow->setEngine(m_engine.get());
    m_mainWindow->setThemeManager(m_theme.get());
    m_mainWindow->setHistoryManager(m_history.get());
}

void Application::wireConnections()
{
    // Memory 状态变化 → 通知主窗口
    connect(m_memory.get(), &MemoryManager::memoryChanged,
            m_mainWindow.get(), [this](double, bool hasValue) {
                Q_UNUSED(hasValue);
                // memoryStateChanged 通过 engine 已经在 setEngine 中连接
            });

    // History 变化 → 通知主窗口
    connect(m_history.get(), &HistoryManager::historyChanged,
            m_mainWindow.get(), [this]() {
                // handled inside MainWindow
            });
}

void Application::showMainWindow()
{
    m_mainWindow->show();
}

int Application::run()
{
    // 事件循环由 QApplication::exec() 驱动，由调用者 (main.cpp) 控制
    return QApplication::exec();
}

} // namespace kcalc

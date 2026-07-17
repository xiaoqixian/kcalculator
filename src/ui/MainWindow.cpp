#include "MainWindow.h"

#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QVBoxLayout>
#include <QWidget>

namespace kcalc {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("\u8ba1\u7b97\u5668")); // 计算器
    resize(360, 520);
    setMinimumSize(280, 400);

    m_display = new CalculatorDisplay(this);
    m_keypad = new CalculatorKeypad(this);
    m_historyDialog = new HistoryDialog(this);

    setupUi();
    setupMenuBar();

    connect(m_historyDialog, &HistoryDialog::clearRequested, this, [this]() {
        if (m_historyManager) {
            m_historyManager->clear();
            m_historyDialog->refresh(m_historyManager->getRecent());
        }
    });
}

void MainWindow::setupUi()
{
    QWidget* central = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(central);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(4);

    m_display->setMinimumHeight(120);
    layout->addWidget(m_display);
    layout->addWidget(m_keypad, 1);

    setCentralWidget(central);
}

void MainWindow::setupMenuBar()
{
    QMenu* viewMenu = menuBar()->addMenu(QStringLiteral("\u67e5\u770b")); // 查看

    QAction* historyAction = viewMenu->addAction(QStringLiteral("\u5386\u53f2\u8bb0\u5f55")); // 历史记录
    connect(historyAction, &QAction::triggered, this, &MainWindow::showHistory);

    QAction* themeAction = viewMenu->addAction(QStringLiteral("\u5207\u6362\u4e3b\u9898")); // 切换主题
    connect(themeAction, &QAction::triggered, this, &MainWindow::switchTheme);
}

void MainWindow::setEngine(CalculatorEngine* engine)
{
    m_engine = engine;

    connect(m_keypad, &CalculatorKeypad::actionTriggered,
            m_engine, &CalculatorEngine::onActionTriggered);
    connect(m_engine, &CalculatorEngine::expressionChanged,
            m_display, &CalculatorDisplay::setExpression);
    connect(m_engine, &CalculatorEngine::resultChanged,
            m_display, &CalculatorDisplay::setResult);
    connect(m_engine, &CalculatorEngine::errorOccurred,
            this, &MainWindow::showError);
    connect(m_engine, &CalculatorEngine::memoryStateChanged,
            m_display, &CalculatorDisplay::setMemoryIndicator);
}

void MainWindow::setThemeManager(ThemeManager* tm)
{
    m_themeManager = tm;

    connect(m_themeManager, &ThemeManager::themeChanged, this, &MainWindow::applyTheme);

    if (m_themeManager->loadThemeFromResource(QStringLiteral(":/themes/default.json"))) {
        applyTheme(m_themeManager->currentTheme());
    }
}

void MainWindow::setHistoryManager(HistoryManager* hm)
{
    m_historyManager = hm;

    connect(m_historyManager, &HistoryManager::historyChanged,
            this, &MainWindow::onHistoryChanged);
}

void MainWindow::applyTheme(const ThemeConfig& theme)
{
    QString winStyle = QString(
        "QMainWindow { background-color: %1; }"
        "QMenuBar { background-color: %1; color: %2; }"
        "QMenuBar::item:selected { background-color: %3; }"
        "QMenu { background-color: %1; color: %2; }"
        "QMenu::item:selected { background-color: %3; }"
    ).arg(theme.windowBackground.name(),
          theme.displayText.name(),
          theme.buttonHover.name());

    setStyleSheet(winStyle);

    m_display->applyTheme(theme);
    m_keypad->applyTheme(theme);
}

void MainWindow::showError(const QString& msg)
{
    QMessageBox::warning(this, QStringLiteral("\u9519\u8bef"), msg); // 错误
}

void MainWindow::showHistory()
{
    if (m_historyManager) {
        m_historyDialog->refresh(m_historyManager->getRecent());
    }
    m_historyDialog->exec();
}

void MainWindow::switchTheme()
{
    if (!m_themeManager)
        return;

    m_useDarkTheme = !m_useDarkTheme;

    if (m_useDarkTheme) {
        m_themeManager->loadThemeFromResource(QStringLiteral(":/themes/dark.json"));
    } else {
        m_themeManager->loadThemeFromResource(QStringLiteral(":/themes/default.json"));
    }
}

void MainWindow::onHistoryChanged()
{
    if (m_historyDialog->isVisible() && m_historyManager) {
        m_historyDialog->refresh(m_historyManager->getRecent());
    }
}

void MainWindow::keyPressEvent(QKeyEvent* event)
{
    if (!m_engine)
        return QMainWindow::keyPressEvent(event);

    int action = -1;
    bool handled = true;

    switch (event->key()) {
    case Qt::Key_0:         action = static_cast<int>(InputAction::Digit0);      break;
    case Qt::Key_1:         action = static_cast<int>(InputAction::Digit1);      break;
    case Qt::Key_2:         action = static_cast<int>(InputAction::Digit2);      break;
    case Qt::Key_3:         action = static_cast<int>(InputAction::Digit3);      break;
    case Qt::Key_4:         action = static_cast<int>(InputAction::Digit4);      break;
    case Qt::Key_5:         action = static_cast<int>(InputAction::Digit5);      break;
    case Qt::Key_6:         action = static_cast<int>(InputAction::Digit6);      break;
    case Qt::Key_7:         action = static_cast<int>(InputAction::Digit7);      break;
    case Qt::Key_8:         action = static_cast<int>(InputAction::Digit8);      break;
    case Qt::Key_9:         action = static_cast<int>(InputAction::Digit9);      break;
    case Qt::Key_Plus:      action = static_cast<int>(InputAction::Add);         break;
    case Qt::Key_Minus:     action = static_cast<int>(InputAction::Subtract);    break;
    case Qt::Key_Asterisk:  action = static_cast<int>(InputAction::Multiply);    break;
    case Qt::Key_Slash:     action = static_cast<int>(InputAction::Divide);      break;
    case Qt::Key_Period:    action = static_cast<int>(InputAction::Decimal);     break;
    case Qt::Key_ParenLeft: action = static_cast<int>(InputAction::LeftParen);   break;
    case Qt::Key_ParenRight:action = static_cast<int>(InputAction::RightParen);  break;
    case Qt::Key_Enter:
    case Qt::Key_Return:    action = static_cast<int>(InputAction::Equals);      break;
    case Qt::Key_Backspace: action = static_cast<int>(InputAction::Backspace);   break;
    case Qt::Key_Escape:    action = static_cast<int>(InputAction::Clear);       break;
    case Qt::Key_Delete:    action = static_cast<int>(InputAction::ClearEntry);  break;
    case Qt::Key_Percent:   action = static_cast<int>(InputAction::Percent);     break;
    default:
        handled = false;
        break;
    }

    if (handled && action >= 0) {
        m_engine->onActionTriggered(action);
    } else {
        QMainWindow::keyPressEvent(event);
    }
}

} // namespace kcalc

#pragma once

#include <QMainWindow>
#include <QKeyEvent>
#include <QMessageBox>

#include "CalculatorDisplay.h"
#include "CalculatorKeypad.h"
#include "HistoryDialog.h"
#include "CalculatorEngine.h"
#include "ThemeManager.h"
#include "HistoryManager.h"

namespace kcalc {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

    void setEngine(CalculatorEngine* engine);
    void setThemeManager(ThemeManager* tm);
    void setHistoryManager(HistoryManager* hm);

    void applyTheme(const ThemeConfig& theme);

protected:
    void keyPressEvent(QKeyEvent* event) override;

private slots:
    void showError(const QString& msg);
    void showHistory();
    void switchTheme();
    void onHistoryChanged();

private:
    void setupUi();
    void setupMenuBar();

    CalculatorDisplay* m_display;
    CalculatorKeypad* m_keypad;
    HistoryDialog* m_historyDialog;

    CalculatorEngine* m_engine = nullptr;
    ThemeManager* m_themeManager = nullptr;
    HistoryManager* m_historyManager = nullptr;

    bool m_useDarkTheme = false;
};

} // namespace kcalc

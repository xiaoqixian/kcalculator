// Date:   Thu Jul 16 21:32:50 2026
// Mail:   lunar_ubuntu@qq.com
// Author: https://github.com/xiaoqixian
#ifndef CALCULATOR_UI_H
#define CALCULATOR_UI_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>

#include "calculator_button.h"

class CalculatorLogic;

class CalculatorUI : public QWidget
{
    Q_OBJECT

public:
    explicit CalculatorUI(QWidget *parent = nullptr);
    ~CalculatorUI();

private slots:
    void onDigitPressed(int digit);
    void onDecimalPressed();
    void onOperatorPressed(int op);
    void onEqualsPressed();
    void onClearPressed();
    void onClearEntryPressed();
    void onBackspacePressed();
    void onNegatePressed();
    void onPercentPressed();
    void onReciprocalPressed();
    void onSquarePressed();
    void onSquareRootPressed();
    void onMemoryClear();
    void onMemoryRecall();
    void onMemoryAdd();
    void onMemorySubtract();
    void onMemoryStore();
    void updateDisplay(const QString &displayText, const QString &expressionText);

private:
    void setupUI();
    void setupStyleSheet();
    CalculatorButton* createButton(const QString &text, CalculatorButton::ButtonType type, int row, int col, int rowSpan = 1, int colSpan = 1);
    void connectNumberButtons();
    void connectOperatorButtons();
    void connectFunctionButtons();

    // UI Components
    QLabel *m_titleLabel;
    QLabel *m_expressionLabel;
    QLineEdit *m_displayEdit;
    QWidget *m_buttonPanel;

    // Memory button rows
    CalculatorButton *m_btnMC;
    CalculatorButton *m_btnMR;
    CalculatorButton *m_btnMPlus;
    CalculatorButton *m_btnMMinus;
    CalculatorButton *m_btnMS;

    // Row 1: function buttons
    CalculatorButton *m_btnPercent;
    CalculatorButton *m_btnCE;
    CalculatorButton *m_btnC;
    CalculatorButton *m_btnBackspace;

    // Row 2: scientific function buttons
    CalculatorButton *m_btnReciprocal;
    CalculatorButton *m_btnSquare;
    CalculatorButton *m_btnSquareRoot;
    CalculatorButton *m_btnDivide;

    // Row 2
    CalculatorButton *m_btn7;
    CalculatorButton *m_btn8;
    CalculatorButton *m_btn9;
    CalculatorButton *m_btnMultiply;

    // Row 3
    CalculatorButton *m_btn4;
    CalculatorButton *m_btn5;
    CalculatorButton *m_btn6;
    CalculatorButton *m_btnSubtract;

    // Row 4
    CalculatorButton *m_btn1;
    CalculatorButton *m_btn2;
    CalculatorButton *m_btn3;
    CalculatorButton *m_btnAdd;

    // Row 5
    CalculatorButton *m_btnNegate;
    CalculatorButton *m_btn0;
    CalculatorButton *m_btnDecimal;
    CalculatorButton *m_btnEquals;

    // Logic
    CalculatorLogic *m_logic;

    // Layouts
    QVBoxLayout *m_mainLayout;
};

#endif // CALCULATOR_UI_H



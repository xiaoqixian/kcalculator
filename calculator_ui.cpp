// Date:   Thu Jul 16 21:33:10 2026
// Mail:   lunar_ubuntu@qq.com
// Author: https://github.com/xiaoqixian
#include "calculator_ui.h"
#include "calculator_button.h"
#include "calculator_logic.h"

#include <QApplication>
#include <QFont>
#include <QSpacerItem>

CalculatorUI::CalculatorUI(QWidget *parent)
    : QWidget(parent)
    , m_logic(nullptr)
{
    m_logic = new CalculatorLogic(this);
    connect(m_logic, &CalculatorLogic::displayUpdated,
            this, &CalculatorUI::updateDisplay);

    setupUI();
    setupStyleSheet();
    connectNumberButtons();
    connectOperatorButtons();
    connectFunctionButtons();
}

CalculatorUI::~CalculatorUI()
{
}

void CalculatorUI::setupUI()
{
    setWindowTitle("Calculator");
    setMinimumSize(280, 420);
    resize(340, 520);

    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);
    m_mainLayout->setSpacing(0);

    // ---- Title Bar ----
    QWidget *titleBar = new QWidget(this);
    titleBar->setFixedHeight(28);
    titleBar->setObjectName("titleBar");
    QHBoxLayout *titleLayout = new QHBoxLayout(titleBar);
    titleLayout->setContentsMargins(12, 0, 12, 0);
    m_titleLabel = new QLabel("Standard", titleBar);
    m_titleLabel->setObjectName("titleLabel");
    m_titleLabel->setStyleSheet("color: #666666; font-size: 12px; font-weight: 500;");
    titleLayout->addWidget(m_titleLabel);
    titleLayout->addStretch();
    m_mainLayout->addWidget(titleBar);

    // ---- Display Area ----
    QWidget *displayWidget = new QWidget(this);
    displayWidget->setObjectName("displayWidget");
    displayWidget->setMinimumHeight(80);
    QVBoxLayout *displayLayout = new QVBoxLayout(displayWidget);
    displayLayout->setContentsMargins(16, 8, 16, 8);
    displayLayout->setSpacing(2);

    m_expressionLabel = new QLabel("", displayWidget);
    m_expressionLabel->setObjectName("expressionLabel");
    m_expressionLabel->setAlignment(Qt::AlignRight | Qt::AlignBottom);
    m_expressionLabel->setStyleSheet("color: #888888; font-size: 12px; background: transparent;");
    m_expressionLabel->setFixedHeight(18);
    displayLayout->addWidget(m_expressionLabel);

    m_displayEdit = new QLineEdit("0", displayWidget);
    m_displayEdit->setObjectName("displayEdit");
    m_displayEdit->setReadOnly(true);
    m_displayEdit->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_displayEdit->setStyleSheet(
        "QLineEdit {"
        "  background-color: transparent;"
        "  border: none;"
        "  color: #1a1a1a;"
        "  font-size: 36px;"
        "  font-weight: 300;"
        "  padding: 0px;"
        "}"
    );
    displayLayout->addWidget(m_displayEdit);

    m_mainLayout->addWidget(displayWidget);

    // ---- Button Panel ----
    m_buttonPanel = new QWidget(this);
    m_buttonPanel->setObjectName("buttonPanel");
    QVBoxLayout *buttonPanelLayout = new QVBoxLayout(m_buttonPanel);
    buttonPanelLayout->setContentsMargins(6, 2, 6, 6);
    buttonPanelLayout->setSpacing(0);

    // Memory Row (5 buttons) - short height, less than width
    QHBoxLayout *memoryRow = new QHBoxLayout();
    memoryRow->setSpacing(0);
    memoryRow->setContentsMargins(0, 0, 0, 0);
    m_btnMC = createButton("MC", CalculatorButton::Memory, -1, -1);
    m_btnMR = createButton("MR", CalculatorButton::Memory, -1, -1);
    m_btnMPlus = createButton("M+", CalculatorButton::Memory, -1, -1);
    m_btnMMinus = createButton("M-", CalculatorButton::Memory, -1, -1);
    m_btnMS = createButton("MS", CalculatorButton::Memory, -1, -1);
    m_btnMC->setFixedHeight(26);
    m_btnMR->setFixedHeight(26);
    m_btnMPlus->setFixedHeight(26);
    m_btnMMinus->setFixedHeight(26);
    m_btnMS->setFixedHeight(26);
    memoryRow->addWidget(m_btnMC);
    memoryRow->addWidget(m_btnMR);
    memoryRow->addWidget(m_btnMPlus);
    memoryRow->addWidget(m_btnMMinus);
    memoryRow->addWidget(m_btnMS);
    buttonPanelLayout->addLayout(memoryRow);
    buttonPanelLayout->addSpacing(2);

    // Button Grid (4 columns x 6 rows)
    QGridLayout *grid = new QGridLayout();
    grid->setSpacing(2);
    grid->setContentsMargins(0, 0, 0, 0);

    // Row 0: %  CE  C  ⌫
    m_btnPercent    = createButton("%", CalculatorButton::Function, 0, 0);
    m_btnCE         = createButton("CE", CalculatorButton::Clear, 0, 1);
    m_btnC          = createButton("C", CalculatorButton::Clear, 0, 2);
    m_btnBackspace  = createButton("⌫", CalculatorButton::Clear, 0, 3);

    grid->addWidget(m_btnPercent, 0, 0);
    grid->addWidget(m_btnCE, 0, 1);
    grid->addWidget(m_btnC, 0, 2);
    grid->addWidget(m_btnBackspace, 0, 3);

    // Row 1: 1/x  x²  √x  ÷
    m_btnReciprocal  = createButton("1/x", CalculatorButton::Function, 1, 0);
    m_btnSquare      = createButton("x²", CalculatorButton::Function, 1, 1);
    m_btnSquareRoot  = createButton("√x", CalculatorButton::Function, 1, 2);
    m_btnDivide      = createButton("÷", CalculatorButton::Operator, 1, 3);

    grid->addWidget(m_btnReciprocal, 1, 0);
    grid->addWidget(m_btnSquare, 1, 1);
    grid->addWidget(m_btnSquareRoot, 1, 2);
    grid->addWidget(m_btnDivide, 1, 3);

    // Row 2: 7  8  9  ×
    m_btn7         = createButton("7", CalculatorButton::Number, 2, 0);
    m_btn8         = createButton("8", CalculatorButton::Number, 2, 1);
    m_btn9         = createButton("9", CalculatorButton::Number, 2, 2);
    m_btnMultiply  = createButton("×", CalculatorButton::Operator, 2, 3);

    grid->addWidget(m_btn7, 2, 0);
    grid->addWidget(m_btn8, 2, 1);
    grid->addWidget(m_btn9, 2, 2);
    grid->addWidget(m_btnMultiply, 2, 3);

    // Row 3: 4  5  6  −
    m_btn4         = createButton("4", CalculatorButton::Number, 3, 0);
    m_btn5         = createButton("5", CalculatorButton::Number, 3, 1);
    m_btn6         = createButton("6", CalculatorButton::Number, 3, 2);
    m_btnSubtract  = createButton("−", CalculatorButton::Operator, 3, 3);

    grid->addWidget(m_btn4, 3, 0);
    grid->addWidget(m_btn5, 3, 1);
    grid->addWidget(m_btn6, 3, 2);
    grid->addWidget(m_btnSubtract, 3, 3);

    // Row 4: 1  2  3  +
    m_btn1         = createButton("1", CalculatorButton::Number, 4, 0);
    m_btn2         = createButton("2", CalculatorButton::Number, 4, 1);
    m_btn3         = createButton("3", CalculatorButton::Number, 4, 2);
    m_btnAdd       = createButton("+", CalculatorButton::Operator, 4, 3);

    grid->addWidget(m_btn1, 4, 0);
    grid->addWidget(m_btn2, 4, 1);
    grid->addWidget(m_btn3, 4, 2);
    grid->addWidget(m_btnAdd, 4, 3);

    // Row 5: ±  0  .  =
    m_btnNegate    = createButton("±", CalculatorButton::Function, 5, 0);
    m_btn0         = createButton("0", CalculatorButton::Zero, 5, 1);
    m_btnDecimal   = createButton(".", CalculatorButton::Function, 5, 2);
    m_btnEquals    = createButton("=", CalculatorButton::Equals, 5, 3);

    grid->addWidget(m_btnNegate, 5, 0);
    grid->addWidget(m_btn0, 5, 1);
    grid->addWidget(m_btnDecimal, 5, 2);
    grid->addWidget(m_btnEquals, 5, 3);

    // Set column stretch factors (equal width)
    for (int col = 0; col < 4; ++col) {
        grid->setColumnStretch(col, 1);
    }
    for (int row = 0; row < 6; ++row) {
        grid->setRowStretch(row, 1);
    }

    buttonPanelLayout->addLayout(grid);
    m_mainLayout->addWidget(m_buttonPanel, 1);
}

void CalculatorUI::setupStyleSheet()
{
    setStyleSheet(R"(
        QWidget {
            font-family: "Segoe UI", "SF Pro Display", "Helvetica Neue", Arial, sans-serif;
        }
        #titleBar {
            background-color: #f6f6f6;
        }
        #displayWidget {
            background-color: #ffffff;
        }
        #buttonPanel {
            background-color: #f0f0f0;
        }
    )");
}

CalculatorButton* CalculatorUI::createButton(const QString &text, CalculatorButton::ButtonType type, int row, int col, int rowSpan, int colSpan)
{
    Q_UNUSED(row)
    Q_UNUSED(col)
    Q_UNUSED(rowSpan)
    Q_UNUSED(colSpan)
    return new CalculatorButton(text, type, this);
}

void CalculatorUI::connectNumberButtons()
{
    QList<CalculatorButton*> numButtons = {
        m_btn0, m_btn1, m_btn2, m_btn3, m_btn4,
        m_btn5, m_btn6, m_btn7, m_btn8, m_btn9
    };

    for (int i = 0; i < numButtons.size(); ++i) {
        int digit = i;
        connect(numButtons[i], &QPushButton::clicked, this, [this, digit]() {
            onDigitPressed(digit);
        });
    }

    connect(m_btnDecimal, &QPushButton::clicked, this, &CalculatorUI::onDecimalPressed);
    connect(m_btnNegate, &QPushButton::clicked, this, &CalculatorUI::onNegatePressed);
}

void CalculatorUI::connectOperatorButtons()
{
    connect(m_btnAdd, &QPushButton::clicked, this, [this]() {
        onOperatorPressed(CalculatorLogic::OpAdd);
    });
    connect(m_btnSubtract, &QPushButton::clicked, this, [this]() {
        onOperatorPressed(CalculatorLogic::OpSubtract);
    });
    connect(m_btnMultiply, &QPushButton::clicked, this, [this]() {
        onOperatorPressed(CalculatorLogic::OpMultiply);
    });
    connect(m_btnDivide, &QPushButton::clicked, this, [this]() {
        onOperatorPressed(CalculatorLogic::OpDivide);
    });
    connect(m_btnEquals, &QPushButton::clicked, this, &CalculatorUI::onEqualsPressed);
}

void CalculatorUI::connectFunctionButtons()
{
    connect(m_btnC, &QPushButton::clicked, this, &CalculatorUI::onClearPressed);
    connect(m_btnCE, &QPushButton::clicked, this, &CalculatorUI::onClearEntryPressed);
    connect(m_btnBackspace, &QPushButton::clicked, this, &CalculatorUI::onBackspacePressed);
    connect(m_btnPercent, &QPushButton::clicked, this, &CalculatorUI::onPercentPressed);
    connect(m_btnReciprocal, &QPushButton::clicked, this, &CalculatorUI::onReciprocalPressed);
    connect(m_btnSquare, &QPushButton::clicked, this, &CalculatorUI::onSquarePressed);
    connect(m_btnSquareRoot, &QPushButton::clicked, this, &CalculatorUI::onSquareRootPressed);

    // Memory buttons
    connect(m_btnMC, &QPushButton::clicked, this, &CalculatorUI::onMemoryClear);
    connect(m_btnMR, &QPushButton::clicked, this, &CalculatorUI::onMemoryRecall);
    connect(m_btnMPlus, &QPushButton::clicked, this, &CalculatorUI::onMemoryAdd);
    connect(m_btnMMinus, &QPushButton::clicked, this, &CalculatorUI::onMemorySubtract);
    connect(m_btnMS, &QPushButton::clicked, this, &CalculatorUI::onMemoryStore);
}

// ---- Slots ----

void CalculatorUI::onDigitPressed(int digit)
{
    m_logic->inputDigit(digit);
}

void CalculatorUI::onDecimalPressed()
{
    m_logic->inputDecimal();
}

void CalculatorUI::onOperatorPressed(int op)
{
    m_logic->setOperation(static_cast<CalculatorLogic::Operation>(op));
}

void CalculatorUI::onEqualsPressed()
{
    m_logic->calculate();
}

void CalculatorUI::onClearPressed()
{
    m_logic->clear();
}

void CalculatorUI::onClearEntryPressed()
{
    m_logic->clearEntry();
}

void CalculatorUI::onBackspacePressed()
{
    m_logic->backspace();
}

void CalculatorUI::onNegatePressed()
{
    m_logic->negate();
}

void CalculatorUI::onPercentPressed()
{
    m_logic->percent();
}

void CalculatorUI::onReciprocalPressed()
{
    m_logic->reciprocal();
}

void CalculatorUI::onSquarePressed()
{
    m_logic->square();
}

void CalculatorUI::onSquareRootPressed()
{
    m_logic->squareRoot();
}

void CalculatorUI::onMemoryClear()
{
    m_logic->memoryClear();
}

void CalculatorUI::onMemoryRecall()
{
    m_logic->memoryRecall();
}

void CalculatorUI::onMemoryAdd()
{
    m_logic->memoryAdd();
}

void CalculatorUI::onMemorySubtract()
{
    m_logic->memorySubtract();
}

void CalculatorUI::onMemoryStore()
{
    m_logic->memoryStore();
}

void CalculatorUI::updateDisplay(const QString &displayText, const QString &expressionText)
{
    m_displayEdit->setText(displayText);
    m_expressionLabel->setText(expressionText);
}



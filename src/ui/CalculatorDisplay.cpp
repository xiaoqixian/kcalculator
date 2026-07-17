#include "CalculatorDisplay.h"

#include <QHBoxLayout>

namespace kcalc {

CalculatorDisplay::CalculatorDisplay(QWidget* parent)
    : QWidget(parent)
{
    m_expressionLabel = new QLabel(this);
    m_expressionLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_expressionLabel->setTextFormat(Qt::PlainText);

    m_resultLabel = new QLabel(this);
    m_resultLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_resultLabel->setTextFormat(Qt::PlainText);

    m_memoryLabel = new QLabel(QStringLiteral("M"), this);
    m_memoryLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_memoryLabel->setVisible(false);
    m_memoryLabel->setFixedWidth(24);

    QHBoxLayout* resultLayout = new QHBoxLayout;
    resultLayout->setContentsMargins(0, 0, 0, 0);
    resultLayout->setSpacing(4);
    resultLayout->addWidget(m_memoryLabel);
    resultLayout->addWidget(m_resultLabel, 1);

    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(12, 8, 12, 8);
    m_layout->setSpacing(0);
    m_layout->addWidget(m_expressionLabel);
    m_layout->addLayout(resultLayout);

    setMinimumHeight(100);
}

void CalculatorDisplay::setExpression(const QString& text)
{
    m_expressionLabel->setText(text);
}

void CalculatorDisplay::setResult(const QString& text)
{
    m_resultLabel->setText(text);
}

void CalculatorDisplay::setMemoryIndicator(bool visible)
{
    m_memoryLabel->setVisible(visible);
}

void CalculatorDisplay::clear()
{
    m_expressionLabel->clear();
    m_resultLabel->clear();
}

void CalculatorDisplay::applyTheme(const ThemeConfig& theme)
{
    QString style = QString(
        "background-color: %1;"
    ).arg(theme.displayBackground.name());

    setStyleSheet(style);

    QString exprStyle = QString(
        "color: %1; font-family: '%2'; font-size: %3pt;"
    ).arg(theme.expressionText.name(), theme.fontFamily)
     .arg(theme.expressionFontSize);

    m_expressionLabel->setStyleSheet(exprStyle);

    QString resultStyle = QString(
        "color: %1; font-family: '%2'; font-size: %3pt;"
    ).arg(theme.displayText.name(), theme.fontFamily)
     .arg(theme.displayFontSize);

    m_resultLabel->setStyleSheet(resultStyle);

    QString memStyle = QString(
        "color: %1; font-family: '%2'; font-size: %3pt;"
    ).arg(theme.expressionText.name(), theme.fontFamily)
     .arg(theme.expressionFontSize);

    m_memoryLabel->setStyleSheet(memStyle);
}

} // namespace kcalc

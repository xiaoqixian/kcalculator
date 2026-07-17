#pragma once

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>

#include "ThemeConfig.h"

namespace kcalc {

class CalculatorDisplay : public QWidget {
    Q_OBJECT

public:
    explicit CalculatorDisplay(QWidget* parent = nullptr);

    void setExpression(const QString& text);
    void setResult(const QString& text);
    void setMemoryIndicator(bool visible);
    void clear();
    void applyTheme(const ThemeConfig& theme);

private:
    QLabel* m_expressionLabel;
    QLabel* m_resultLabel;
    QLabel* m_memoryLabel;
    QVBoxLayout* m_layout;
};

} // namespace kcalc

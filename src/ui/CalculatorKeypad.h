#pragma once

#include <QWidget>
#include <QGridLayout>
#include <QVector>

#include "InputAction.h"
#include "KeyButton.h"
#include "ThemeConfig.h"

namespace kcalc {

class CalculatorKeypad : public QWidget {
    Q_OBJECT

public:
    explicit CalculatorKeypad(QWidget* parent = nullptr);

    void applyTheme(const ThemeConfig& theme);

signals:
    void actionTriggered(int action);

private slots:
    void onButtonClicked();

private:
    void createButtons();
    QString categoryForAction(InputAction action) const;

    QGridLayout* m_layout;
    QVector<KeyButton*> m_buttons;
};

} // namespace kcalc

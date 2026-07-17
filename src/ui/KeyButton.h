#pragma once

#include <QPushButton>

#include "InputAction.h"
#include "ThemeConfig.h"

namespace kcalc {

class KeyButton : public QPushButton {
    Q_OBJECT

public:
    KeyButton(const QString& text, InputAction action, QWidget* parent = nullptr);

    InputAction action() const;

    void applyTheme(const ThemeConfig& theme, const QString& category);

protected:
    void enterEvent(QEvent* event) override;
    void leaveEvent(QEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    void updateStyle(const QString& category, const QString& state);

    InputAction m_action;
    ThemeConfig m_theme;
    QString m_category;
};

} // namespace kcalc

// Date:   Thu Jul 16 21:32:37 2026
// Mail:   lunar_ubuntu@qq.com
// Author: https://github.com/xiaoqixian
#ifndef CALCULATOR_BUTTON_H
#define CALCULATOR_BUTTON_H

#include <QPushButton>

class CalculatorButton : public QPushButton
{
    Q_OBJECT

public:
    enum ButtonType {
        Number,     // 数字按钮 (0-9)
        Operator,   // 运算符按钮 (+, -, ×, ÷)
        Equals,     // 等号按钮 (=)
        Function,   // 功能按钮 (%, ±, .)
        Clear,      // 清除按钮 (C, CE, ⌫)
        Memory,     // 内存按钮
        Zero        // 数字0 (特殊宽度)
    };

    explicit CalculatorButton(const QString &text, ButtonType type = Number, QWidget *parent = nullptr);

    void setButtonType(ButtonType type);
    ButtonType buttonType() const;

private:
    void setupStyle();
    QString buttonColor() const;
    QString buttonHoverColor() const;
    QString buttonPressedColor() const;
    QString buttonTextColor() const;

    ButtonType m_type;
};

#endif // CALCULATOR_BUTTON_H



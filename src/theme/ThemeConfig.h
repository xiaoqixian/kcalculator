#pragma once

#include <QString>
#include <QColor>

namespace kcalc {

struct ThemeConfig {
    QString name;

    // 显示区
    QColor displayBackground;
    QColor displayText;
    QColor expressionText;

    // 通用按钮
    QColor buttonBackground;
    QColor buttonText;
    QColor buttonHover;
    QColor buttonPressed;

    // 分类按钮
    QColor numberButtonBg;
    QColor numberButtonText;
    QColor operatorButtonBg;
    QColor operatorButtonText;
    QColor equalsButtonBg;
    QColor equalsButtonText;
    QColor functionButtonBg;
    QColor functionButtonText;
    QColor memoryButtonBg;
    QColor memoryButtonText;
    QColor clearButtonBg;
    QColor clearButtonText;

    // 字体
    QString fontFamily;
    int displayFontSize = 28;
    int expressionFontSize = 14;
    int buttonFontSize = 14;

    // 圆角
    int borderRadius = 4;

    // 窗口背景
    QColor windowBackground;

    bool isValid() const { return !name.isEmpty(); }
};

} // namespace kcalc

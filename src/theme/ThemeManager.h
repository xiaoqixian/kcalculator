#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QJsonObject>

#include "ThemeConfig.h"

namespace kcalc {

class ThemeManager : public QObject {
    Q_OBJECT

public:
    explicit ThemeManager(QObject* parent = nullptr);

    bool loadTheme(const QString& filePath);
    bool loadThemeFromResource(const QString& resourcePath);
    ThemeConfig currentTheme() const;
    QStringList availableThemes() const;

signals:
    void themeChanged(const ThemeConfig& theme);

private:
    ThemeConfig parseJson(const QJsonObject& json) const;
    QColor parseColor(const QJsonObject& json, const QString& key, const QColor& fallback) const;

    ThemeConfig m_current;
};

} // namespace kcalc

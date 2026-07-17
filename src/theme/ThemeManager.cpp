#include "ThemeManager.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QDir>
#include <QCoreApplication>
#include <QDebug>

namespace kcalc {

ThemeManager::ThemeManager(QObject* parent)
    : QObject(parent)
{
    // 默认主题（内联 fallback）
    m_current.name = QStringLiteral("default");
    m_current.displayBackground = QColor("#F5F5F5");
    m_current.displayText = QColor("#212121");
    m_current.expressionText = QColor("#757575");
    m_current.buttonBackground = QColor("#FAFAFA");
    m_current.buttonText = QColor("#212121");
    m_current.buttonHover = QColor("#E0E0E0");
    m_current.buttonPressed = QColor("#BDBDBD");
    m_current.numberButtonBg = QColor("#FFFFFF");
    m_current.numberButtonText = QColor("#212121");
    m_current.operatorButtonBg = QColor("#FFF3E0");
    m_current.operatorButtonText = QColor("#E65100");
    m_current.equalsButtonBg = QColor("#1565C0");
    m_current.equalsButtonText = QColor("#FFFFFF");
    m_current.functionButtonBg = QColor("#E8EAF6");
    m_current.functionButtonText = QColor("#283593");
    m_current.memoryButtonBg = QColor("#E0F2F1");
    m_current.memoryButtonText = QColor("#00695C");
    m_current.clearButtonBg = QColor("#FFEBEE");
    m_current.clearButtonText = QColor("#C62828");
    m_current.fontFamily = QStringLiteral("Segoe UI");
    m_current.displayFontSize = 28;
    m_current.expressionFontSize = 14;
    m_current.buttonFontSize = 14;
    m_current.borderRadius = 4;
    m_current.windowBackground = QColor("#FAFAFA");
}

bool ThemeManager::loadTheme(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "ThemeManager: Cannot open theme file:" << filePath;
        return false;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();

    if (!doc.isObject()) {
        qWarning() << "ThemeManager: Invalid JSON in:" << filePath;
        return false;
    }

    m_current = parseJson(doc.object());
    emit themeChanged(m_current);
    return true;
}

bool ThemeManager::loadThemeFromResource(const QString& resourcePath)
{
    QFile file(resourcePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "ThemeManager: Cannot open resource:" << resourcePath;
        return false;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();

    if (!doc.isObject()) {
        qWarning() << "ThemeManager: Invalid JSON in resource:" << resourcePath;
        return false;
    }

    m_current = parseJson(doc.object());
    emit themeChanged(m_current);
    return true;
}

ThemeConfig ThemeManager::currentTheme() const
{
    return m_current;
}

QStringList ThemeManager::availableThemes() const
{
    return { QStringLiteral("default"), QStringLiteral("dark") };
}

ThemeConfig ThemeManager::parseJson(const QJsonObject& json) const
{
    ThemeConfig cfg;
    cfg.name = json.value("name").toString(QStringLiteral("default"));
    cfg.displayBackground = parseColor(json, "displayBackground", QColor("#F5F5F5"));
    cfg.displayText = parseColor(json, "displayText", QColor("#212121"));
    cfg.expressionText = parseColor(json, "expressionText", QColor("#757575"));
    cfg.buttonBackground = parseColor(json, "buttonBackground", QColor("#FAFAFA"));
    cfg.buttonText = parseColor(json, "buttonText", QColor("#212121"));
    cfg.buttonHover = parseColor(json, "buttonHover", QColor("#E0E0E0"));
    cfg.buttonPressed = parseColor(json, "buttonPressed", QColor("#BDBDBD"));
    cfg.numberButtonBg = parseColor(json, "numberButtonBg", QColor("#FFFFFF"));
    cfg.numberButtonText = parseColor(json, "numberButtonText", QColor("#212121"));
    cfg.operatorButtonBg = parseColor(json, "operatorButtonBg", QColor("#FFF3E0"));
    cfg.operatorButtonText = parseColor(json, "operatorButtonText", QColor("#E65100"));
    cfg.equalsButtonBg = parseColor(json, "equalsButtonBg", QColor("#1565C0"));
    cfg.equalsButtonText = parseColor(json, "equalsButtonText", QColor("#FFFFFF"));
    cfg.functionButtonBg = parseColor(json, "functionButtonBg", QColor("#E8EAF6"));
    cfg.functionButtonText = parseColor(json, "functionButtonText", QColor("#283593"));
    cfg.memoryButtonBg = parseColor(json, "memoryButtonBg", QColor("#E0F2F1"));
    cfg.memoryButtonText = parseColor(json, "memoryButtonText", QColor("#00695C"));
    cfg.clearButtonBg = parseColor(json, "clearButtonBg", QColor("#FFEBEE"));
    cfg.clearButtonText = parseColor(json, "clearButtonText", QColor("#C62828"));
    cfg.fontFamily = json.value("fontFamily").toString(QStringLiteral("Segoe UI"));
    cfg.displayFontSize = json.value("displayFontSize").toInt(28);
    cfg.expressionFontSize = json.value("expressionFontSize").toInt(14);
    cfg.buttonFontSize = json.value("buttonFontSize").toInt(14);
    cfg.borderRadius = json.value("borderRadius").toInt(4);
    cfg.windowBackground = parseColor(json, "windowBackground", QColor("#FAFAFA"));
    return cfg;
}

QColor ThemeManager::parseColor(const QJsonObject& json, const QString& key, const QColor& fallback) const
{
    if (json.contains(key)) {
        return QColor(json.value(key).toString());
    }
    return fallback;
}

} // namespace kcalc

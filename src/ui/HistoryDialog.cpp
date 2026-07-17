#include "HistoryDialog.h"

#include <QVBoxLayout>
#include <QHBoxLayout>

namespace kcalc {

HistoryDialog::HistoryDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("\u5386\u53f2\u8bb0\u5f55")); // 历史记录
    resize(350, 400);

    m_listWidget = new QListWidget(this);

    m_clearButton = new QPushButton(QStringLiteral("\u6e05\u7a7a\u5386\u53f2"), this); // 清空历史
    m_closeButton = new QPushButton(QStringLiteral("\u5173\u95ed"), this); // 关闭

    QHBoxLayout* buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(m_clearButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_closeButton);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_listWidget, 1);
    mainLayout->addLayout(buttonLayout);

    connect(m_listWidget, &QListWidget::itemClicked,
            this, &HistoryDialog::onItemClicked);
    connect(m_clearButton, &QPushButton::clicked,
            this, &HistoryDialog::onClearClicked);
    connect(m_closeButton, &QPushButton::clicked,
            this, &QDialog::close);
}

void HistoryDialog::refresh(const QVector<HistoryEntry>& entries)
{
    m_listWidget->clear();

    for (const auto& entry : entries) {
        QString text = entry.expression + QStringLiteral(" = ") + entry.result;
        QListWidgetItem* item = new QListWidgetItem(text);
        item->setData(Qt::UserRole, entry.expression);
        item->setData(Qt::UserRole + 1, entry.result);
        m_listWidget->addItem(item);
    }
}

void HistoryDialog::applyTheme(const ThemeConfig& theme)
{
    QString style = QString(
        "QDialog { background-color: %1; }"
        "QListWidget { background-color: %2; color: %3; font-family: '%4'; font-size: %5pt; }"
    ).arg(theme.windowBackground.name(),
          theme.displayBackground.name(),
          theme.displayText.name(),
          theme.fontFamily)
     .arg(theme.expressionFontSize);

    setStyleSheet(style);

    m_clearButton->setStyleSheet(QString(
        "QPushButton { background-color: %1; color: %2; border: none; border-radius: %3px; "
        "font-family: '%4'; font-size: %5pt; padding: 6px 16px; }"
    ).arg(theme.clearButtonBg.name(), theme.clearButtonText.name())
     .arg(theme.borderRadius)
     .arg(theme.fontFamily)
     .arg(theme.buttonFontSize));

    m_closeButton->setStyleSheet(QString(
        "QPushButton { background-color: %1; color: %2; border: none; border-radius: %3px; "
        "font-family: '%4'; font-size: %5pt; padding: 6px 16px; }"
    ).arg(theme.buttonBackground.name(), theme.buttonText.name())
     .arg(theme.borderRadius)
     .arg(theme.fontFamily)
     .arg(theme.buttonFontSize));
}

void HistoryDialog::onItemClicked(QListWidgetItem* item)
{
    QString expr = item->data(Qt::UserRole).toString();
    QString res = item->data(Qt::UserRole + 1).toString();
    emit entrySelected(expr, res);
}

void HistoryDialog::onClearClicked()
{
    emit clearRequested();
}

} // namespace kcalc

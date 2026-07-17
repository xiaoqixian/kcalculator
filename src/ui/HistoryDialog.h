#pragma once

#include <QDialog>
#include <QListWidget>
#include <QPushButton>
#include <QVector>

#include "HistoryEntry.h"
#include "ThemeConfig.h"

namespace kcalc {

class HistoryDialog : public QDialog {
    Q_OBJECT

public:
    explicit HistoryDialog(QWidget* parent = nullptr);

    void refresh(const QVector<HistoryEntry>& entries);
    void applyTheme(const ThemeConfig& theme);

signals:
    void entrySelected(const QString& expression, const QString& result);
    void clearRequested();

private slots:
    void onItemClicked(QListWidgetItem* item);
    void onClearClicked();

private:
    QListWidget* m_listWidget;
    QPushButton* m_clearButton;
    QPushButton* m_closeButton;
};

} // namespace kcalc

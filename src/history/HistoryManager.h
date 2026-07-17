#pragma once

#include <QObject>
#include <QVector>

#include "Constants.h"
#include "HistoryEntry.h"

namespace kcalc {

class HistoryManager : public QObject {
    Q_OBJECT

public:
    explicit HistoryManager(QObject *parent = nullptr);

    void addEntry(const QString &expression, const QString &result);
    QVector<HistoryEntry> getRecent(int count = 20) const;
    void clear();

    int count() const;
    const HistoryEntry *lastEntry() const;

signals:
    void historyChanged();

private:
    QVector<HistoryEntry> m_entries;
    int m_maxEntries;
};

} // namespace kcalc

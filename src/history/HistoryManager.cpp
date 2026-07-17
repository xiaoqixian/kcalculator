#include "HistoryManager.h"

#include <algorithm>

namespace kcalc {

HistoryManager::HistoryManager(QObject *parent)
    : QObject(parent)
    , m_maxEntries(kMaxHistoryEntries)
{
}

void HistoryManager::addEntry(const QString &expression, const QString &result)
{
    HistoryEntry entry;
    entry.expression = expression;
    entry.result = result;
    entry.timestamp = QDateTime::currentDateTime();

    m_entries.append(entry);

    while (m_entries.size() > m_maxEntries)
        m_entries.removeFirst();

    emit historyChanged();
}

QVector<HistoryEntry> HistoryManager::getRecent(int count) const
{
    if (count <= 0)
        return {};

    const int total = m_entries.size();
    const int start = qMax(0, total - count);
    const int actualCount = total - start;

    QVector<HistoryEntry> result(actualCount);
    std::copy(m_entries.begin() + start, m_entries.end(), result.begin());
    return result;
}

void HistoryManager::clear()
{
    m_entries.clear();
    emit historyChanged();
}

int HistoryManager::count() const
{
    return m_entries.size();
}

const HistoryEntry *HistoryManager::lastEntry() const
{
    if (m_entries.isEmpty())
        return nullptr;
    return &m_entries.last();
}

} // namespace kcalc

#pragma once

#include <QDateTime>
#include <QString>

namespace kcalc {

struct HistoryEntry {
    QString expression;
    QString result;
    QDateTime timestamp;
};

} // namespace kcalc

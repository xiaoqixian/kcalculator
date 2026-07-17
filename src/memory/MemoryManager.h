#pragma once

#include <QObject>
#include <QPair>

#include "CalcError.h"
#include "Constants.h"

namespace kcalc {

class MemoryManager : public QObject {
    Q_OBJECT

public:
    explicit MemoryManager(QObject *parent = nullptr);

    void store(double value);
    double recall() const;
    QPair<double, CalcError> recallWithError() const;
    void add(double value);
    void subtract(double value);
    void clear();

    bool hasValue() const;
    double value() const;

signals:
    void memoryChanged(double value, bool hasValue);

private:
    double m_value;
    bool m_hasValue;
};

} // namespace kcalc

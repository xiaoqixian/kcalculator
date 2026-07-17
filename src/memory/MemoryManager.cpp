#include "MemoryManager.h"

namespace kcalc {

MemoryManager::MemoryManager(QObject *parent)
    : QObject(parent)
    , m_value(kMemoryDefault)
    , m_hasValue(false)
{
}

void MemoryManager::store(double value)
{
    m_value = value;
    m_hasValue = true;
    emit memoryChanged(m_value, m_hasValue);
}

double MemoryManager::recall() const
{
    if (!m_hasValue)
        return 0.0;
    return m_value;
}

QPair<double, CalcError> MemoryManager::recallWithError() const
{
    if (!m_hasValue)
        return qMakePair(0.0, CalcError(ErrorCode::MemoryEmpty, QStringLiteral("内存为空")));
    return qMakePair(m_value, CalcError::ok());
}

void MemoryManager::add(double value)
{
    if (!m_hasValue)
        m_value = 0.0;
    m_value += value;
    m_hasValue = true;
    emit memoryChanged(m_value, m_hasValue);
}

void MemoryManager::subtract(double value)
{
    if (!m_hasValue)
        m_value = 0.0;
    m_value -= value;
    m_hasValue = true;
    emit memoryChanged(m_value, m_hasValue);
}

void MemoryManager::clear()
{
    m_value = 0.0;
    m_hasValue = false;
    emit memoryChanged(m_value, m_hasValue);
}

bool MemoryManager::hasValue() const
{
    return m_hasValue;
}

double MemoryManager::value() const
{
    return m_value;
}

} // namespace kcalc

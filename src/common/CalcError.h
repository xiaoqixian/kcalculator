#pragma once

#include <QString>

#include "ErrorCode.h"

namespace kcalc {

class CalcError {
public:
    CalcError() : m_code(ErrorCode::None) {}
    explicit CalcError(ErrorCode code, const QString& message, int position = -1)
        : m_code(code), m_message(message), m_position(position) {}

    ErrorCode code() const { return m_code; }
    QString message() const { return m_message; }
    int position() const { return m_position; }

    bool isOk() const { return m_code == ErrorCode::None; }
    bool isError() const { return m_code != ErrorCode::None; }

    QString toString() const {
        if (isOk()) return QStringLiteral("OK");
        if (m_position >= 0)
            return QStringLiteral("[%1] %2 (pos=%3)").arg(static_cast<int>(m_code)).arg(m_message).arg(m_position);
        return QStringLiteral("[%1] %2").arg(static_cast<int>(m_code)).arg(m_message);
    }

    static CalcError ok() { return CalcError(); }

private:
    ErrorCode m_code = ErrorCode::None;
    QString m_message;
    int m_position = -1;
};

} // namespace kcalc

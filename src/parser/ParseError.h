#pragma once

#include <QString>

#include "../common/ErrorCode.h"

namespace kcalc {

struct ParseError {
    ErrorCode code = ErrorCode::None;
    int position = -1;
    QString detail;
};

} // namespace kcalc

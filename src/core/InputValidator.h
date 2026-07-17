#pragma once

#include "../common/CalcError.h"
#include "InputAction.h"
#include "InputContext.h"

namespace kcalc {

class InputValidator {
public:
    CalcError validate(InputAction action, const InputContext& context);
};

} // namespace kcalc

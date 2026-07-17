#pragma once

#include <QPair>
#include <QVector>

#include "../common/CalcError.h"
#include "Token.h"
#include "TokenType.h"

namespace kcalc {

class ExpressionEvaluator {
public:
    QPair<double, CalcError> evaluate(const QVector<Token>& rpnTokens);

private:
    QPair<double, CalcError> applyOperator(const Token& op, double a, double b);

    QPair<double, CalcError> applyUnaryOp(const Token& op, double a);
};

} // namespace kcalc

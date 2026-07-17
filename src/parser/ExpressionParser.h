#pragma once

#include <QPair>
#include <QVector>

#include "../common/CalcError.h"
#include "Token.h"
#include "TokenType.h"

namespace kcalc {

class ExpressionParser {
public:
    QVector<Token> parse(const QString& expression);

    QPair<QVector<Token>, CalcError> parseWithError(const QString& expression);

private:
    QVector<Token> tokenize(const QString& expression, CalcError& error);

    QVector<Token> toRPN(const QVector<Token>& infixTokens, CalcError& error);
};

} // namespace kcalc

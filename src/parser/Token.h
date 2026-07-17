#pragma once

#include <QString>

#include "TokenType.h"

namespace kcalc {

struct Token {
    TokenType type = TokenType::Number;
    QString value;
    int position = 0;

    Token() = default;
    Token(TokenType t, const QString& v, int p)
        : type(t), value(v), position(p) {}
};

} // namespace kcalc

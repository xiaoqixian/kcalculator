#pragma once

namespace kcalc {

enum class ErrorCode {
    None = 0,

    // 输入校验错误
    EmptyExpression,
    ConsecutiveOperators,
    ConsecutiveDots,
    UnmatchedParenthesis,
    InputTooLong,
    InvalidCharacter,

    // 数学错误
    DivisionByZero,
    Overflow,
    NegativeSquareRoot,
    ReciprocalOfZero,

    // 内存错误
    MemoryEmpty,

    // 解析错误
    ParseError,
    UnknownOperator,
};

} // namespace kcalc

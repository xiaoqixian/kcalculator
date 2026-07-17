#include "ExpressionParser.h"

#include <QStack>

#include "../common/ErrorCode.h"

namespace kcalc {

QVector<Token> ExpressionParser::parse(const QString& expression)
{
    auto result = parseWithError(expression);
    return result.first;
}

QPair<QVector<Token>, CalcError> ExpressionParser::parseWithError(const QString& expression)
{
    CalcError error;
    QVector<Token> tokens = tokenize(expression, error);
    if (error.isError()) {
        return {{}, error};
    }

    tokens = toRPN(tokens, error);
    if (error.isError()) {
        return {{}, error};
    }

    return {tokens, CalcError::ok()};
}

QVector<Token> ExpressionParser::tokenize(const QString& expression, CalcError& error)
{
    QVector<Token> tokens;
    int i = 0;
    const int len = expression.length();

    while (i < len) {
        QChar ch = expression[i];

        // 跳过空白字符
        if (ch.isSpace()) {
            ++i;
            continue;
        }

        // 数字
        if (ch.isDigit() || ch == QLatin1Char('.')) {
            int start = i;
            while (i < len && (expression[i].isDigit() || expression[i] == QLatin1Char('.'))) {
                ++i;
            }
            tokens.append(Token(TokenType::Number, expression.mid(start, i - start), start));
            continue;
        }

        // 字母开头的一元运算符关键字
        if (ch.isLetter()) {
            int start = i;
            while (i < len && expression[i].isLetter()) {
                ++i;
            }
            QString word = expression.mid(start, i - start).toLower();
            if (word == QStringLiteral("sqrt") || word == QStringLiteral("sqr") || word == QStringLiteral("neg")) {
                tokens.append(Token(TokenType::UnaryOp, word, start));
            } else {
                error = CalcError(ErrorCode::UnknownOperator,
                    QStringLiteral("未知的运算符: ") + word, start);
                return tokens;
            }
            continue;
        }

        // 百分号
        if (ch == QLatin1Char('%')) {
            tokens.append(Token(TokenType::UnaryOp, QStringLiteral("%"), i));
            ++i;
            continue;
        }

        // 倒数字符 "1/x" 可能以 '/' 开头？不，"1/x" 是多字符。单独处理 "/" 作为除法运算符。
        // "1/x" 在解析时由特定模式识别，这里将 '/' 作为普通运算符处理。

        // 运算符
        if (ch == QLatin1Char('+') || ch == QLatin1Char('-') ||
            ch == QLatin1Char('*') || ch == QLatin1Char('/')) {
            tokens.append(Token(TokenType::Operator, QString(ch), i));
            ++i;
            continue;
        }

        // 括号
        if (ch == QLatin1Char('(')) {
            tokens.append(Token(TokenType::LeftParen, QStringLiteral("("), i));
            ++i;
            continue;
        }
        if (ch == QLatin1Char(')')) {
            tokens.append(Token(TokenType::RightParen, QStringLiteral(")"), i));
            ++i;
            continue;
        }

        // 非法字符
        error = CalcError(ErrorCode::InvalidCharacter,
            QStringLiteral("无效字符: ") + ch, i);
        return tokens;
    }

    return tokens;
}

static int precedence(const Token& tok)
{
    if (tok.type == TokenType::Operator) {
        if (tok.value == QStringLiteral("+") || tok.value == QStringLiteral("-"))
            return 1;
        if (tok.value == QStringLiteral("*") || tok.value == QStringLiteral("/"))
            return 2;
    }
    if (tok.type == TokenType::UnaryOp)
        return 3;
    return 0;
}

QVector<Token> ExpressionParser::toRPN(const QVector<Token>& infixTokens, CalcError& error)
{
    QVector<Token> output;
    QStack<Token> opStack;

    for (const Token& tok : infixTokens) {
        switch (tok.type) {
        case TokenType::Number:
            output.append(tok);
            break;

        case TokenType::UnaryOp:
            opStack.push(tok);
            break;

        case TokenType::LeftParen:
            opStack.push(tok);
            break;

        case TokenType::RightParen: {
            bool foundLeft = false;
            while (!opStack.isEmpty()) {
                Token top = opStack.pop();
                if (top.type == TokenType::LeftParen) {
                    foundLeft = true;
                    break;
                }
                output.append(top);
            }
            if (!foundLeft) {
                error = CalcError(ErrorCode::UnmatchedParenthesis,
                    QStringLiteral("括号不匹配: 多余的右括号"), tok.position);
                return output;
            }
            break;
        }

        case TokenType::Operator: {
            while (!opStack.isEmpty()) {
                const Token& top = opStack.top();
                if (top.type == TokenType::LeftParen)
                    break;
                if (precedence(top) >= precedence(tok)) {
                    output.append(opStack.pop());
                } else {
                    break;
                }
            }
            opStack.push(tok);
            break;
        }
        }
    }

    // 弹出剩余运算符
    while (!opStack.isEmpty()) {
        Token top = opStack.pop();
        if (top.type == TokenType::LeftParen) {
            error = CalcError(ErrorCode::UnmatchedParenthesis,
                QStringLiteral("括号不匹配: 多余的左括号"), top.position);
            return output;
        }
        output.append(top);
    }

    return output;
}

} // namespace kcalc

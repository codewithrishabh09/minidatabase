#pragma once

#include <string>

namespace minidatabase {

enum class TokenType {
    CREATE,
    TABLE,
    INSERT,
    INTO,
    VALUES,
    SELECT,
    FROM,

    INT,
    STRING,

    IDENTIFIER,
    NUMBER,
    STRING_LITERAL,

    LEFT_PAREN,
    RIGHT_PAREN,
    COMMA,
    SEMICOLON,
    EQUALS,

    END_OF_INPUT,
    UNKNOWN
};

struct Token {
    TokenType type;
    std::string lexeme;
};

}  // namespace minidatabase
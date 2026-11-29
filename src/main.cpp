#include <iostream>
#include <string>

#include "minidatabase/parser/lexer.h"

namespace {

const char* token_name(minidatabase::TokenType type) {
    using minidatabase::TokenType;

    switch (type) {
        case TokenType::CREATE: return "CREATE";
        case TokenType::TABLE: return "TABLE";
        case TokenType::INSERT: return "INSERT";
        case TokenType::INTO: return "INTO";
        case TokenType::VALUES: return "VALUES";
        case TokenType::SELECT: return "SELECT";
        case TokenType::FROM: return "FROM";
        case TokenType::INT: return "INT";
        case TokenType::STRING: return "STRING";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::NUMBER: return "NUMBER";
        case TokenType::STRING_LITERAL: return "STRING_LITERAL";
        case TokenType::LEFT_PAREN: return "LEFT_PAREN";
        case TokenType::RIGHT_PAREN: return "RIGHT_PAREN";
        case TokenType::COMMA: return "COMMA";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::EQUALS: return "EQUALS";
        case TokenType::END_OF_INPUT: return "END_OF_INPUT";
        case TokenType::UNKNOWN: return "UNKNOWN";
        default: return "OTHER";
    }
}

}  // namespace

int main() {
    using namespace minidatabase;

    const std::string sql =
        "CREATE TABLE users (id INT, name STRING);";

    Lexer lexer(sql);

    const auto tokens = lexer.tokenize();

    for (const Token& token : tokens) {
        std::cout
            << token_name(token.type)
            << "  '"
            << token.lexeme
            << "'\n";
    }

    return 0;
}
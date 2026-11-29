#include "minidatabase/parser/parser.h"

#include <stdexcept>
#include <utility>

namespace minidatabase {

Parser::Parser(std::vector<Token> tokens)
    : position_(0),
      tokens_(std::move(tokens)) {}

const Token& Parser::current_token() const {
    if (position_ >= tokens_.size()) {
        throw std::runtime_error("Unexpected end of token stream");
    }

    return tokens_[position_];
}

bool Parser::check(TokenType type) const {
    return current_token().type == type;
}

const Token& Parser::consume(
    TokenType type,
    const char* message
) {
    if (!check(type)) {
        throw std::runtime_error(message);
    }

    const Token& token = current_token();
    ++position_;

    return token;
}

bool Parser::match(TokenType type) {
    if (!check(type)) {
        return false;
    }

    ++position_;
    return true;
}

Statement Parser::parse() {
    if (check(TokenType::CREATE)) {
        return parse_create_table();
    }

    if (check(TokenType::INSERT)) {
        return parse_insert();
    }

    if (check(TokenType::SELECT)) {
        return parse_select();
    }

    throw std::runtime_error(
        "Expected CREATE, INSERT, or SELECT"
    );
}

Statement Parser::parse_create_table() {
    consume(
        TokenType::CREATE,
        "Expected CREATE"
    );

    consume(
        TokenType::TABLE,
        "Expected TABLE after CREATE"
    );

    const std::string table_name =
        consume(
            TokenType::IDENTIFIER,
            "Expected table name"
        ).lexeme;

    const auto columns = parse_column_definitions();

    match(TokenType::SEMICOLON);

    return CreateTableStatement{
        table_name,
        columns
    };
}

std::vector<ColumnDefinition> Parser::parse_column_definitions() {
    consume(
        TokenType::LEFT_PAREN,
        "Expected '(' after table name"
    );

    std::vector<ColumnDefinition> columns;

    while (!check(TokenType::RIGHT_PAREN)) {
        const std::string column_name =
            consume(
                TokenType::IDENTIFIER,
                "Expected column name"
            ).lexeme;

        DataType type;

        if (match(TokenType::INT)) {
            type = DataType::INT;
        } else if (match(TokenType::STRING)) {
            type = DataType::STRING;
        } else {
            throw std::runtime_error(
                "Expected column data type"
            );
        }

        columns.push_back({
            column_name,
            type
        });

        if (!match(TokenType::COMMA)) {
            break;
        }
    }

    consume(
        TokenType::RIGHT_PAREN,
        "Expected ')' after column definitions"
    );

    return columns;
}

Statement Parser::parse_insert() {
    consume(
        TokenType::INSERT,
        "Expected INSERT"
    );

    consume(
        TokenType::INTO,
        "Expected INTO after INSERT"
    );

    const std::string table_name =
        consume(
            TokenType::IDENTIFIER,
            "Expected table name after INTO"
        ).lexeme;

    consume(
        TokenType::VALUES,
        "Expected VALUES"
    );

    const auto values = parse_values();

    match(TokenType::SEMICOLON);

    return InsertStatement{
        table_name,
        values
    };
}

std::vector<std::string> Parser::parse_values() {
    consume(
        TokenType::LEFT_PAREN,
        "Expected '(' before VALUES"
    );

    std::vector<std::string> values;

    while (!check(TokenType::RIGHT_PAREN)) {
        if (check(TokenType::NUMBER) ||
            check(TokenType::STRING_LITERAL)) {

            values.push_back(
                current_token().lexeme
            );

            ++position_;
        } else {
            throw std::runtime_error(
                "Expected value"
            );
        }

        if (!match(TokenType::COMMA)) {
            break;
        }
    }

    consume(
        TokenType::RIGHT_PAREN,
        "Expected ')' after VALUES"
    );

    return values;
}

Statement Parser::parse_select() {
    consume(
        TokenType::SELECT,
        "Expected SELECT"
    );

    const auto columns = parse_select_columns();

    consume(
        TokenType::FROM,
        "Expected FROM after SELECT columns"
    );

    const std::string table_name =
        consume(
            TokenType::IDENTIFIER,
            "Expected table name after FROM"
        ).lexeme;

    match(TokenType::SEMICOLON);

    return SelectStatement{
        columns,
        table_name
    };
}

std::vector<std::string> Parser::parse_select_columns() {
    std::vector<std::string> columns;

    while (true) {
        columns.push_back(
            consume(
                TokenType::IDENTIFIER,
                "Expected column name"
            ).lexeme
        );

        if (!match(TokenType::COMMA)) {
            break;
        }
    }

    return columns;
}

}  // namespace minidatabase
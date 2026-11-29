#pragma once

#include <cstddef>
#include <vector>

#include "minidatabase/parser/ast.h"
#include "minidatabase/parser/token.h"

namespace minidatabase {

class Parser {
public:
    explicit Parser(std::vector<Token> tokens);

    Statement parse();

private:
    const Token& current_token() const;
    bool check(TokenType type) const;
    const Token& consume(TokenType type, const char* message);
    bool match(TokenType type);

    Statement parse_create_table();
    Statement parse_insert();
    Statement parse_select();

    std::vector<ColumnDefinition> parse_column_definitions();
    std::vector<std::string> parse_values();
    std::vector<std::string> parse_select_columns();

    std::size_t position_;
    std::vector<Token> tokens_;
};

}  // namespace minidatabase
#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "minidatabase/parser/token.h"

namespace minidatabase {

class Lexer {
public:
    explicit Lexer(std::string input);

    std::vector<Token> tokenize();

private:
    char current_char() const;
    bool is_at_end() const;

    void advance();
    void skip_whitespace();

    Token scan_identifier_or_keyword();
    Token scan_number();
    Token scan_string();

    TokenType keyword_type(const std::string& word) const;

    std::string input_;
    std::size_t position_;
};

}  // namespace minidatabase
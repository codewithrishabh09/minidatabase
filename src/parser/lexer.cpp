#include "minidatabase/parser/lexer.h"

#include <cctype>
#include <stdexcept>
#include <unordered_map>
#include <utility>

namespace minidatabase {

Lexer::Lexer(std::string input)
    : input_(std::move(input)),
      position_(0) {}

char Lexer::current_char() const {
    if (is_at_end()) {
        return '\0';
    }
    return input_[position_];
}

bool Lexer::is_at_end() const {
    return position_ >= input_.size();
}

void Lexer::advance() {
    if (!is_at_end()) {
        ++position_;
    }
}

void Lexer::skip_whitespace() {
    while (!is_at_end() &&
           std::isspace(static_cast<unsigned char>(current_char()))) {
        advance();
    }
}

TokenType Lexer::keyword_type(const std::string& word) const {
    static const std::unordered_map<std::string, TokenType> keywords = {
        {"CREATE", TokenType::CREATE},
        {"TABLE", TokenType::TABLE},
        {"INSERT", TokenType::INSERT},
        {"INTO", TokenType::INTO},
        {"VALUES", TokenType::VALUES},
        {"SELECT", TokenType::SELECT},
        {"FROM", TokenType::FROM},
        {"INT", TokenType::INT},
        {"STRING", TokenType::STRING}
    };

    const auto iterator = keywords.find(word);
    if (iterator == keywords.end()) {
        return TokenType::IDENTIFIER;
    }
    return iterator->second;
}

Token Lexer::scan_identifier_or_keyword() {
    const std::size_t start = position_;

    while (!is_at_end() &&
           (std::isalnum(static_cast<unsigned char>(current_char())) ||
            current_char() == '_')) {
        advance();
    }

    const std::string word = input_.substr(start, position_ - start);

    std::string normalized_word = word;
    for (char& character : normalized_word) {
        character = static_cast<char>(
            std::toupper(static_cast<unsigned char>(character)));
    }

    return {keyword_type(normalized_word), word};
}

Token Lexer::scan_number() {
    const std::size_t start = position_;

    while (!is_at_end() &&
           std::isdigit(static_cast<unsigned char>(current_char()))) {
        advance();
    }

    return {TokenType::NUMBER, input_.substr(start, position_ - start)};
}

Token Lexer::scan_string() {
    const char quote = current_char();
    advance();

    const std::size_t start = position_;

    while (!is_at_end() && current_char() != quote) {
        advance();
    }

    if (is_at_end()) {
        throw std::runtime_error("Unterminated string literal");
    }

    const std::string value = input_.substr(start, position_ - start);
    advance();

    return {TokenType::STRING_LITERAL, value};
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (!is_at_end()) {
        skip_whitespace();

        if (is_at_end()) {
            break;
        }

        const char character = current_char();

        if (std::isalpha(static_cast<unsigned char>(character)) ||
            character == '_') {
            tokens.push_back(scan_identifier_or_keyword());
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(character))) {
            tokens.push_back(scan_number());
            continue;
        }

        switch (character) {
            case '\'':
            case '"':
                tokens.push_back(scan_string());
                break;
            case '(':
                tokens.push_back({TokenType::LEFT_PAREN, "("});
                advance();
                break;
            case ')':
                tokens.push_back({TokenType::RIGHT_PAREN, ")"});
                advance();
                break;
            case ',':
                tokens.push_back({TokenType::COMMA, ","});
                advance();
                break;
            case ';':
                tokens.push_back({TokenType::SEMICOLON, ";"});
                advance();
                break;
            case '=':
                tokens.push_back({TokenType::EQUALS, "="});
                advance();
                break;
            default:
                tokens.push_back({TokenType::UNKNOWN, std::string(1, character)});
                advance();
                break;
        }
    }

    tokens.push_back({TokenType::END_OF_INPUT, ""});
    return tokens;
}

}  // namespace minidatabase
#include "tokenizer.hpp"

#include <iostream>
#include <vector>
#include <cctype>
#include <cstdlib>


std::optional<char> Tokenizer::peek(size_t offset) const {
    if (ch_index + offset < src_string.length()) {
        return src_string.at(ch_index + offset);
    }
    return {};
}

char Tokenizer::consume() {
    char curr_char = src_string.at(ch_index);
    ch_index++;
    return curr_char;
}


std::vector<Token> Tokenizer::tokenize() {
    std::vector<Token> tokens;
    std::string buf;

    while (peek().has_value()) {
        if (isalpha(static_cast<unsigned char>(peek().value()))) {
            while (peek().has_value() && isalnum(static_cast<unsigned char>(peek().value()))) {
                buf.push_back(peek().value());
                consume();
            }

            if (buf == "return") {
                tokens.push_back({.type = TokenType::_return});
            } else {
                std::cerr << "Unknown word" << std::endl;
                exit(EXIT_FAILURE);
            }
            buf.clear();
        } else if (isdigit(static_cast<unsigned char>(peek().value()))) {
            while (peek().has_value() && isdigit(static_cast<unsigned char>(peek().value()))) {
                buf.push_back(peek().value());
                consume();
            }

            tokens.push_back({.type = TokenType::int_lit, .value = buf});
            buf.clear();
        } else if (peek().value() == ';') {
            tokens.push_back({.type = TokenType::semi});
            consume();
        } else if (peek().value() == '+') {
            tokens.push_back({.type = TokenType::plus});
            consume();
        } else if (peek().value() == '-') {
            tokens.push_back({.type = TokenType::minus});
            consume();
        } else if (isspace(static_cast<unsigned char>(peek().value()))) {
            consume();
        } else {
            std::cerr << "Unexpected symbol" << std::endl;
            exit(EXIT_FAILURE);
        }
    }


    return tokens;
}

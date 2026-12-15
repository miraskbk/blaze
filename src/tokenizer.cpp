#include "tokenizer.hpp"

#include <iostream>
#include <vector>

std::vector<Token> tokenize(const std::string &str) {
    std::vector<Token> tokens;
    std::string buf;

    for (size_t i = 0; i < str.length(); i++) {
        unsigned char c = str.at(i);


        if (isalpha(c)) {
            while (i < str.length() && isalnum(static_cast<unsigned char>(str.at(i)))) {
                buf.push_back(str.at(i));
                i++;
            }
            i--;

            if (buf == "return") {
                tokens.push_back({.type = TokenType::_return});
            } else {
                std::cerr << "Unknown word: " << buf << std::endl;
                exit(EXIT_FAILURE);
            }
            buf.clear();
        } else if (isdigit(c)) {
            while (i < str.length() && isdigit(static_cast<unsigned char>(str.at(i)))) {
                buf.push_back(str.at(i));
                i++;
            }
            i--;


            tokens.push_back({.type = TokenType::int_lit, .value = buf});
            buf.clear();
        } else if (c == ';') {
            tokens.push_back({.type = TokenType::semi});
        } else if (isspace(c)) {
            continue;
        } else {
            std::cerr << "Unexpected symbol: " << c << std::endl;
            exit(EXIT_FAILURE);
        }
    }


    return tokens;
}

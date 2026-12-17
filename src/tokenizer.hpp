#pragma once
#include <optional>
#include <vector>
#include <string>


enum class TokenType {
    _return,
    int_lit,
    semi,
    plus,
    minus
};

struct Token {
    TokenType type;
    std::optional<std::string> value;
};

class Tokenizer {
public:
    explicit Tokenizer(std::string src)
        : src_string(std::move(src)) {
    }


    std::vector<Token> tokenize();

private:
    std::string src_string;
    size_t ch_index = 0;

    [[nodiscard]] std::optional<char> peek(size_t offset = 0) const;

    char consume();
};

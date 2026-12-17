#pragma once
#include "tokenizer.hpp"
#include <vector>

//<program> -> <statement>
//<statement> -> "return" <expression> ";"
//<expression> -> <int>
struct NodeExpr {
    std::string int_val;
};

struct NodeStmt {
    NodeExpr expr;
};

struct NodeProgram {
    NodeStmt stmt;
};

class Parser {
public:
    explicit Parser(std::vector<Token> src)
        : src_tokens(std::move(src)) {
    }

    NodeProgram parse();

private:
    std::vector<Token> src_tokens;
    size_t tok_index = 0;

    [[nodiscard]] std::optional<Token> peek(size_t offset = 0) const;

    Token consume();


    NodeStmt parse_stmt();

    NodeExpr parse_expr();
};

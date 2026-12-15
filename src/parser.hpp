#pragma once
#include "tokenizer.hpp"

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


NodeProgram parse(const std::vector<Token> &tokens);

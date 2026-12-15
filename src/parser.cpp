#include "parser.hpp"
#include "tokenizer.hpp"

#include <iostream>
#include <cstdlib>
#include <string>
#include <vector>


NodeProgram parse(const std::vector<Token> &tokens) {
    if (tokens.size() != 3) {
        std::cerr << "Expected 3 tokens" << std::endl;
        exit(EXIT_FAILURE);
    }
    if (tokens.at(0).type != TokenType::_return || tokens.at(1).type != TokenType::int_lit || tokens.at(2).type !=
        TokenType::semi) {
        std::cerr << "Unexpected behaviour: not matched" << std::endl;
        exit(EXIT_FAILURE);
    }
    NodeExpr expr;
    expr.int_val = tokens.at(1).value.value();

    NodeStmt stmt;
    stmt.expr = expr;

    NodeProgram program;
    program.stmt = stmt;

    return program;
}

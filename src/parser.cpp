#include "parser.hpp"
#include "tokenizer.hpp"

#include <iostream>
#include <cstdlib>
#include <string>
#include <vector>


std::optional<Token> Parser::peek(size_t offset) const {
    if (tok_index + offset < src_tokens.size()) {
        return src_tokens.at(tok_index + offset);
    }
    return {};
}

Token Parser::consume() {
    Token curr_token = src_tokens.at(tok_index);
    tok_index++;
    return curr_token;
}


NodeExpr Parser::parse_expr() {
    if (peek().has_value() && peek().value().type == TokenType::int_lit) {
        auto int_token = consume();
        NodeExpr expr;
        expr.int_val = int_token.value.value();
        return expr;
    } else {
        std::cerr << "Expected integer" << std::endl;
        exit(EXIT_FAILURE);
    }
}

NodeStmt Parser::parse_stmt() {
    NodeStmt stmt;

    if (peek().has_value() && peek().value().type == TokenType::_return) {
        consume();

        stmt.expr = parse_expr();

        if (peek().has_value() && peek().value().type == TokenType::semi) {
            consume();
        } else {
            std::cerr << "Expected ;" << std::endl;
            exit(EXIT_FAILURE);
        }
    } else {
        std::cerr << "Expected return" << std::endl;
        exit(EXIT_FAILURE);
    }
    return stmt;
}


NodeProgram Parser::parse() {
    NodeProgram program;

    auto const stmt = parse_stmt();

    if (!peek().has_value()) {
        program.stmt = stmt;
    } else {
        std::cerr << "Unexpected token " << std::endl;
        exit(EXIT_FAILURE);
    }
    return program;
}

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

NodeExpr Parser::parse_int_lit() {
    if (!peek().has_value() || peek().value().type != TokenType::int_lit) {
        std::cerr << "Expected integer" << std::endl;
        exit(EXIT_FAILURE);
    }
    auto int_token = consume();

    NodeIntLit int_value;
    int_value.int_val = int_token.value.value();

    NodeExpr expr;
    expr.var = std::move(int_value);

    return expr;
}


NodeExpr Parser::parse_expr() {
    NodeExpr expr = parse_int_lit();

    while (peek().has_value() && (peek().value().type == TokenType::plus || peek().value().type == TokenType::minus)) {
        auto oper_type = consume();
        NodeExpr rhs = parse_int_lit();

        NodeBinExpr node_bin_expr;
        if (oper_type.type == TokenType::plus) {
            node_bin_expr.oper = BinOper::add;
        } else {
            node_bin_expr.oper = BinOper::sub;
        }
        node_bin_expr.lhs = std::make_unique<NodeExpr>(std::move(expr));
        node_bin_expr.rhs = std::make_unique<NodeExpr>(std::move(rhs));

        expr.var = std::move(node_bin_expr);
    }

    return expr;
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
        std::cerr << "Expected 'return'" << std::endl;
        exit(EXIT_FAILURE);
    }
    return stmt;
}


NodeProgram Parser::parse() {
    NodeProgram program;

    auto stmt = parse_stmt();

    if (!peek().has_value()) {
        program.stmt = std::move(stmt);
    } else {
        std::cerr << "Unexpected token " << std::endl;
        exit(EXIT_FAILURE);
    }
    return program;
}

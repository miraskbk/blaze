#pragma once
#include <memory>
#include <variant>
#include <vector>

#include "tokenizer.hpp"


struct NodeExpr;



enum class BinOper {
    add,
    sub
};




struct NodeIntLit {
    std::string int_val;
};

struct NodeBinExpr {
    BinOper oper;
    std::unique_ptr<NodeExpr> lhs;
    std::unique_ptr<NodeExpr> rhs;
};


struct NodeExpr {
    std::variant<NodeIntLit, NodeBinExpr> var;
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

    NodeExpr parse_int_lit();
};

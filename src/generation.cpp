#include <iostream>
#include <fstream>
#include <sstream>
#include <variant>

#include "tokenizer.hpp"
#include "parser.hpp"


static void gen_expr(const NodeExpr &expr, std::stringstream &out) {
    if (std::holds_alternative<NodeIntLit>(expr.var)) {
        const auto &int_value = std::get<NodeIntLit>(expr.var);
        out << "    mov x0, #" << int_value.int_val << "\n";
    } else if (std::holds_alternative<NodeBinExpr>(expr.var)) {
        const auto &bin_expr = std::get<NodeBinExpr>(expr.var);
        gen_expr(*bin_expr.lhs, out);
        out << "    str x0, [sp, #-16]!" << "\n";
        gen_expr(*bin_expr.rhs, out);
        out << "    ldr x1, [sp], #16" << "\n";
        switch (bin_expr.oper) {
            case BinOper::add:
                out << "    add x0, x0, x1" << "\n";
                break;

            case BinOper::sub:
                out << "    sub x0, x1, x0" << "\n";
                break;
        }
    }
}


std::string generate(const NodeProgram &parse_tree) {
    std::stringstream asm_output;
    asm_output << ".global _main" << "\n";
    asm_output << ".align 2" << "\n";
    asm_output << "_main:" << "\n";

    gen_expr(parse_tree.stmt.expr, asm_output);
    asm_output << "    ret" << "\n";
    return asm_output.str();
}

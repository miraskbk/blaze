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
    } else if (std::holds_alternative<NodeAdd>(expr.var)) {
        const auto &add = std::get<NodeAdd>(expr.var);
        gen_expr(*add.lhs, out);
        out << "    str x0, [sp, #-16]!" << "\n";
        gen_expr(*add.rhs, out);
        out << "    ldr x1, [sp], #16" << "\n";
        out << "    add x0, x0, x1" << "\n";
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

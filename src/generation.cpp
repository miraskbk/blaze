#include <iostream>
#include <fstream>
#include <sstream>
#include "tokenizer.hpp"
#include "parser.hpp"

std::string generate(const NodeProgram& parse_tree) {
    std::stringstream asm_output;
    asm_output << ".global _main" << "\n";
    asm_output << ".align 2" << "\n";
    asm_output << "_main:" << "\n";
    asm_output << "    mov x0, #" << parse_tree.stmt.expr.int_val << "\n";
    asm_output << "    mov x16, #1" << "\n";
    asm_output << "    svc #0x80" << "\n";
    return asm_output.str();
}

#include <iostream>
#include <fstream>
#include <sstream>
#include "tokenizer.hpp"


std::string generate(const std::vector<Token> &tokens) {
    if (tokens.size() == 3) {
        if (tokens.at(0).type == TokenType::_return && tokens.at(1).type == TokenType::int_lit && tokens.at(2).type ==
            TokenType::semi) {
            std::stringstream asm_output;
            asm_output << ".global _main" << "\n";
            asm_output << ".align 2" << "\n";
            asm_output << "_main:" << "\n";
            asm_output << "    mov x0, #" << tokens.at(1).value.value() << "\n";
            asm_output << "    mov x16, #1" << "\n";
            asm_output << "    svc #0x80" << "\n";
            return asm_output.str();
        } else {
            std::cerr << "Unexpected behaviour, not matched" << std::endl;
            exit(EXIT_FAILURE);
        }
    } else {
        std::cerr << "Size overflow" << std::endl;
        exit(EXIT_FAILURE);
    }
}

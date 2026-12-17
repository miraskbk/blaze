#include "tokenizer.hpp"
#include "generation.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <sys/wait.h>

#include "parser.hpp"

int main(int argc, const char **argv) {
    if (argc != 2) {
        std::cerr << "Incorrect usage. Correct usage is..." << std::endl;
        std::cerr << "blaze <input.bz>" << std::endl;
        return EXIT_FAILURE;
    }

    //getting file input to string
    std::fstream input(argv[1], std::ios::in);

    //check if file exists
    if (!input.is_open()) {
        std::cerr << "Cannot open " << argv[1] << std::endl;
        return EXIT_FAILURE;
    }

    std::stringstream contents_stream;
    contents_stream << input.rdbuf();
    input.close();

    //getting tokens
    std::string contents = contents_stream.str();

    Tokenizer tokenizer(contents);
    auto tokens = tokenizer.tokenize();

    //calling parser to get AST
    Parser parser(tokens);
    auto program = parser.parse();

    //assembly to the terminal
    std::string output_asm = generate(program);
    std::cout << output_asm << std::endl;
    std::ofstream file_asm("out.s");
    file_asm << output_asm;
    file_asm.close();


    //combining asm output with executing

    if (not std::system(nullptr)) {
        std::cerr << "The command processor not found\n";
        return EXIT_FAILURE;
    }

    std::cout << "Executing...\n" << std::flush;
    int clang_code = std::system("clang ./out.s -o out");
    if (clang_code != 0) {
        std::cerr << "Clang command failed" << std::endl;
        return EXIT_FAILURE;
    }

    int outputfile_code = std::system("./out");
    if (WIFEXITED(outputfile_code)) {
        std::cout << "Exit code: " << WEXITSTATUS(outputfile_code) << std::endl;
    } else if (WIFSIGNALED(outputfile_code)) {
        std::cerr << "Program crashed with signal " << WTERMSIG(outputfile_code) << std::endl;
    }


    return EXIT_SUCCESS;
}

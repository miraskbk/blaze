#include "tokenizer.hpp"
#include "generation.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <sys/wait.h>

int main(int argc, const char **argv) {
    if (argc != 2) {
        std::cerr << "Incorrect usage. Correct usage is..." << std::endl;
        std::cerr << "blaze <input.bz>" << std::endl;
        return EXIT_FAILURE;
    }

    //getting file input to string
    std::fstream input(argv[1], std::ios::in);

    if (!input.is_open()) {
        std::cerr << "Cannot open " << argv[1] << std::endl;
        return EXIT_FAILURE;
    }

    std::stringstream contents_stream;
    contents_stream << input.rdbuf();
    input.close();

    //getting tokens
    std::string contents = contents_stream.str();
    auto tokens = tokenize(contents);

    //assembly to the terminal
    std::string output_asm = generate(tokens);
    std::cout << output_asm << std::endl;
    std::ofstream file_asm("test1.s");
    file_asm << output_asm;
    file_asm.close();

    if (not std::system(nullptr)) {
        std::cerr << "The command processor not found\n";
        return EXIT_FAILURE;
    }

    std::cout << "Executing...\n" << std::flush;
    int clang_code = std::system("clang ./test1.s -o test1");
    if (clang_code != 0) {
        std::cerr << "Clang command failed" << std::endl;
        return EXIT_FAILURE;
    }

    int outputfile_code = std::system("./test1");
    if (WIFEXITED(outputfile_code)) {
        std::cout << "Exit code: " << WEXITSTATUS(outputfile_code) << std::endl;
    } else if (WIFSIGNALED(outputfile_code)) {
        std::cerr << "Program crashed with signal " << WTERMSIG(outputfile_code) << std::endl;
    }


    return EXIT_SUCCESS;
}

#include <iostream>
#include "tokenizer.hpp"
#include <fstream>
#include <sstream>
#include <cstdlib>
#include "generation.hpp"

int main(int argc, const char **argv) {
    if (argc != 2) {
        std::cerr << "Incorrect usage. Correct usage is..." << std::endl;
        std::cerr << "blaze <input.bz>" << std::endl;
        return EXIT_FAILURE;
    }


    std::fstream input(argv[1], std::ios::in);
    std::stringstream contents_stream;
    contents_stream << input.rdbuf();
    input.close();


    std::string contents = contents_stream.str();
    auto tokens = tokenize(contents);

    //assembly to the terminal
    std::string output_asm = generate(tokens);
    std::cout << output_asm << std::endl;

    std::ofstream file_asm("test1.s");
    file_asm << output_asm;
    file_asm.close();


    return EXIT_SUCCESS;
}

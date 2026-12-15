#include <iostream>
#include "tokenizer.hpp"
#include <fstream>
#include <sstream>
#include <cstdlib>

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

    return EXIT_SUCCESS;
}

#include <iostream>
#include <sstream>
#include <vector>
#include <fstream>
#include <optional>

enum class TokenType {
    _return,
    int_lit,
    semi
};

struct Token {
    TokenType type;
    std::optional<std::string> value;
};

std::vector<Token> tokenize(const std::string& str) {
    if () {
        std::cerr << "Unexpected behaviour: empty file" << std::endl;
    }
    for (char c : str) {

    }
}


int main(int argc, const char** argv) {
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




    return EXIT_SUCCESS;
}

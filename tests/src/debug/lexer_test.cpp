#include "lexer.h"
#include <iostream>
#include <fstream>
#include <sstream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>" << std::endl;
        return 1;
    }
    
    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << argv[1] << std::endl;
        return 1;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string input = buffer.str();
    
    Lexer lexer(input);
    
    Token token = lexer.nextToken();
    while (token.type != Token::END_OF_FILE) {
        std::cout << "Type: " << token.type << ", Literal: " << token.literal << std::endl;
        token = lexer.nextToken();
    }
    
    std::cout << "Type: " << token.type << ", Literal: " << token.literal << std::endl;
    
    return 0;
}
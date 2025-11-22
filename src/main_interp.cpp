#include "lexer.h"
#include "parser.h"
#include "vm.h"
#include "object.h"
#include <iostream>
#include <fstream>
#include <sstream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <filename>" << std::endl;
        return 1;
    }
    
    // Read file
    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << argv[1] << std::endl;
        return 1;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string input = buffer.str();
    
    std::cout << "Parsing file: " << argv[1] << std::endl;
    
    // Lexical analysis
    Lexer lexer(input);
    Token token;
    
    std::cout << "Tokens:" << std::endl;
    do {
        token = lexer.nextToken();
        std::cout << "  " << tokenToString(token.type) << " " << token.literal << std::endl;
    } while (token.type != Token::END_OF_FILE);
    
    // Parse
    std::cout << "\nParsing program..." << std::endl;
    Lexer parserLexer(input);
    Parser parser(parserLexer);
    
    std::cout << "Creating program AST..." << std::endl;
    auto program = parser.parseProgram();
    
    if (!program) {
        std::cerr << "Error: Failed to parse program" << std::endl;
        return 1;
    }
    
    std::cout << "Program has " << program->statements.size() << " statements" << std::endl;
    
    std::cout << "\nParsed program:" << std::endl;
    std::cout << program->toString() << std::endl;
    
    std::cout << "\nParsing successful!" << std::endl;
    
    return 0;
}
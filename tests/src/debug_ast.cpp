#include "lexer.h"
#include "parser.h"
#include "ast.h"
#include <iostream>
#include <memory>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <source_file>" << std::endl;
        return 1;
    }
    
    // Read the source file
    FILE* file = fopen(argv[1], "r");
    if (!file) {
        std::cerr << "Error: Could not open file " << argv[1] << std::endl;
        return 1;
    }
    
    // Get file size
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    // Read file content
    std::string input(file_size, ' ');
    fread(&input[0], 1, file_size, file);
    fclose(file);
    
    // Parse the input
    Lexer lexer(input);
    Parser parser(lexer);
    std::unique_ptr<Program> program = parser.parseProgram();
    
    if (program) {
        std::cout << "AST Structure:" << std::endl;
        std::cout << program->toString() << std::endl;
    } else {
        std::cerr << "Error: Failed to parse program" << std::endl;
    }
    
    return 0;
}
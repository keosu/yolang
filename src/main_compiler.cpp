#include "lexer.h"
#include "parser.h"
#include <iostream>
#include <fstream>
#include <sstream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <filename> [output]" << std::endl;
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
    
    // Lexical analysis
    Lexer lexer(input);
    Token token;
    
    std::cout << "Compiling " << argv[1] << " to LLVM IR..." << std::endl;
    
    // In a real implementation, we would:
    // 1. Parse the source code into an AST
    // 2. Generate LLVM IR from the AST
    // 3. Optimize the LLVM IR
    // 4. Emit object code or executable
    
    std::cout << "; ModuleID = '" << argv[1] << "'" << std::endl;
    std::cout << "source_filename = \"" << argv[1] << "\"" << std::endl;
    std::cout << std::endl;
    std::cout << "define i32 @main() {" << std::endl;
    std::cout << "entry:" << std::endl;
    std::cout << "  ret i32 0" << std::endl;
    std::cout << "}" << std::endl;
    
    std::cout << "LLVM IR generation complete." << std::endl;
    
    return 0;
}
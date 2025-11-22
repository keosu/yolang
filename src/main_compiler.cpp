#include "lexer.h"
#include "parser.h"
#include "llvm_codegen.h"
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
    
    // Parse
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    if (!program) {
        std::cerr << "Error: Failed to parse program" << std::endl;
        return 1;
    }
    
    // Generate LLVM IR
    LLVMCodeGenerator codegen("yolang_module");
    if (!codegen.generate(*program)) {
        std::cerr << "Error: Failed to generate LLVM IR" << std::endl;
        return 1;
    }
    
    // Print the generated LLVM IR
    codegen.printIR();
    
    return 0;
}
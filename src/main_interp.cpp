#include "lexer.h"
#include "parser.h"
#include "vm.h"
#include "code.h"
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
    
    // Parse
    std::cout << "Parsing program..." << std::endl;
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
    
    // Compile to bytecode
    std::cout << "\nCompiling to bytecode..." << std::endl;
    Compiler compiler;
    compiler.compile(*program);
    
    auto bytecode = compiler.getInstructions();
    auto constants = compiler.getConstants();
    
    std::cout << "Generated " << bytecode.size() << " bytecode instructions" << std::endl;
    std::cout << "Generated " << constants.size() << " constants" << std::endl;
    
    // Print constants
    std::cout << "\nConstants:" << std::endl;
    for (size_t i = 0; i < constants.size(); ++i) {
        if (constants[i]) {
            std::cout << i << ": " << constants[i]->inspect() << " (" << constants[i]->type() << ")" << std::endl;
        } else {
            std::cout << i << ": null" << std::endl;
        }
    }
    
    // Print bytecode
    std::cout << "\nBytecode:" << std::endl;
    for (size_t i = 0; i < bytecode.size();) {
        if (i >= bytecode.size()) break;
        
        Opcode op = static_cast<Opcode>(bytecode[i]);
        std::cout << i << " " << opcodeToString(op);
        
        uint8_t argCount = opcodeArgCount(op);
        if (argCount == 2 && i + 2 < bytecode.size()) {
            uint16_t arg = (static_cast<uint16_t>(bytecode[i+1]) << 8) | bytecode[i+2];
            std::cout << " " << arg;
            i += 3;
        } else {
            i += 1;
        }
        std::cout << std::endl;
    }
    
    // Execute with VM
    std::cout << "\nExecuting bytecode:" << std::endl;
    VM vm(bytecode, constants);
    auto result = vm.run();
    if (result) {
        std::cout << "Final result: " << result->inspect() << std::endl;
    }
    
    std::cout << "\nExecution completed!" << std::endl;
    
    return 0;
}
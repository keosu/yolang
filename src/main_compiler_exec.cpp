#include "lexer.h"
#include "parser.h"
#include "llvm_codegen.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>

#ifdef HAS_LLVM
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/Verifier.h>
#include <llvm/Support/raw_ostream.h>
#include <llvm/Support/FileSystem.h>
#endif

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file> [output_file]" << std::endl;
        std::cerr << "  input_file:  Source code file to compile" << std::endl;
        std::cerr << "  output_file: Optional output executable name (default: a.out)" << std::endl;
        return 1;
    }
    
    std::string input_file = argv[1];
    std::string output_file = (argc > 2) ? argv[2] : "a.out";
    std::string llvm_ir_file = output_file + ".ll";
    
    // Read source file
    std::ifstream file(input_file);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << input_file << std::endl;
        return 1;
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string input = buffer.str();
    
    // Parse the source code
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
    
#ifdef HAS_LLVM
    // Save the generated LLVM IR to a file
    std::error_code ec;
    llvm::raw_fd_ostream irFile(llvm_ir_file, ec, llvm::sys::fs::OF_None);
    
    if (ec) {
        std::cerr << "Error: Could not create LLVM IR file: " << ec.message() << std::endl;
        return 1;
    }
    
    codegen.getModule()->print(irFile, nullptr);
    irFile.close();
    
    // Get the directory where the compiler binary is located
    std::string compiler_path = argv[0];
    std::string compiler_dir = compiler_path.substr(0, compiler_path.find_last_of("/\\"));
    if (compiler_dir.empty() || compiler_dir == compiler_path) {
        compiler_dir = ".";
    }
    
    // Path to the runtime library
    std::string runtime_lib = compiler_dir + "/runtime/libyort.a";
    
    // Use system clang to compile the LLVM IR to an executable with runtime library
    std::string cmd = "clang " + llvm_ir_file + " " + runtime_lib + " -o " + output_file;
    int result = std::system(cmd.c_str());
    
    if (result != 0) {
        std::cerr << "Error: Failed to compile LLVM IR to executable" << std::endl;
        return 1;
    }
    
    // Remove the temporary LLVM IR file
    std::remove(llvm_ir_file.c_str());
    
    std::cout << "Successfully compiled " << input_file << " to " << output_file << std::endl;
    
    return 0;
#else
    std::cerr << "Error: LLVM support not enabled" << std::endl;
    return 1;
#endif
}
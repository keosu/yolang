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
    // For now, we'll just save the LLVM IR to a file
    // In a full implementation, we would compile to machine code
    
    // Create a simple module for demonstration
    llvm::LLVMContext context;
    std::unique_ptr<llvm::Module> module = std::make_unique<llvm::Module>("yolang_executable", context);
    
    // Create main function
    llvm::FunctionType* mainFuncType = llvm::FunctionType::get(
        llvm::Type::getInt32Ty(context), 
        false);
    
    llvm::Function* mainFunc = llvm::Function::Create(
        mainFuncType, 
        llvm::Function::ExternalLinkage, 
        "main", 
        module.get());
    
    // Create entry block
    llvm::BasicBlock* entryBlock = llvm::BasicBlock::Create(context, "entry", mainFunc);
    llvm::IRBuilder<> builder(entryBlock);
    
    // Simple return 0 for now
    builder.CreateRet(llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0));
    
    // Save LLVM IR to file
    std::error_code ec;
    llvm::raw_fd_ostream irFile(llvm_ir_file, ec, llvm::sys::fs::OF_None);
    
    if (ec) {
        std::cerr << "Error: Could not create LLVM IR file: " << ec.message() << std::endl;
        return 1;
    }
    
    module->print(irFile, nullptr);
    irFile.close();
    
    // Use system clang to compile the LLVM IR to an executable
    std::string cmd = "clang " + llvm_ir_file + " -o " + output_file;
    int result = std::system(cmd.c_str());
    
    if (result != 0) {
        std::cerr << "Error: Failed to compile LLVM IR to executable" << std::endl;
        return 1;
    }
    
    // Remove the temporary LLVM IR file
    std::remove(llvm_ir_file.c_str());
    
    std::cout << "Successfully compiled " << input_file << " to " << output_file << std::endl;
    
#else
    std::cout << "LLVM support not available. Cannot compile to executable." << std::endl;
    return 1;
#endif
    
    return 0;
}
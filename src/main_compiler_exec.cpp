#include "lexer.h"
#include "parser.h"
#include "llvm_codegen.h"
#include "jit/jit_engine.h"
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
        std::cerr << "Usage: " << argv[0] << " [options] <input_file> [output_file]" << std::endl;
        std::cerr << "Options:" << std::endl;
        std::cerr << "  --jit        Execute using JIT (Just-In-Time) compilation" << std::endl;
        std::cerr << "  --aot        Compile to executable (Ahead-Of-Time, default)" << std::endl;
        std::cerr << "  input_file:  Source code file to compile" << std::endl;
        std::cerr << "  output_file: Optional output executable name (default: a.out/a.exe)" << std::endl;
        return 1;
    }
    
    // Parse command line arguments
    bool use_jit = false;
    int file_arg_index = 1;
    
    if (argc >= 2 && std::string(argv[1]) == "--jit") {
        use_jit = true;
        file_arg_index = 2;
        if (argc < 3) {
            std::cerr << "Error: No input file specified" << std::endl;
            return 1;
        }
    } else if (argc >= 2 && std::string(argv[1]) == "--aot") {
        use_jit = false;
        file_arg_index = 2;
        if (argc < 3) {
            std::cerr << "Error: No input file specified" << std::endl;
            return 1;
        }
    }
    
    std::string input_file = argv[file_arg_index];
    #ifdef _WIN32
        std::string output_file = (argc > file_arg_index + 1) ? argv[file_arg_index + 1] : "a";
    #else
        std::string output_file = (argc > file_arg_index + 1) ? argv[file_arg_index + 1] : "a.out";
    #endif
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
    // JIT mode: execute directly
    if (use_jit) {
        JITEngine jit;
        if (!jit.initialize()) {
            std::cerr << "Error: Failed to initialize JIT engine" << std::endl;
            return 1;
        }
        
        // Execute the module
        int result = jit.executeModule(codegen.getModule());
        return result;
    }
    
    // AOT mode: compile to executable file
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
    
    // Path separator
    #ifdef _WIN32
        const char* path_sep = "\\";
        std::string runtime_lib = compiler_dir + "\\runtime\\libyort.lib";
        std::string exe_ext = ".exe";
    #else
        const char* path_sep = "/";
        std::string runtime_lib = compiler_dir + "/runtime/libyort.a";
        std::string exe_ext = "";
    #endif
    
    // Add .exe extension on Windows if not present
    std::string final_output = output_file;
    #ifdef _WIN32
        if (final_output.length() < 4 || 
            final_output.substr(final_output.length() - 4) != ".exe") {
            final_output += ".exe";
        }
    #endif
    
    // Use system clang to compile the LLVM IR to an executable with runtime library
    std::string cmd = "clang " + llvm_ir_file + " " + runtime_lib + " -o " + final_output;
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
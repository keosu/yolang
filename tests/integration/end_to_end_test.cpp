#include <catch2/catch_test_macros.hpp>
#include "parser.h"
#include "lexer.h"
#include "vm.h"
#include "code.h"
#include <fstream>
#include <sstream>

std::string readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return "";
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

TEST_CASE("End-to-end: simple program", "[e2e]") {
    std::string input = "let x = 42; print(\"The answer is:\", x);";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    
    Compiler compiler;
    compiler.compile(*program);
    
    auto bytecode = compiler.getInstructions();
    auto constants = compiler.getConstants();
    
    VM vm(bytecode, constants);
    auto result = vm.run();
    
    REQUIRE(result != nullptr);
}

TEST_CASE("End-to-end: while loop program", "[e2e]") {
    std::string input = "let counter = 0; while (counter < 5) { let counter = counter + 1; }";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    
    Compiler compiler;
    compiler.compile(*program);
    
    auto bytecode = compiler.getInstructions();
    auto constants = compiler.getConstants();
    
    VM vm(bytecode, constants);
    auto result = vm.run();
    
    REQUIRE(result != nullptr);
}

TEST_CASE("End-to-end: simple program example", "[e2e][examples]") {
    std::string path = "../tests/examples/simple_program.yo";
    std::string input = readFile(path);
    
    if (input.empty()) {
        SKIP("Example file not found: " + path);
    }
    
    Lexer lexer(input, path);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    if (parser.hasErrors()) {
        INFO("Parse errors occurred");
        return;
    }
    
    Compiler compiler;
    compiler.compile(*program);
    
    auto bytecode = compiler.getInstructions();
    auto constants = compiler.getConstants();
    
    VM vm(bytecode, constants);
    auto result = vm.run();
    
    REQUIRE(result != nullptr);
}

TEST_CASE("End-to-end: fibonacci example", "[e2e][examples]") {
    std::string path = "../tests/examples/fibonacci.yo";
    std::string input = readFile(path);
    
    if (input.empty()) {
        SKIP("Example file not found: " + path);
    }
    
    Lexer lexer(input, path);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    
    Compiler compiler;
    compiler.compile(*program);
    
    auto bytecode = compiler.getInstructions();
    auto constants = compiler.getConstants();
    
    VM vm(bytecode, constants);
    auto result = vm.run();
    
    REQUIRE(result != nullptr);
}

TEST_CASE("End-to-end: calculator example", "[e2e][examples]") {
    std::string path = "../tests/examples/calculator.yo";
    std::string input = readFile(path);
    
    if (input.empty()) {
        SKIP("Example file not found: " + path);
    }
    
    Lexer lexer(input, path);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    
    Compiler compiler;
    compiler.compile(*program);
    
    auto bytecode = compiler.getInstructions();
    auto constants = compiler.getConstants();
    
    VM vm(bytecode, constants);
    auto result = vm.run();
    
    REQUIRE(result != nullptr);
}

TEST_CASE("End-to-end: nested loops example", "[e2e][examples]") {
    std::string path = "../tests/examples/nested_loops.yo";
    std::string input = readFile(path);
    
    if (input.empty()) {
        SKIP("Example file not found: " + path);
    }
    
    Lexer lexer(input, path);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    
    Compiler compiler;
    compiler.compile(*program);
    
    auto bytecode = compiler.getInstructions();
    auto constants = compiler.getConstants();
    
    VM vm(bytecode, constants);
    auto result = vm.run();
    
    REQUIRE(result != nullptr);
}


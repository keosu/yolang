#include <catch2/catch_test_macros.hpp>
#include "lexer.h"
#include "parser.h"
#include "ast.h"
#include "code.h"
#include "vm.h"
#include <sstream>

// Helper function to capture print output
std::string captureOutput(const std::string& input) {
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    if (!program || parser.hasErrors()) {
        return "";
    }
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    auto constants = compiler.getConstants();
    
    // Capture stdout
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    VM vm(bytecode, constants);
    vm.run();
    
    // Restore stdout
    std::cout.rdbuf(old);
    
    return buffer.str();
}

TEST_CASE("Print function - integer", "[function][builtin]") {
    std::string input = "print(42);";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Print function - string", "[function][builtin]") {
    std::string input = R"(print("Hello");)";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Print function - boolean", "[function][builtin]") {
    std::string input = "print(true);";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Print function - expression", "[function][builtin]") {
    std::string input = "print(10 + 5);";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Print function - variable", "[function][builtin]") {
    std::string input = R"(
        let x = 42;
        print(x);
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Multiple print calls", "[function][builtin]") {
    std::string input = R"(
        print(1);
        print(2);
        print(3);
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Print in if statement", "[function][builtin]") {
    std::string input = R"(
        if (true) {
            print(100);
        }
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Print in while loop", "[function][builtin]") {
    std::string input = R"(
        let i = 0;
        while (i < 3) {
            print(i);
            let i = i + 1;
        }
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Function literal parsing", "[function][literal]") {
    std::string input = "fn(x) { x + 1 }";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Function with multiple parameters", "[function][literal]") {
    std::string input = "fn(x, y) { x + y }";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Function with no parameters", "[function][literal]") {
    std::string input = "fn() { 42 }";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Function call expression parsing", "[function][call]") {
    std::string input = "myFunc(1, 2)";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Function call parsing", "[function][call]") {
    std::string input = "myFunc(1);";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Nested function calls", "[function][call]") {
    std::string input = "outer(inner(1))";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Function definition and assignment", "[function][literal]") {
    std::string input = R"(
        let add = fn(x, y) { x + y };
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Function with block body", "[function][literal]") {
    std::string input = R"(
        fn(x) {
            let y = x + 1;
            y
        }
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Return statement parsing", "[function][return]") {
    std::string input = R"(
        fn(x) {
            return x + 1;
        }
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Return statement with expression", "[function][return]") {
    std::string input = "return 10 + 5;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Function call as expression", "[function][call]") {
    std::string input = R"(
        let result = add(1, 2);
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Print with complex expression", "[function][builtin]") {
    std::string input = "print((10 + 5) * 2);";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}


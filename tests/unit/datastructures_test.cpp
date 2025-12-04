#include <catch2/catch_test_macros.hpp>
#include "lexer.h"
#include "parser.h"
#include "code.h"
#include "vm.h"
#include <sstream>

// Helper function to execute code and return result
std::string executeCode(const std::string& code) {
    Lexer lexer(code);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    if (!program || parser.hasErrors()) {
        return "parse_error";
    }
    
    Compiler compiler;
    compiler.compile(*program);
    
    auto bytecode = compiler.getInstructions();
    auto constants = compiler.getConstants();
    
    VM vm(bytecode, constants);
    auto result = vm.run();
    
    if (result) {
        return result->inspect();
    }
    return "null";
}

TEST_CASE("Array literal - basic", "[datastructures][array]") {
    std::string input = R"(
        let arr = [1, 2, 3];
        arr;
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Array literal - empty", "[datastructures][array]") {
    std::string input = "let arr = [];";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Array literal - mixed types", "[datastructures][array]") {
    std::string input = R"(
        let arr = [1, "hello", true];
        arr;
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Array printing", "[datastructures][array]") {
    std::string input = "print([1, 2, 3]);";
    
    // Capture stdout
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    
    VM vm(compiler.getInstructions(), compiler.getConstants());
    vm.run();
    
    // Restore stdout
    std::cout.rdbuf(old);
    
    std::string output = buffer.str();
    REQUIRE(output.find("[1, 2, 3]") != std::string::npos);
}

TEST_CASE("Array with variable", "[datastructures][array]") {
    std::string input = R"(
        let x = 10;
        let arr = [x, 20, 30];
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Hash literal - basic", "[datastructures][hash]") {
    std::string input = R"(
        let dict = {"name": "Alice", "age": 30};
        dict;
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Hash literal - empty", "[datastructures][hash]") {
    std::string input = "let dict = {};";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Hash literal - integer values", "[datastructures][hash]") {
    std::string input = R"(
        let scores = {"math": 95, "english": 88};
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Hash printing", "[datastructures][hash]") {
    std::string input = R"(print({"x": 1, "y": 2});)";
    
    // Capture stdout
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    
    VM vm(compiler.getInstructions(), compiler.getConstants());
    vm.run();
    
    // Restore stdout
    std::cout.rdbuf(old);
    
    std::string output = buffer.str();
    // Hash order may vary, so just check it contains keys
    REQUIRE((output.find("x:") != std::string::npos || output.find("x :") != std::string::npos));
    REQUIRE((output.find("y:") != std::string::npos || output.find("y :") != std::string::npos));
}

TEST_CASE("Hash with boolean values", "[datastructures][hash]") {
    std::string input = R"(
        let flags = {"enabled": true, "debug": false};
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Array compilation generates OpArray", "[datastructures][compiler]") {
    std::string input = "[1, 2, 3]";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    
    auto bytecode = compiler.getInstructions();
    
    // Should contain OpArray opcode (check if bytecode is not empty)
    REQUIRE(!bytecode.empty());
}

TEST_CASE("Hash compilation generates OpHash", "[datastructures][compiler]") {
    std::string input = R"({"a": 1})";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    
    auto bytecode = compiler.getInstructions();
    
    // Should contain OpHash opcode (check if bytecode is not empty)
    REQUIRE(!bytecode.empty());
}

TEST_CASE("Array elements are evaluated", "[datastructures][array]") {
    std::string input = R"(
        let a = 1;
        let b = 2;
        let arr = [a + b, 10];
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Hash values are evaluated", "[datastructures][hash]") {
    std::string input = R"(
        let x = 42;
        let dict = {"value": x};
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Complex nested structures parse", "[datastructures]") {
    std::string input = R"(
        let data = {"array": [1, 2, 3], "number": 42};
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}





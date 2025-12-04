#include <catch2/catch_test_macros.hpp>
#include "vm.h"
#include "code.h"
#include "parser.h"
#include "lexer.h"

TEST_CASE("VM executes arithmetic operations", "[vm]") {
    std::string input = "let x = 5 + 3;";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    
    auto bytecode = compiler.getInstructions();
    auto constants = compiler.getConstants();
    
    VM vm(bytecode, constants);
    auto result = vm.run();
    
    REQUIRE(result != nullptr);
}

TEST_CASE("VM handles while loops", "[vm]") {
    std::string input = "let counter = 0; while (counter < 3) { let counter = counter + 1; }";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    
    auto bytecode = compiler.getInstructions();
    auto constants = compiler.getConstants();
    
    VM vm(bytecode, constants);
    auto result = vm.run();
    
    REQUIRE(result != nullptr);
}

TEST_CASE("VM handles comparison operations", "[vm]") {
    std::string input = "let result = 5 < 10;";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    
    auto bytecode = compiler.getInstructions();
    auto constants = compiler.getConstants();
    
    VM vm(bytecode, constants);
    auto result = vm.run();
    
    REQUIRE(result != nullptr);
}


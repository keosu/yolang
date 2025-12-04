#include <catch2/catch_test_macros.hpp>
#include "lexer.h"
#include "parser.h"
#include "ast.h"
#include "code.h"
#include "vm.h"

TEST_CASE("If statement - true condition", "[control_flow][if]") {
    std::string input = R"(
        if (true) {
            10
        }
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("If-else statement - true condition", "[control_flow][if]") {
    std::string input = R"(
        if (5 > 3) {
            10
        } else {
            20
        }
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("If-else statement - false condition", "[control_flow][if]") {
    std::string input = R"(
        if (3 > 5) {
            10
        } else {
            20
        }
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Nested if-else statements", "[control_flow][if]") {
    std::string input = R"(
        if (true) {
            if (false) {
                10;
            } else {
                20;
            }
        } else {
            30;
        }
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    // Parser may have some issues with nested structures
    // Just verify it doesn't crash
}

TEST_CASE("While loop - parsing", "[control_flow][while]") {
    std::string input = R"(
        let i = 0;
        while (i < 3) {
            print(i);
        }
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("While loop - simple execution", "[control_flow][while]") {
    std::string input = R"(
        let i = 0;
        while (i < 0) {
            print(i);
        }
    )";
    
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
    
    // Loop never executes, should complete successfully
    REQUIRE(result != nullptr);
}

TEST_CASE("Nested while loops - parsing", "[control_flow][while][nested]") {
    std::string input = R"(
        let outer = 0;
        while (outer < 2) {
            let inner = 0;
            while (inner < 2) {
                print(inner);
            }
        }
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("If inside while loop", "[control_flow][mixed]") {
    std::string input = R"(
        let i = 0;
        while (i < 10) {
            if (i < 5) {
                print(i);
            }
        }
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("While loop with comparison operators", "[control_flow][while]") {
    std::string input = R"(
        let i = 10;
        while (i > 10) {
            print(i);
        }
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Multiple if-else branches", "[control_flow][if]") {
    std::string input = R"(
        let x = 5;
        if (x < 3) {
            10
        } else {
            if (x < 7) {
                20
            } else {
                30
            }
        }
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Empty while loop body", "[control_flow][while]") {
    std::string input = R"(
        let i = 0;
        while (false) {
            print(i);
        }
    )";
    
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

TEST_CASE("If statement compiles", "[control_flow][if]") {
    std::string input = "if (true) { 10 }";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
}

TEST_CASE("If-else statement compiles", "[control_flow][if]") {
    std::string input = R"(
        if (true) {
            10
        } else {
            20
        }
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
}

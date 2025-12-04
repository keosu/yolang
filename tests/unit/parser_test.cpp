#include <catch2/catch_test_macros.hpp>
#include "parser.h"
#include "lexer.h"

TEST_CASE("Parser handles let statements", "[parser]") {
    std::string input = "let x = 5;";
    Lexer lexer(input);
    Parser parser(lexer);
    
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(program->statements.size() == 1);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Parser handles while loops", "[parser]") {
    std::string input = "while (x < 10) { let x = x + 1; }";
    Lexer lexer(input);
    Parser parser(lexer);
    
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(program->statements.size() == 1);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Parser handles if-else statements", "[parser]") {
    std::string input = "if (x > 5) { print(\"big\"); } else { print(\"small\"); }";
    Lexer lexer(input);
    Parser parser(lexer);
    
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(program->statements.size() == 1);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Parser handles arithmetic expressions", "[parser]") {
    std::string input = "let result = (5 + 3) * 2;";
    Lexer lexer(input);
    Parser parser(lexer);
    
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(program->statements.size() == 1);
    REQUIRE(!parser.hasErrors());
}

TEST_CASE("Parser detects syntax errors", "[parser]") {
    std::string input = "let x 5;"; // missing =
    Lexer lexer(input);
    Parser parser(lexer);
    
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(parser.hasErrors());
    REQUIRE(parser.getErrorReporter().errorCount() > 0);
}


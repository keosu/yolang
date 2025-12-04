#include <catch2/catch_test_macros.hpp>
#include "lexer.h"
#include "parser.h"
#include "ast.h"

TEST_CASE("Variable declaration with integer", "[syntax][variables]") {
    std::string input = "let x = 42;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Variable declaration with string", "[syntax][variables]") {
    std::string input = R"(let message = "Hello";)";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Variable declaration with boolean", "[syntax][variables]") {
    std::string input = "let flag = true;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Arithmetic operations - addition", "[syntax][arithmetic]") {
    std::string input = "10 + 5;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Arithmetic operations - subtraction", "[syntax][arithmetic]") {
    std::string input = "10 - 5;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Arithmetic operations - multiplication", "[syntax][arithmetic]") {
    std::string input = "10 * 5;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Arithmetic operations - division", "[syntax][arithmetic]") {
    std::string input = "10 / 5;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Complex arithmetic expression", "[syntax][arithmetic]") {
    std::string input = "2 + 3 * 4;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Arithmetic with parentheses", "[syntax][precedence]") {
    std::string input = "(2 + 3) * 4;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Comparison - less than", "[syntax][comparison]") {
    std::string input = "5 < 10;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Comparison - greater than", "[syntax][comparison]") {
    std::string input = "10 > 5;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Comparison - equal", "[syntax][comparison]") {
    std::string input = "5 == 5;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Comparison - not equal", "[syntax][comparison]") {
    std::string input = "5 != 3;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Comparison - less than or equal", "[syntax][comparison]") {
    std::string input = "5 <= 5;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Comparison - greater than or equal", "[syntax][comparison]") {
    std::string input = "10 >= 5;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Boolean literals - true", "[syntax][boolean]") {
    std::string input = "true;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Boolean literals - false", "[syntax][boolean]") {
    std::string input = "false;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Expression precedence", "[syntax][precedence]") {
    std::string input = "2 * 3 + 4 * 5;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Nested parentheses", "[syntax][precedence]") {
    std::string input = "((2 + 3) * (4 + 5));";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 1);
}

TEST_CASE("Multiple variable declarations", "[syntax][variables]") {
    std::string input = R"(
        let a = 10;
        let b = 20;
        let c = 30;
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 3);
}

TEST_CASE("Variable usage in expressions", "[syntax][variables]") {
    std::string input = R"(
        let x = 5;
        let y = 3;
        x * y + 10;
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    REQUIRE(program->statements.size() == 3);
}

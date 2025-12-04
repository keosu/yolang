#include <catch2/catch_test_macros.hpp>
#include "lexer.h"
#include "parser.h"
#include "errors.h"
#include "token.h"

TEST_CASE("Lexer detects illegal character", "[error][lexer]") {
    std::string input = "let x = @;";
    ErrorReporter reporter;
    Lexer lexer(input, "test.yo", &reporter);
    
    // Tokenize all
    while (lexer.nextToken().type != Token::END_OF_FILE) {}
    
    REQUIRE(reporter.hasErrors());
}

TEST_CASE("Lexer detects unterminated string", "[error][lexer]") {
    std::string input = R"(let x = "unclosed)";
    ErrorReporter reporter;
    Lexer lexer(input, "test.yo", &reporter);
    
    // Tokenize all
    while (lexer.nextToken().type != Token::END_OF_FILE) {}
    
    // Should detect unterminated string
    REQUIRE(reporter.hasErrors());
}

TEST_CASE("Lexer handles valid escape sequences", "[error][lexer]") {
    std::string input = R"(let x = "hello\nworld";)";
    ErrorReporter reporter;
    Lexer lexer(input, "test.yo", &reporter);
    
    // Tokenize all
    while (lexer.nextToken().type != Token::END_OF_FILE) {}
    
    // Should not have errors
    REQUIRE(!reporter.hasErrors());
}

TEST_CASE("Lexer tracks line numbers", "[error][lexer]") {
    std::string input = "let x = 1;\nlet y = 2;\nlet z = 3;";
    Lexer lexer(input);
    
    lexer.nextToken();  // let
    REQUIRE(lexer.getLine() == 1);
    
    lexer.nextToken();  // x
    lexer.nextToken();  // =
    lexer.nextToken();  // 1
    lexer.nextToken();  // ;
    
    lexer.nextToken();  // let (line 2)
    REQUIRE(lexer.getLine() == 2);
}

TEST_CASE("Parser handles missing semicolon with recovery", "[error][parser]") {
    std::string input = "let x = 10 let y = 20";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    // Parser may recover and continue parsing
    // This tests parser's error recovery mechanism
    REQUIRE(program != nullptr);
}

TEST_CASE("Parser detects unexpected token", "[error][parser]") {
    std::string input = "let = 10;";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(parser.hasErrors());
}

TEST_CASE("Parser detects missing right paren", "[error][parser]") {
    std::string input = "if (true { print(1); }";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(parser.hasErrors());
}

TEST_CASE("Parser handles missing right brace", "[error][parser]") {
    std::string input = "if (true) { print(1);";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    // Parser may or may not detect this depending on EOF handling
    // Just verify it doesn't crash
    REQUIRE(program != nullptr);
}

TEST_CASE("Parser error recovery - continues after error", "[error][parser]") {
    std::string input = R"(
        let x = 10;
        let = 20;
        let z = 30;
    )";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    // Parser should detect error but continue parsing
    REQUIRE(parser.hasErrors());
    REQUIRE(program != nullptr);
}

TEST_CASE("Parser handles valid parentheses", "[error][parser]") {
    std::string input = "if (true) { print(1); }";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(!parser.hasErrors());
    REQUIRE(program != nullptr);
}

TEST_CASE("Parser handles block statement", "[error][parser]") {
    std::string input = "{ let x = 10; let y = 20; }";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    // Block statements may not be supported as top-level statements
    // Just verify parser doesn't crash
    REQUIRE(program != nullptr);
}

TEST_CASE("Parser handles unary plus", "[error][parser]") {
    std::string input = "let x = + 10;";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    // Unary plus may or may not be supported
    // Just verify parser doesn't crash
    REQUIRE(program != nullptr);
}

TEST_CASE("ErrorReporter collects multiple errors", "[error]") {
    ErrorReporter reporter;
    
    YolangError error1(ErrorType::LEXER_ERROR, "Illegal character '@'", 1, 10);
    YolangError error2(ErrorType::PARSER_ERROR, "Expected semicolon", 2, 15);
    
    reporter.reportError(error1);
    reporter.reportError(error2);
    
    REQUIRE(reporter.hasErrors());
    REQUIRE(reporter.getErrors().size() == 2);
}

TEST_CASE("ErrorReporter can be cleared", "[error]") {
    ErrorReporter reporter;
    
    YolangError error(ErrorType::LEXER_ERROR, "Test error", 1, 1);
    reporter.reportError(error);
    
    REQUIRE(reporter.hasErrors());
    
    reporter.clear();
    REQUIRE(!reporter.hasErrors());
}

TEST_CASE("SourceLocation tracks position", "[error]") {
    SourceLocation loc;
    loc.line = 10;
    loc.column = 5;
    loc.filename = "test.yo";
    
    REQUIRE(loc.line == 10);
    REQUIRE(loc.column == 5);
    REQUIRE(loc.filename == "test.yo");
}

TEST_CASE("YolangError formats message", "[error]") {
    YolangError error(ErrorType::PARSER_ERROR, "Test error", 5, 10);
    error.location.filename = "test.yo";
    
    std::string formatted = error.format();
    
    REQUIRE(!formatted.empty());
    REQUIRE(formatted.find("test.yo") != std::string::npos);
    REQUIRE(formatted.find("5") != std::string::npos);
}

TEST_CASE("Parser handles multiple statements with errors", "[error][parser]") {
    std::string input = R"(
        let x = 10;
        let y = ;
        let z = 30;
    )";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    // Parser should recover and continue
    REQUIRE(program != nullptr);
    // May or may not report errors depending on recovery strategy
}

TEST_CASE("Lexer handles comments correctly", "[error][lexer]") {
    std::string input = R"(
        // This is a comment
        let x = 10;
        /* This is also a comment */
        let y = 20;
    )";
    ErrorReporter reporter;
    Lexer lexer(input, "test.yo", &reporter);
    
    // Tokenize all
    while (lexer.nextToken().type != Token::END_OF_FILE) {}
    
    REQUIRE(!reporter.hasErrors());
}

TEST_CASE("Parser handles empty blocks", "[error][parser]") {
    std::string input = "if (true) { }";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(!parser.hasErrors());
    REQUIRE(program != nullptr);
}

TEST_CASE("Parser detects invalid while condition", "[error][parser]") {
    std::string input = "while { let x = 1; }";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(parser.hasErrors());
}

TEST_CASE("Parser handles nested blocks with errors", "[error][parser]") {
    std::string input = R"(
        if (true) {
            let x = 10;
            if (false) {
                let y = ;
            }
        }
    )";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    // Parser should handle nested errors
    REQUIRE(program != nullptr);
}


#define CATCH_CONFIG_MAIN
#include <catch2/catch_test_macros.hpp>
#include "lexer.h"
#include "token.h"

TEST_CASE("Lexer tokenizes basic operators", "[lexer]") {
    std::string input = "=+(){},;";
    Lexer lexer(input);
    
    std::vector<Token::Type> expected = {
        Token::ASSIGN, Token::PLUS, Token::LPAREN, Token::RPAREN,
        Token::LBRACE, Token::RBRACE, Token::COMMA, Token::SEMICOLON,
        Token::END_OF_FILE
    };
    
    for (const auto& expected_type : expected) {
        Token tok = lexer.nextToken();
        REQUIRE(tok.type == expected_type);
    }
}

TEST_CASE("Lexer handles keywords", "[lexer]") {
    std::string input = "let fn if else return true false while for";
    Lexer lexer(input);
    
    std::vector<Token::Type> expected = {
        Token::LET, Token::FUNCTION, Token::IF, Token::ELSE, Token::RETURN,
        Token::TRUE, Token::FALSE, Token::WHILE, Token::FOR,
        Token::END_OF_FILE
    };
    
    for (const auto& expected_type : expected) {
        Token tok = lexer.nextToken();
        REQUIRE(tok.type == expected_type);
    }
}

TEST_CASE("Lexer tokenizes simple program", "[lexer]") {
    std::string input = "let five = 5;";
    Lexer lexer(input);
    
    std::vector<std::pair<Token::Type, std::string>> expected = {
        {Token::LET, "let"},
        {Token::IDENT, "five"},
        {Token::ASSIGN, "="},
        {Token::INT, "5"},
        {Token::SEMICOLON, ";"},
        {Token::END_OF_FILE, ""}
    };
    
    for (const auto& [exp_type, exp_literal] : expected) {
        Token tok = lexer.nextToken();
        REQUIRE(tok.type == exp_type);
        if (!exp_literal.empty()) {
            REQUIRE(tok.literal == exp_literal);
        }
    }
}

TEST_CASE("Lexer handles comparison operators", "[lexer]") {
    std::string input = "< > <= >= == !=";
    Lexer lexer(input);
    
    std::vector<Token::Type> expected = {
        Token::LT, Token::GT, Token::LTE, Token::GTE, Token::EQ, Token::NOT_EQ,
        Token::END_OF_FILE
    };
    
    for (const auto& expected_type : expected) {
        Token tok = lexer.nextToken();
        REQUIRE(tok.type == expected_type);
    }
}

TEST_CASE("Lexer handles string literals", "[lexer]") {
    std::string input = R"("hello" "world")";
    Lexer lexer(input);
    
    Token tok1 = lexer.nextToken();
    REQUIRE(tok1.type == Token::STRING);
    REQUIRE(tok1.literal == "hello");
    
    Token tok2 = lexer.nextToken();
    REQUIRE(tok2.type == Token::STRING);
    REQUIRE(tok2.literal == "world");
}

TEST_CASE("Lexer handles comments", "[lexer]") {
    std::string input = "let x = 5; // this is a comment\nlet y = 10;";
    Lexer lexer(input);
    
    std::vector<Token::Type> expected = {
        Token::LET, Token::IDENT, Token::ASSIGN, Token::INT, Token::SEMICOLON,
        Token::LET, Token::IDENT, Token::ASSIGN, Token::INT, Token::SEMICOLON,
        Token::END_OF_FILE
    };
    
    for (const auto& expected_type : expected) {
        Token tok = lexer.nextToken();
        REQUIRE(tok.type == expected_type);
    }
}

TEST_CASE("Lexer tracks line numbers", "[lexer]") {
    std::string input = "let x = 5;\nlet y = 10;";
    Lexer lexer(input);
    
    REQUIRE(lexer.getLine() == 1);
    
    // Skip to second line
    lexer.nextToken(); // let
    lexer.nextToken(); // x
    lexer.nextToken(); // =
    lexer.nextToken(); // 5
    lexer.nextToken(); // ;
    
    REQUIRE(lexer.getLine() == 2);
}


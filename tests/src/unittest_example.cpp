#ifdef HAS_CATCH2
#define CATCH_CONFIG_MAIN
#include <catch2/catch_all.hpp>
#else
// Simple test framework if Catch2 is not available
#include <iostream>
#include <string>
#include <vector>

static int tests_passed = 0;
static int tests_failed = 0;

class TestRegistry {
public:
    static TestRegistry& instance() {
        static TestRegistry registry;
        return registry;
    }
    
    void add_test(const std::string& name, void (*test_func)()) {
        tests.push_back({name, test_func});
    }
    
    int run_all() {
        for (const auto& test : tests) {
            std::cout << "Running test: " << test.name << std::endl;
            try {
                test.func();
                tests_passed++;
                std::cout << "  PASSED" << std::endl;
            } catch (const std::exception& e) {
                tests_failed++;
                std::cout << "  FAILED: " << e.what() << std::endl;
            }
        }
        
        std::cout << "Tests passed: " << tests_passed << std::endl;
        std::cout << "Tests failed: " << tests_failed << std::endl;
        return tests_failed;
    }

private:
    struct Test {
        std::string name;
        void (*func)();
    };
    
    std::vector<Test> tests;
};

#define TEST_CASE(name, desc) \
    void test_##name(); \
    static bool registered_##name = []() { \
        TestRegistry::instance().add_test(#name, test_##name); \
        return true; \
    }(); \
    void test_##name()

#define REQUIRE(condition) \
    if (!(condition)) { \
        throw std::runtime_error("REQUIRE failed: " #condition); \
    }

int main() {
    return TestRegistry::instance().run_all();
}
#endif

#include "../../include/lexer.h"
#include "../../include/token.h"

TEST_CASE(lexer_next_token, "Test that the lexer can tokenize simple input") {
    std::string input = "=+(){},;";
    Lexer lexer(input);
    
    std::vector<Token::Type> expected_types = {
        Token::ASSIGN, Token::PLUS, Token::LPAREN, Token::RPAREN,
        Token::LBRACE, Token::RBRACE, Token::COMMA, Token::SEMICOLON,
        Token::END_OF_FILE
    };
    
    for (const auto& expected_type : expected_types) {
        Token tok = lexer.nextToken();
        REQUIRE(tok.type == expected_type);
    }
}

TEST_CASE(lexer_next_token_complex, "Test that the lexer can tokenize more complex input") {
    std::string input = "let five = 5;";
    Lexer lexer(input);
    
    std::vector<std::pair<Token::Type, std::string>> expected_tokens = {
        {Token::LET, "let"},
        {Token::IDENT, "five"},
        {Token::ASSIGN, "="},
        {Token::INT, "5"},
        {Token::SEMICOLON, ";"},
        {Token::END_OF_FILE, ""}
    };
    
    for (const auto& expected_token : expected_tokens) {
        Token tok = lexer.nextToken();
        REQUIRE(tok.type == expected_token.first);
        REQUIRE(tok.literal == expected_token.second);
    }
}
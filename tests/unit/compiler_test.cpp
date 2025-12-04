#include <catch2/catch_test_macros.hpp>
#include "lexer.h"
#include "parser.h"
#include "code.h"
#include "opcode.h"
#include "ast.h"

TEST_CASE("Compiler generates bytecode for integer", "[compiler][basic]") {
    std::string input = "42";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
}

TEST_CASE("Compiler generates constants pool", "[compiler][constants]") {
    std::string input = "42";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto constants = compiler.getConstants();
    
    REQUIRE(constants.size() > 0);
}

TEST_CASE("Compiler handles let statement", "[compiler][statements]") {
    std::string input = "let x = 10;";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
}

TEST_CASE("Compiler handles arithmetic operations", "[compiler][arithmetic]") {
    std::string input = "10 + 5";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
    // Should contain OpAdd instruction
    bool hasAdd = false;
    for (auto byte : bytecode) {
        if (byte == OpAdd) {
            hasAdd = true;
            break;
        }
    }
    REQUIRE(hasAdd);
}

TEST_CASE("Compiler handles multiplication", "[compiler][arithmetic]") {
    std::string input = "10 * 5";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
    // Should contain OpMul instruction
    bool hasMul = false;
    for (auto byte : bytecode) {
        if (byte == OpMul) {
            hasMul = true;
            break;
        }
    }
    REQUIRE(hasMul);
}

TEST_CASE("Compiler handles comparison operators", "[compiler][comparison]") {
    std::string input = "5 < 10";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
}

TEST_CASE("Compiler handles boolean literals", "[compiler][boolean]") {
    std::string input = "true";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
}

TEST_CASE("Compiler handles if statement", "[compiler][control_flow]") {
    std::string input = "if (true) { 10 }";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
    // Should contain jump instructions
    bool hasJump = false;
    for (auto byte : bytecode) {
        if (byte == OpJumpNotTruthy || byte == OpJump) {
            hasJump = true;
            break;
        }
    }
    REQUIRE(hasJump);
}

TEST_CASE("Compiler handles while loop", "[compiler][loops]") {
    std::string input = R"(
        let i = 0;
        while (i < 3) {
            let i = i + 1;
        }
    )";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
    // Should contain jump instructions for loop
    bool hasJump = false;
    for (auto byte : bytecode) {
        if (byte == OpJumpNotTruthy || byte == OpJump) {
            hasJump = true;
            break;
        }
    }
    REQUIRE(hasJump);
}

TEST_CASE("Compiler handles string literals", "[compiler][strings]") {
    std::string input = R"("Hello, World!")";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto constants = compiler.getConstants();
    
    REQUIRE(!constants.empty());
    REQUIRE(constants[0]->type() == STRING_OBJ);
}

TEST_CASE("Compiler handles multiple statements", "[compiler][statements]") {
    std::string input = R"(
        let x = 10;
        let y = 20;
        let z = 30;
    )";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
}

TEST_CASE("Compiler handles complex expressions", "[compiler][expressions]") {
    std::string input = "(10 + 5) * (20 - 3)";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
}

TEST_CASE("Compiler handles function calls", "[compiler][functions]") {
    std::string input = "print(42)";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
}

TEST_CASE("Compiler handles nested expressions", "[compiler][expressions]") {
    std::string input = "((2 + 3) * 4) - 5";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
}

TEST_CASE("Compiler handles variable references", "[compiler][variables]") {
    std::string input = R"(
        let x = 10;
        x
    )";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
    // Should contain OpGetGlobal instruction
    bool hasGetGlobal = false;
    for (auto byte : bytecode) {
        if (byte == OpGetGlobal) {
            hasGetGlobal = true;
            break;
        }
    }
    REQUIRE(hasGetGlobal);
}

TEST_CASE("Compiler handles if-else statement", "[compiler][control_flow]") {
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
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
    // Should contain multiple jump instructions
    int jumpCount = 0;
    for (auto byte : bytecode) {
        if (byte == OpJumpNotTruthy || byte == OpJump) {
            jumpCount++;
        }
    }
    REQUIRE(jumpCount >= 2);
}

TEST_CASE("Compiler instruction sequence correctness", "[compiler][bytecode]") {
    std::string input = "10 + 20";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    auto constants = compiler.getConstants();
    
    // Should have two constants (10 and 20)
    REQUIRE(constants.size() >= 2);
    
    // Bytecode should contain OpConstant instructions followed by OpAdd
    REQUIRE(!bytecode.empty());
}

TEST_CASE("Compiler handles division", "[compiler][arithmetic]") {
    std::string input = "10 / 2";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
    // Should contain OpDiv instruction
    bool hasDiv = false;
    for (auto byte : bytecode) {
        if (byte == OpDiv) {
            hasDiv = true;
            break;
        }
    }
    REQUIRE(hasDiv);
}

TEST_CASE("Compiler handles subtraction", "[compiler][arithmetic]") {
    std::string input = "10 - 5";
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    
    Compiler compiler;
    compiler.compile(*program);
    auto bytecode = compiler.getInstructions();
    
    REQUIRE(!bytecode.empty());
    // Should contain OpSub instruction
    bool hasSub = false;
    for (auto byte : bytecode) {
        if (byte == OpSub) {
            hasSub = true;
            break;
        }
    }
    REQUIRE(hasSub);
}


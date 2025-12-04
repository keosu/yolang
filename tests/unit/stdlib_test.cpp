#include <catch2/catch_test_macros.hpp>
#include "std.h"
#include "object.h"
#include <vector>
#include <sstream>

TEST_CASE("StandardLibrary - print function", "[stdlib][print]") {
    StandardLibrary stdLib;
    
    std::vector<std::unique_ptr<Object>> args;
    args.push_back(std::make_unique<Integer>(42));
    
    // Capture stdout
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    auto result = stdLib.callFunction("print", args);
    
    // Restore stdout
    std::cout.rdbuf(old);
    
    REQUIRE(result != nullptr);
    REQUIRE(result->type() == NULL_OBJ);
    REQUIRE(buffer.str() == "42\n");
}

TEST_CASE("StandardLibrary - print multiple arguments", "[stdlib][print]") {
    StandardLibrary stdLib;
    
    std::vector<std::unique_ptr<Object>> args;
    args.push_back(std::make_unique<String>("Hello"));
    args.push_back(std::make_unique<Integer>(42));
    
    // Capture stdout
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    auto result = stdLib.callFunction("print", args);
    
    // Restore stdout
    std::cout.rdbuf(old);
    
    REQUIRE(result != nullptr);
    REQUIRE(buffer.str() == "Hello 42\n");
}

TEST_CASE("StandardLibrary - input function exists", "[stdlib][input]") {
    StandardLibrary stdLib;
    
    // Simulate stdin input
    std::stringstream input("test input\n");
    std::streambuf* oldIn = std::cin.rdbuf(input.rdbuf());
    
    std::vector<std::unique_ptr<Object>> args;
    auto result = stdLib.callFunction("input", args);
    
    // Restore stdin
    std::cin.rdbuf(oldIn);
    
    REQUIRE(result != nullptr);
    REQUIRE(result->type() == STRING_OBJ);
    REQUIRE(static_cast<String*>(result.get())->value == "test input");
}

TEST_CASE("StandardLibrary - input with prompt", "[stdlib][input]") {
    StandardLibrary stdLib;
    
    // Simulate stdin input
    std::stringstream input("user response\n");
    std::streambuf* oldIn = std::cin.rdbuf(input.rdbuf());
    
    // Capture stdout
    std::stringstream output;
    std::streambuf* oldOut = std::cout.rdbuf(output.rdbuf());
    
    std::vector<std::unique_ptr<Object>> args;
    args.push_back(std::make_unique<String>("Enter something: "));
    auto result = stdLib.callFunction("input", args);
    
    // Restore
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    
    REQUIRE(result != nullptr);
    REQUIRE(result->type() == STRING_OBJ);
    REQUIRE(static_cast<String*>(result.get())->value == "user response");
    REQUIRE(output.str() == "Enter something: ");
}

TEST_CASE("StandardLibrary - len function with string", "[stdlib][len]") {
    StandardLibrary stdLib;
    
    std::vector<std::unique_ptr<Object>> args;
    args.push_back(std::make_unique<String>("hello"));
    
    auto result = stdLib.callFunction("len", args);
    
    REQUIRE(result != nullptr);
    REQUIRE(result->type() == INTEGER_OBJ);
    REQUIRE(static_cast<Integer*>(result.get())->value == 5);
}

TEST_CASE("StandardLibrary - len with empty string", "[stdlib][len]") {
    StandardLibrary stdLib;
    
    std::vector<std::unique_ptr<Object>> args;
    args.push_back(std::make_unique<String>(""));
    
    auto result = stdLib.callFunction("len", args);
    
    REQUIRE(result != nullptr);
    REQUIRE(result->type() == INTEGER_OBJ);
    REQUIRE(static_cast<Integer*>(result.get())->value == 0);
}

TEST_CASE("StandardLibrary - function not found", "[stdlib][error]") {
    StandardLibrary stdLib;
    
    std::vector<std::unique_ptr<Object>> args;
    auto result = stdLib.callFunction("nonexistent", args);
    
    REQUIRE(result != nullptr);
    REQUIRE(result->type() == ERROR_OBJ);
}

TEST_CASE("StandardLibrary - input reads line", "[stdlib][input]") {
    StandardLibrary stdLib;
    
    // Simulate multi-line input
    std::stringstream input("first line\nsecond line\n");
    std::streambuf* oldIn = std::cin.rdbuf(input.rdbuf());
    
    std::vector<std::unique_ptr<Object>> args;
    auto result1 = stdLib.callFunction("input", args);
    auto result2 = stdLib.callFunction("input", args);
    
    // Restore stdin
    std::cin.rdbuf(oldIn);
    
    REQUIRE(result1 != nullptr);
    REQUIRE(result1->type() == STRING_OBJ);
    REQUIRE(static_cast<String*>(result1.get())->value == "first line");
    
    REQUIRE(result2 != nullptr);
    REQUIRE(result2->type() == STRING_OBJ);
    REQUIRE(static_cast<String*>(result2.get())->value == "second line");
}

TEST_CASE("StandardLibrary - input with numeric input", "[stdlib][input]") {
    StandardLibrary stdLib;
    
    // Input a number as string
    std::stringstream input("42\n");
    std::streambuf* oldIn = std::cin.rdbuf(input.rdbuf());
    
    std::vector<std::unique_ptr<Object>> args;
    auto result = stdLib.callFunction("input", args);
    
    // Restore stdin
    std::cin.rdbuf(oldIn);
    
    REQUIRE(result != nullptr);
    REQUIRE(result->type() == STRING_OBJ);
    REQUIRE(static_cast<String*>(result.get())->value == "42");
}

TEST_CASE("StandardLibrary - input with empty line", "[stdlib][input]") {
    StandardLibrary stdLib;
    
    // Input empty line
    std::stringstream input("\n");
    std::streambuf* oldIn = std::cin.rdbuf(input.rdbuf());
    
    std::vector<std::unique_ptr<Object>> args;
    auto result = stdLib.callFunction("input", args);
    
    // Restore stdin
    std::cin.rdbuf(oldIn);
    
    REQUIRE(result != nullptr);
    REQUIRE(result->type() == STRING_OBJ);
    REQUIRE(static_cast<String*>(result.get())->value == "");
}





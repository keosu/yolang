# Yolang Testing Guide

## Overview

Yolang uses a comprehensive testing framework based on Catch2 to ensure code quality and facilitate test-driven development (TDD).

## Test Framework

### Catch2

We use Catch2 v3.x for its modern C++ testing capabilities:
- Header-only integration
- BDD-style test organization
- Rich assertion macros
- Tag-based test filtering
- Excellent error messages

### Test Types

1. **Unit Tests** - Test individual components in isolation (using inline source code)
2. **Integration Tests** - Test component interactions
3. **End-to-End Tests** - Test complete user workflows (using example .yo files)

## Writing Tests

### Basic Test Structure

```cpp
#include <catch2/catch_test_macros.hpp>

TEST_CASE("Description of what is being tested", "[tag]") {
    // Arrange
    auto input = setup_test_data();
    
    // Act
    auto result = function_under_test(input);
    
    // Assert
    REQUIRE(result == expected_value);
}
```

### Unit Tests with Inline Source Code

**Preferred approach for unit tests**: Use inline source code for fast, self-contained tests.

```cpp
TEST_CASE("Variable declaration", "[syntax][variables]") {
    std::string input = R"(
        let x = 42;
        x
    )";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}
```

**Benefits**:
- No external file dependencies
- Faster test execution
- Self-documenting tests
- Easy to modify and maintain

### Integration Tests with Example Files

**Approach for complete applications**: Use example .yo files in `tests/examples/`.

```cpp
TEST_CASE("End-to-end: fibonacci example", "[e2e][examples]") {
    std::string path = "../tests/examples/fibonacci.yo";
    std::string input = readFile(path);
    
    if (input.empty()) {
        SKIP("Example file not found: " + path);
    }
    
    Lexer lexer(input, path);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
    
    Compiler compiler;
    compiler.compile(*program);
    
    VM vm(compiler.getInstructions(), compiler.getConstants());
    auto result = vm.run();
    
    REQUIRE(result != nullptr);
}
```

**When to use**:
- Testing complete, realistic programs
- Integration testing
- Documentation examples
- Performance benchmarks

### Assertions

```cpp
// Basic assertions
REQUIRE(condition);              // Must pass
CHECK(condition);                // Can fail, test continues

// Comparisons
REQUIRE(a == b);
REQUIRE(a != b);
REQUIRE(a < b);
REQUIRE(a > b);

// Exceptions
REQUIRE_THROWS(function());
REQUIRE_THROWS_AS(function(), std::exception);
REQUIRE_NOTHROW(function());
```

### Sections

Organize related tests:

```cpp
TEST_CASE("Parser tests", "[parser]") {
    Parser parser;
    
    SECTION("parses let statements") {
        // test code
    }
    
    SECTION("parses while loops") {
        // test code
    }
}
```

## Test Organization

### Unit Tests

Located in `tests/unit/`, one file per component:

**tests/unit/lexer_test.cpp**
```cpp
TEST_CASE("Lexer handles keywords", "[lexer]") {
    Lexer lexer("let x = 5");
    // test implementation
}
```

### Integration Tests

Located in `tests/integration/`:

**tests/integration/end_to_end_test.cpp**
```cpp
TEST_CASE("End-to-end: full program execution", "[e2e]") {
    // Test complete pipeline
}
```

## Running Tests

### Command Line

```bash
# All tests
xmake test

# Specific suite
xmake test unit_tests
xmake test integration_tests

# Verbose output
xmake test -v

# Direct execution with tag filtering
./build/tests/unit_tests "[lexer]"
./build/tests/unit_tests "[parser][errors]"
```

### Test Output

```
===============================================================================
All tests passed (X assertions in Y test cases)
```

## Test-Driven Development Workflow

### 1. Red Phase - Write Failing Test

```cpp
TEST_CASE("Parser handles for loops", "[parser]") {
    std::string input = "for (let i = 0; i < 10; let i = i + 1) { }";
    Lexer lexer(input);
    Parser parser(lexer);
    
    auto program = parser.parseProgram();
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}
```

### 2. Green Phase - Make It Pass

Implement the minimum code to pass the test.

### 3. Refactor Phase - Improve Code

Clean up while keeping tests green.

## Testing Best Practices

### 1. Test One Thing at a Time

```cpp
// Good
TEST_CASE("Lexer recognizes INT token", "[lexer]") {
    Lexer lexer("42");
    Token tok = lexer.nextToken();
    REQUIRE(tok.type == Token::INT);
}

// Bad - testing multiple things
TEST_CASE("Lexer works", "[lexer]") {
    // tests many different tokens
}
```

### 2. Use Descriptive Names

```cpp
// Good
TEST_CASE("Parser reports error on missing semicolon", "[parser][errors]")

// Bad
TEST_CASE("Test 1", "[parser]")
```

### 3. Arrange-Act-Assert Pattern

```cpp
TEST_CASE("VM executes addition", "[vm]") {
    // Arrange
    std::string input = "5 + 3";
    auto bytecode = compile(input);
    
    // Act
    VM vm(bytecode);
    auto result = vm.run();
    
    // Assert
    REQUIRE(result->type() == INTEGER_OBJ);
    REQUIRE(static_cast<Integer*>(result.get())->value == 8);
}
```

### 4. Test Error Cases

```cpp
TEST_CASE("Parser handles unterminated string", "[parser][errors]") {
    std::string input = "let x = \"unterminated;";
    Lexer lexer(input);
    Parser parser(lexer);
    
    auto program = parser.parseProgram();
    REQUIRE(parser.hasErrors());
}
```

### 5. Use Test Fixtures

For repeated setup:

```cpp
class ParserFixture {
protected:
    std::unique_ptr<Program> parse(const std::string& input) {
        Lexer lexer(input);
        Parser parser(lexer);
        return parser.parseProgram();
    }
};

TEST_CASE_METHOD(ParserFixture, "Parse let statement", "[parser]") {
    auto program = parse("let x = 5;");
    REQUIRE(program != nullptr);
}
```

## Testing Different Components

### Lexer Tests

```cpp
TEST_CASE("Lexer tracks line numbers", "[lexer]") {
    Lexer lexer("let x = 5;\nlet y = 10;");
    
    // Skip to second line
    while (lexer.getLine() == 1) {
        lexer.nextToken();
    }
    
    REQUIRE(lexer.getLine() == 2);
}
```

### Parser Tests

```cpp
TEST_CASE("Parser error recovery", "[parser][errors]") {
    std::string input = "let x 5; let y = 10;"; // error on first line
    Lexer lexer(input);
    Parser parser(lexer);
    
    auto program = parser.parseProgram();
    
    // Should recover and parse second statement
    REQUIRE(program->statements.size() == 2);
    REQUIRE(parser.hasErrors());
}
```

### VM Tests

```cpp
TEST_CASE("VM handles division by zero", "[vm][errors]") {
    std::string input = "let x = 10 / 0;";
    auto bytecode = compile(input);
    
    VM vm(bytecode);
    auto result = vm.run();
    
    REQUIRE(result->type() == ERROR_OBJ);
}
```

## Continuous Integration

Tests are run automatically on:
- Every commit
- Pull requests
- Before releases

Ensure all tests pass before committing:

```bash
xmake clean
xmake
xmake test
```

## Test Coverage

While we don't have automated coverage tools yet, aim for:
- 100% of public API
- All error paths
- Edge cases
- Boundary conditions

## Debugging Tests

### Run Single Test

```bash
./build/tests/unit_tests "Lexer handles keywords"
```

### Add Debug Output

```cpp
TEST_CASE("Debug test", "[debug]") {
    auto result = function();
    std::cout << "Result: " << result << std::endl;
    REQUIRE(result == expected);
}
```

### Use Debugger

```bash
gdb ./build/tests/unit_tests
(gdb) run "Lexer handles keywords"
(gdb) break lexer.cpp:42
(gdb) continue
```

## Common Testing Patterns

### Testing with Fixtures

```cpp
std::string readFixture(const std::string& name) {
    std::ifstream file("fixtures/" + name);
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

TEST_CASE("Parse fixture file", "[parser][fixture]") {
    auto input = readFixture("basic/test.yo");
    // test implementation
}
```

### Parameterized Tests

```cpp
TEST_CASE("Arithmetic operations", "[vm]") {
    struct TestCase {
        std::string input;
        int expected;
    };
    
    std::vector<TestCase> cases = {
        {"5 + 3", 8},
        {"10 - 2", 8},
        {"4 * 2", 8},
        {"16 / 2", 8}
    };
    
    for (const auto& tc : cases) {
        auto result = execute(tc.input);
        REQUIRE(result == tc.expected);
    }
}
```

## Future Enhancements

- [ ] Code coverage reporting
- [ ] Performance benchmarks
- [ ] Fuzzing tests
- [ ] Property-based testing
- [ ] Mutation testing

## Resources

- [Catch2 Documentation](https://github.com/catchorg/Catch2/tree/devel/docs)
- [Test-Driven Development by Kent Beck](https://www.amazon.com/Test-Driven-Development-Kent-Beck/dp/0321146530)
- [xUnit Test Patterns](http://xunitpatterns.com/)


# Yolang Test Suite

This directory contains the comprehensive test suite for the Yolang programming language.

## Test Structure

```
tests/
├── unit/                    # Unit tests (inline source code)
│   ├── lexer_test.cpp      # Lexer tests
│   ├── parser_test.cpp     # Parser tests
│   ├── vm_test.cpp         # VM tests
│   ├── syntax_test.cpp     # Basic syntax tests
│   ├── control_flow_test.cpp # Control flow tests
│   ├── function_test.cpp   # Function tests
│   ├── error_test.cpp      # Error handling tests
│   └── compiler_test.cpp   # Compiler tests
├── integration/             # Integration tests
│   └── end_to_end_test.cpp # Full pipeline tests using examples
├── examples/                # Complete example applications (.yo files)
│   ├── simple_program.yo   # Basic program
│   ├── fibonacci.yo        # Fibonacci sequence
│   ├── calculator.yo       # Simple calculator
│   ├── while_loops.yo      # While loop examples
│   └── nested_loops.yo     # Nested loop examples
└── src/                     # Test utilities
    └── debug/               # Debug tools
```

## Running Tests

### Run All Tests
```bash
xmake test
```

### Run Specific Test Suite
```bash
xmake test unit_tests
xmake test integration_tests
```

### Build Tests Without Running
```bash
xmake -a                    # Build all including tests
xmake build unit_tests
xmake build integration_tests
```

### Run Tests with Verbose Output
```bash
xmake test -v
```

### Run Tests Directly
```bash
./build/tests/unit_tests
./build/tests/integration_tests
```

## Test Categories

### Unit Tests (Inline Source Code)

Unit tests use inline source code for fast execution without external files:

#### 1. **Lexer Tests** (`lexer_test.cpp`)
- Token recognition
- Keywords and identifiers
- Operators and delimiters
- String literals
- Comments
- Line number tracking

#### 2. **Parser Tests** (`parser_test.cpp`)
- Let statements
- Expressions
- While loops
- If-else statements
- Error detection

#### 3. **VM Tests** (`vm_test.cpp`)
- Arithmetic operations
- Comparison operations
- While loop execution
- Stack management

#### 4. **Syntax Tests** (`syntax_test.cpp`) - NEW
- Variable declarations
- Integer, string, boolean literals
- Arithmetic operators (+, -, *, /)
- Comparison operators (<, >, ==, !=, <=, >=)
- Expression precedence
- Parentheses grouping

#### 5. **Control Flow Tests** (`control_flow_test.cpp`) - NEW
- If statements
- If-else statements
- Nested if-else
- While loops
- Nested loops
- Mixed control structures

#### 6. **Function Tests** (`function_test.cpp`) - NEW
- Function definitions
- Function calls
- Parameter passing
- Return statements
- Built-in functions (print)

#### 7. **Error Tests** (`error_test.cpp`) - NEW
- Lexer errors (illegal characters, unterminated strings)
- Parser errors (syntax errors, missing tokens)
- Error recovery mechanisms
- Source location tracking
- ErrorReporter functionality

#### 8. **Compiler Tests** (`compiler_test.cpp`) - NEW
- Bytecode generation
- Constants pool management
- Instruction sequences
- Jump instructions (for loops and conditionals)
- Opcode verification

### Integration Tests

Integration tests verify complete example applications from `examples/`:

- Simple program execution
- Fibonacci sequence
- Calculator operations
- While loops
- Nested loops

## Writing Tests

### Unit Tests with Inline Source

Example using inline source code:

```cpp
#include <catch2/catch_test_macros.hpp>
#include "lexer.h"
#include "parser.h"

TEST_CASE("Variable declaration", "[syntax][variables]") {
    std::string input = "let x = 42;";
    
    Lexer lexer(input);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    REQUIRE(program != nullptr);
    REQUIRE(!parser.hasErrors());
}
```

### Integration Tests with Example Files

Example using external .yo files:

```cpp
TEST_CASE("End-to-end: fibonacci example", "[e2e][examples]") {
    std::string path = "../tests/examples/fibonacci.yo";
    std::string input = readFile(path);
    
    Lexer lexer(input, path);
    Parser parser(lexer);
    auto program = parser.parseProgram();
    
    Compiler compiler;
    compiler.compile(*program);
    
    VM vm(compiler.getInstructions(), compiler.getConstants());
    auto result = vm.run();
    
    REQUIRE(result != nullptr);
}
```

## Test Examples

Example applications in `examples/` directory:

### Simple Program (`simple_program.yo`)
Basic variable declaration and printing

### Fibonacci (`fibonacci.yo`)
Fibonacci sequence generation using while loops

### Calculator (`calculator.yo`)
Basic arithmetic operations

### While Loops (`while_loops.yo`)
Comprehensive while loop examples

### Nested Loops (`nested_loops.yo`)
Nested loop structures

## Test Tags

Tests are organized with tags for selective execution:

- `[lexer]` - Lexer tests
- `[parser]` - Parser tests
- `[vm]` - VM tests
- `[syntax]` - Basic syntax tests
- `[variables]` - Variable tests
- `[arithmetic]` - Arithmetic operations
- `[comparison]` - Comparison operators
- `[control_flow]` - Control flow tests
- `[if]` - If statement tests
- `[while]` - While loop tests
- `[function]` - Function tests
- `[builtin]` - Built-in functions
- `[error]` - Error handling tests
- `[compiler]` - Compiler tests
- `[e2e]` - End-to-end tests
- `[examples]` - Tests using example files

Run tests by tag:
```bash
./build/tests/unit_tests "[lexer]"
./build/tests/unit_tests "[syntax]"
./build/tests/unit_tests "[error]"
./build/tests/integration_tests "[examples]"
```

## Test-Driven Development Workflow

When adding new features:

1. **Write a failing test first**
   - Add test to appropriate unit test file
   - Use inline source code for quick testing

2. **Implement the feature**
   - Implement in source files

3. **Run tests to verify**
   ```bash
   xmake test
   ```

4. **Refactor if needed**
   - Keep tests passing

Example workflow:
```bash
# 1. Add test to tests/unit/syntax_test.cpp
# 2. Build and run
xmake build unit_tests
./build/tests/unit_tests "[syntax]"

# 3. Implement feature in src/
# 4. Re-run tests
xmake test

# 5. Add integration example if needed
# Create tests/examples/new_feature.yo
# Add test in tests/integration/end_to_end_test.cpp
```

## Test Statistics

Current test coverage:
- **Unit Tests**: 8 test files with 100+ test cases
- **Integration Tests**: 6 example applications
- **Total**: 100+ assertions
- **Pass Rate**: Target 100%

## Dependencies

Tests require:
- **Catch2 v3.x** (required) - Modern C++ testing framework
- **spdlog v1.16.0** (required) - Logging system

## Best Practices

When adding tests:

1. **Use descriptive test names**
   - Good: `TEST_CASE("Variable declaration with integer", "[syntax][variables]")`
   - Bad: `TEST_CASE("Test1", "[test]")`

2. **Add appropriate tags**
   - Multiple tags are encouraged
   - Helps with selective test execution

3. **Test both success and error cases**
   - Normal execution path
   - Error conditions
   - Edge cases

4. **Prefer inline source for unit tests**
   - Faster execution
   - Self-contained
   - Easy to understand

5. **Use examples/ for complete applications**
   - Real-world use cases
   - Integration testing
   - Documentation purposes

6. **Update this README**
   - When adding new test categories
   - When adding new tags
   - When restructuring tests

## Contributing

For detailed testing guidelines, see [`docs/testing_guide.md`](../docs/testing_guide.md).

For error handling patterns, see [`docs/error_handling.md`](../docs/error_handling.md).

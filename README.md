# Yolang Programming Language

Yolang ("yo" for short) is a simple programming language implemented in C++ with support for:
- Variable declarations and assignments
- Arithmetic expressions
- Control flow (if/else, while, for)
- Functions and closures
- Arrays and dictionaries
- Built-in print and input functions

## Building

To build Yolang, you need:
- C++ compiler with C++17 support
- LLVM development libraries (optional, for LLVM backend)
- xmake build system

```bash
# Build all targets
xmake

# Build interpreter only
xmake -t=yointerp

# Build compiler only
xmake -t=yolang

# Build compiler with executable generation
xmake -t=yolangc

## Running

Yolang can be run in two modes:

### Interpreter mode
```bash
./bin/yointerp <source_file>
```

### Compiler mode
```bash
# Compile to LLVM IR
./bin/yolang <source_file>

# Compile to executable
./bin/yolangc <source_file> [output_file]

## Language Example

```python
let x = 5;
let y = 10;
let add = fn(a, b) {
  a + b;
};

add(x, y);

// Control flow
if (x < y) {
    print("x is less than y");
} else {
    print("x is greater than or equal to y");
}

// Arrays and dictionaries
let arr = [1, 2, 3, 4, 5];
let dict = {"name": "yolang", "type": "language"};

// Loops
let i = 0;
while (i < 3) {
    print("While loop iteration:", i);
    i = i + 1;
}

for (let j = 0; j < 3; j = j + 1) {
    print("For loop iteration:", j);
}

// Input/output
let name = input("Enter your name: ");
print("Hello,", name);
```

## Project Structure

- `include/`: Header files
- `src/`: Source files
  - `frontend/`: Lexer and parser
  - `vm/`: Virtual machine for bytecode execution
  - `backend/`: Code generation (bytecode and LLVM)
  - `std/`: Standard library
- `tests/`: Test files
- `xmake.lua`: Build configuration

## Implementation Details

Yolang includes:
- Lexer for tokenizing source code
- Parser for building AST
- Interpreter for executing AST directly
- Compiler for generating LLVM IR
- Executable generator that compiles to native binaries

## Current LLVM Implementation

The LLVM code generation is currently a basic framework that:
- Can parse all language constructs into AST
- Has stubbed implementations for all major language features
- Can generate minimal LLVM IR that compiles to executable binaries
- Has partial support for built-in functions like `print`

However, it does not yet:
- Generate complete LLVM IR for all language features
- Properly handle variables and scoping
- Generate optimized code
- Fully implement all built-in functions

## Test Files

The `tests/` directory contains several test files demonstrating language features:

- `basic_test.yo` - Basic language features including variable declarations and simple expressions
- `math_operations_test.yo` - Mathematical operations (addition, subtraction, multiplication, division)
- `expressions_test.yo` - Various expressions including arithmetic and comparison operations
- `function_test.yo` - Function definitions and closures
- `function_call_test.yo` - Function calls with parameters and return values
- `data_structure_test.yo` - Array and dictionary data structures
- `control_flow_test.yo` - Control flow statements (if/else, while loops)
- `print_test.yo` - Print statements with multiple arguments
- `llvm_test.yo` - LLVM IR generation test
- `exec_test.yo` - Executable compilation test
- `test.yo` - Original simple test case
- `test2.yo` - Comprehensive test with all language features

Example usage:
```bash
# Run with interpreter
./bin/yointerp tests/basic_test.yo

# Compile to executable and run
./bin/yolangc tests/basic_test.yo basic_test
./basic_test
```

## Running Tests

Tests can be run manually using the following patterns:

```bash
# Run a test with the interpreter
./bin/yointerp tests/<test_file>.yo

# Compile a test to an executable and run
./bin/yolangc tests/<test_file>.yo test_output/<test_name>
./test_output/<test_name>

# Generate LLVM IR for a test
./bin/yolang tests/<test_file>.yo
```

For automated testing, you can create a simple test script:

```bash
#!/bin/bash
TESTS=("basic_test" "math_operations_test" "expressions_test" "function_test")

for test in "${TESTS[@]}"; do
    echo "Testing $test..."
    ./bin/yolangc tests/$test.yo test_output/$test
    if [ $? -eq 0 ]; then
        ./test_output/$test
        echo "$test: PASSED"
    else
        echo "$test: FAILED"
    fi
done
```

It's recommended to create a `test_output/` directory to store compiled test executables:
```bash
mkdir -p test_output
```

## Dependencies

- C++17 compatible compiler
- xmake build system
- LLVM development libraries (for compilation support)
- Clang compiler (for final compilation step)

## Future Work

1. Complete LLVM IR generation for all language constructs
2. More comprehensive standard library
3. Error handling and reporting
4. Performance optimizations
5. Additional language features
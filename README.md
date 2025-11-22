# Yolang Programming Language

Yolang ("yo" for short) is a programming language designed to be similar to Python but compiled. It supports both interpretation through a virtual machine and compilation to native binaries.

## Features

- Python-like syntax
- Both interpreted and compiled execution modes
- Lexer, parser, and AST generation
- Bytecode generation for interpretation
- LLVM IR generation for native compilation
- Basic standard library
- Control flow statements (if/else, while, for)
- Data structures (arrays, dictionaries)
- Console input/output

## Building

This project uses xmake as the build system. To build:

```
xmake
```

This will generate three executables in the `bin/` directory:
- `yolang`: The compiler that generates LLVM IR
- `yolangc`: The compiler that generates executable binaries
- `yointerp`: A bytecode interpreter

## Usage

### Interpretation Mode

```
./bin/yointerp script.yo
```

### LLVM IR Generation

```
./bin/yolang script.yo
```

This will output LLVM IR to stdout.

### Binary Compilation

```
./bin/yolangc script.yo [output_executable]
```

This will compile the script to a native executable binary.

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

## Implementation Status

The project currently includes:

1. ✅ Lexer with support for identifiers, numbers, strings, operators, and keywords
2. ✅ Parser with support for expressions, statements, control flow, and data structures
3. ✅ AST representation for all language constructs
4. ✅ Bytecode generation and VM execution
5. ✅ Basic standard library with print/input functions
6. ✅ LLVM IR generation
7. ✅ Native binary compilation

## Test Files

All test files are located in the `tests/` directory:

- `simple_test.yo`: Basic variable declarations
- `function_test.yo`: Function definitions
- `function_call_test.yo`: Function calls
- `data_structure_test.yo`: Arrays and dictionaries
- `control_flow_test.yo`: If/else statements
- `print_test.yo`: Print statements
- `exec_test.yo`: Executable compilation test
- `test.yo`: Original simple test
- `test2.yo`: Complex test with all features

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
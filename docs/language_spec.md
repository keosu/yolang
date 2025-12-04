# Yolang Language Specification

## 1. Syntax

Yolang is a simple programming language with C-like syntax. Here are the main syntactic elements:

### 1.1 Comments
- Single-line comments start with `//`
- Example: `// This is a comment`

### 1.2 Variables
- Variables are declared with `let` keyword
- Syntax: `let identifier = expression;`
- Example: `let x = 5;`

### 1.3 Data Types
- Integer literals: `5`, `10`, `42`
- String literals: `"hello"`, `"world"`
- Boolean literals: `true`, `false`
- Null value: `null`
- **Array literals**: `[1, 2, 3]`, `["a", "b", "c"]`, `[]`
- **Hash literals (dictionaries)**: `{"key": "value", "age": 30}`, `{}`

### 1.4 Expressions
- Arithmetic expressions: `+`, `-`, `*`, `/`
- Comparison expressions: `>`, `<`, `==`, `!=`
- Logical expressions: `!` (not)
- Grouping with parentheses: `(expression)`

### 1.5 Control Flow
- Conditional statements:
  ```
  if (condition) {
      // consequence block
  } else {
      // alternative block
  }
  ```

### 1.6 Data Structures

#### Arrays
Arrays are ordered collections of values:
```yo
// Create arrays
let numbers = [1, 2, 3, 4, 5];
let mixed = [1, "hello", true];
let empty = [];

// Arrays can contain any type
let nested = [[1, 2], [3, 4]];

// Print arrays
print(numbers);  // Output: [1, 2, 3, 4, 5]
```

**Features**:
- Mixed type elements
- Empty arrays supported
- Nested arrays (one level deep)

**Limitations**:
- Index access not yet implemented (`arr[0]`)
- Deep nesting (>1 level) displays as null

#### Hash/Dictionary
Hash tables (dictionaries) store key-value pairs:
```yo
// Create hashes
let person = {"name": "Alice", "age": 30};
let config = {"debug": true, "port": 8080};
let empty_dict = {};

// Print hashes
print(person);  // Output: {name: Alice, age: 30}
```

**Features**:
- String keys (must be quoted)
- Any value types
- Empty hashes supported

**Limitations**:
- Key access not yet implemented (`hash["key"]`)
- Keys must be string literals (not variables)

### 1.7 Functions
- Built-in functions: `print(...)`, `input(...)`
- Function calls: `functionName(arguments)`

### 1.8 Statements
- Expression statements: `expression;`
- Block statements: `{ statement1; statement2; ... }`

## 2. AST (Abstract Syntax Tree) Format

The AST represents the parsed structure of Yolang programs. Each node in the AST corresponds to a syntactic element:

### 2.1 Program
- Root node containing a list of statements

### 2.2 Statements
- `LetStatement`: Variable declaration
  - `name`: identifier name
  - `expression`: assigned expression
- `ReturnStatement`: Return statement (not fully implemented)
  - `expression`: returned expression
- `ExpressionStatement`: Expression used as a statement
  - `expression`: the expression
- `BlockStatement`: Block of statements
  - `statements`: list of statements

### 2.3 Expressions
- `IntegerLiteral`: Integer value
  - `value`: integer value
- `StringLiteral`: String value
  - `value`: string value
- `BooleanLiteral`: Boolean value
  - `value`: boolean value
- `Identifier`: Variable reference
  - `value`: identifier name
- `PrefixExpression`: Unary operation
  - `operator`: operator (e.g., `!`, `-`)
  - `right`: operand expression
- `InfixExpression`: Binary operation
  - `left`: left operand
  - `operator`: operator (e.g., `+`, `-`, `*`, `/`, `==`, `!=`, `>`, `<`)
  - `right`: right operand
- `IfExpression`: Conditional expression
  - `condition`: condition expression
  - `consequence`: block executed if condition is true
  - `alternative`: block executed if condition is false
- `FunctionLiteral`: Function definition (not fully implemented)
  - `parameters`: list of parameter identifiers
  - `body`: function body block
- `CallExpression`: Function call
  - `function`: function expression
  - `arguments`: list of argument expressions
- `ArrayLiteral`: Array literal (not fully implemented)
  - `elements`: list of element expressions
- `IndexExpression`: Array indexing (not fully implemented)
  - `left`: array expression
  - `index`: index expression
- `HashLiteral`: Hash map literal (not fully implemented)
  - `pairs`: key-value pairs

## 3. Bytecode Instructions

Yolang compiles to bytecode that is executed by a virtual machine. Here are the supported opcodes:

### 3.1 Constants and Variables
- `OpConstant`: Load a constant value
  - Args: 2-byte constant index
- `OpSetGlobal`: Set a global variable
  - Args: 2-byte variable index
- `OpGetGlobal`: Get a global variable
  - Args: 2-byte variable index

### 3.2 Arithmetic Operations
- `OpAdd`: Addition
- `OpSub`: Subtraction
- `OpMul`: Multiplication
- `OpDiv`: Division

### 3.3 Comparison Operations
- `OpEqual`: Equality comparison
- `OpNotEqual`: Inequality comparison
- `OpGreaterThan`: Greater than comparison
- `OpLessThan`: Less than comparison

### 3.4 Logical Operations
- `OpTrue`: Push boolean true
- `OpFalse`: Push boolean false
- `OpBang`: Logical negation
- `OpMinus`: Arithmetic negation

### 3.5 Control Flow
- `OpJump`: Unconditional jump
  - Args: 2-byte position
- `OpJumpNotTruthy`: Jump if value is not truthy
  - Args: 2-byte position

### 3.6 Stack Operations
- `OpPop`: Pop value from stack
- `OpNull`: Push null value

### 3.7 Function Calls
- `OpCall`: Call a function
  - Args: 2-byte argument count
- `OpReturnValue`: Return from function with value
- `OpReturn`: Return from function with null

### 3.8 Data Structures
- `OpArray`: Create array
  - Args: 2-byte element count
- `OpHash`: Create hash map
  - Args: 2-byte pair count

## 4. Built-in Functions

### 4.1 Input/Output Functions

#### `print(...)`
Prints arguments to standard output, separated by spaces.

**Syntax**: `print(arg1, arg2, ...)`

**Parameters**: Any number of arguments (Integer, String, Boolean, etc.)

**Return**: null

**Examples**:
```yo
print("Hello, World!");           // Output: Hello, World!
print("The answer is:", 42);      // Output: The answer is: 42
let x = 10;
print("x =", x);                  // Output: x = 10
```

#### `input([prompt])`
Reads a line of text from standard input.

**Syntax**: `input()` or `input(prompt)`

**Parameters**: 
- `prompt` (optional): String to display before reading input

**Return**: String containing the input line (without trailing newline)

**Examples**:
```yo
// With prompt
let name = input("What is your name? ");
print("Hello,", name);

// Without prompt
let age = input();
print("Age:", age);

// Interactive program
let x = input("Enter first number: ");
let y = input("Enter second number: ");
print("You entered:", x, "and", y);
```

### 4.2 Array Functions

#### `len(value)`
Returns the length of a string or array.

**Syntax**: `len(value)`

**Parameters**: String or Array

**Return**: Integer (length)

**Examples**:
```yo
let s = "hello";
print(len(s));  // Output: 5
```

#### `first(array)`, `rest(array)`, `push(array, value)`
Array manipulation functions (partial implementation).

**Note**: These functions are partially implemented and may not work as expected in all cases.

## 5. Execution Model

Yolang programs can be executed in two ways:

1. **Compilation**: Source code is compiled to native executable using LLVM
2. **Interpretation**: Source code is compiled to bytecode and executed by a virtual machine

The interpreter is primarily used for debugging and educational purposes, while the compiler is used for production execution.
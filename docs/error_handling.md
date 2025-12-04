# Yolang Error Handling

## Overview

Yolang implements a comprehensive error handling system with:
- Detailed error messages
- Source location tracking
- Error recovery in parser
- Runtime error detection
- Logging integration

## Error System Architecture

### Error Types

```cpp
enum class ErrorType {
    LEXER_ERROR,      // Tokenization errors
    PARSER_ERROR,     // Syntax errors
    COMPILER_ERROR,   // Code generation errors
    RUNTIME_ERROR,    // Execution errors
    TYPE_ERROR        // Type mismatches
};
```

### Source Location

All errors include source location:

```cpp
struct SourceLocation {
    size_t line;
    size_t column;
    std::string filename;
};
```

### YolangError Class

```cpp
class YolangError {
public:
    ErrorType type;
    std::string message;
    SourceLocation location;
    
    std::string format() const;  // Human-readable error
};
```

## Error Reporting

### ErrorReporter

Collects and manages errors:

```cpp
ErrorReporter reporter;
reporter.reportError(YolangError(
    ErrorType::PARSER_ERROR,
    "Expected semicolon",
    5, 10, "test.yo"
));

if (reporter.hasErrors()) {
    reporter.printErrors();
}
```

## Lexer Error Handling

### Position Tracking

The lexer tracks line and column numbers:

```cpp
Lexer lexer(input, "myfile.yo");
Token tok = lexer.nextToken();

// Access location info
size_t line = lexer.getLine();
size_t col = lexer.getColumn();
SourceLocation loc = lexer.getLocation();
```

### Lexer Errors

```cpp
// Unterminated string
"let x = "hello;
// Error: Unterminated string literal at myfile.yo:1:9

// Unknown escape sequence
"let x = "hello\x world";
// Error: Unknown escape sequence: \x at myfile.yo:1:16

// Illegal character
let x = 5 @ 3;
// Error: Unexpected character: @ at myfile.yo:1:11
```

## Parser Error Handling

### Error Detection

```cpp
Parser parser(lexer);
auto program = parser.parseProgram();

if (parser.hasErrors()) {
    const auto& errors = parser.getErrorReporter().getErrors();
    for (const auto& error : errors) {
        std::cerr << error.format() << std::endl;
    }
}
```

### Error Recovery

The parser attempts to recover from errors:

```cpp
// Input with error:
let x 5;        // Missing '='
let y = 10;     // Valid statement

// Parser will:
// 1. Report error on first line
// 2. Synchronize to next statement
// 3. Continue parsing second line
```

### Synchronization Points

Parser synchronizes at:
- Semicolons
- Statement keywords (`let`, `if`, `while`, `for`, `return`)
- Block boundaries

### Common Parser Errors

```cpp
// Missing semicolon
let x = 5
// Parser Error at file.yo:1:10: Expected SEMICOLON, got END_OF_FILE

// Missing operator
let x 5;
// Parser Error at file.yo:1:7: Expected ASSIGN, got INT

// Mismatched parentheses
if (x > 5 {
// Parser Error at file.yo:1:11: Expected RPAREN, got LBRACE

// Unexpected token
let = 5;
// Parser Error at file.yo:1:5: Expected IDENT, got ASSIGN
```

## Compiler Error Handling

### Type Checking

```cpp
// Runtime type error detection
let x = "hello";
let y = x + 5;  // Type error: can't add string and integer
```

### Scope Errors

```cpp
print(undefined_var);  // Error: undefined variable
```

## Runtime Error Handling

### VM Errors

```cpp
// Division by zero
let x = 10 / 0;
// Runtime Error: division by zero

// Stack overflow
// Runtime Error: stack overflow

// Invalid operation
let x = true + 5;
// Runtime Error: invalid operation on BOOLEAN
```

### Error Propagation

Errors propagate through the VM:

```cpp
VM vm(bytecode, constants);
auto result = vm.run();

if (result->type() == ERROR_OBJ) {
    Error* error = static_cast<Error*>(result.get());
    std::cerr << "Runtime error: " << error->message << std::endl;
}
```

## Logging Integration

### spdlog Integration

```cpp
#include "logger.h"

// Errors are automatically logged
LOG_ERROR("Parse error at {}:{}: {}", line, col, message);
LOG_WARN("Unused variable: {}", varName);
LOG_INFO("Compilation successful");
```

### Log Levels

```cpp
Logger::init(spdlog::level::debug);  // Show all logs
Logger::init(spdlog::level::info);   // Normal operation
Logger::init(spdlog::level::warn);   // Warnings and errors only
Logger::init(spdlog::level::err);    // Errors only
```

## Error Message Format

### Standard Format

```
ErrorType at filename:line:column: message
```

### Examples

```
Lexer Error at test.yo:5:12: Unterminated string literal
Parser Error at test.yo:10:5: Expected SEMICOLON, got INT
Runtime Error at test.yo:15:8: division by zero
```

## Best Practices

### 1. Always Check for Errors

```cpp
// Good
auto program = parser.parseProgram();
if (parser.hasErrors()) {
    return;
}

// Bad - ignoring errors
auto program = parser.parseProgram();
// continue regardless
```

### 2. Provide Context

```cpp
// Good
reportError("Unexpected token '" + tok.literal + "' in expression");

// Bad
reportError("Unexpected token");
```

### 3. Suggest Fixes

```cpp
// Good
reportError("Missing semicolon after statement. Did you forget ';'?");

// Bad
reportError("Syntax error");
```

### 4. Use Appropriate Error Types

```cpp
// Lexer errors
reportError(ErrorType::LEXER_ERROR, "Invalid character");

// Parser errors
reportError(ErrorType::PARSER_ERROR, "Unexpected token");

// Runtime errors
reportError(ErrorType::RUNTIME_ERROR, "Division by zero");
```

## Error Recovery Strategies

### Parser Recovery

```cpp
void Parser::synchronize() {
    nextToken();
    
    while (currentToken.type != Token::END_OF_FILE) {
        // Found statement boundary
        if (peekToken.type == Token::SEMICOLON) {
            nextToken();
            return;
        }
        
        // Found new statement
        switch (peekToken.type) {
            case Token::LET:
            case Token::IF:
            case Token::WHILE:
            case Token::RETURN:
                return;
            default:
                break;
        }
        
        nextToken();
    }
}
```

### VM Error Handling

```cpp
// Graceful degradation
try {
    auto result = vm.run();
} catch (const std::exception& e) {
    LOG_ERROR("VM exception: {}", e.what());
    return nullptr;
}
```

## Testing Error Handling

### Test Error Cases

```cpp
TEST_CASE("Parser detects syntax errors", "[parser][errors]") {
    std::string input = "let x 5;"; // missing =
    Lexer lexer(input);
    Parser parser(lexer);
    
    auto program = parser.parseProgram();
    
    REQUIRE(parser.hasErrors());
    REQUIRE(parser.getErrorReporter().errorCount() > 0);
}
```

### Test Error Messages

```cpp
TEST_CASE("Error messages are descriptive", "[errors]") {
    Lexer lexer("let x = \"unterminated");
    lexer.nextToken();  // LET
    lexer.nextToken();  // x
    lexer.nextToken();  // =
    lexer.nextToken();  // STRING (with error)
    
    // Check that error was reported with clear message
}
```

## Future Enhancements

- [ ] Multi-line error context display
- [ ] Error suggestions/fixes
- [ ] Error severity levels
- [ ] Error code numbers
- [ ] Internationalization
- [ ] IDE integration (LSP)

## Resources

- [Compiler Error Messages](https://clang.llvm.org/diagnostics.html)
- [Error Handling Best Practices](https://www.joelonsoftware.com/2003/10/13/13/)
- [spdlog Documentation](https://github.com/gabime/spdlog)


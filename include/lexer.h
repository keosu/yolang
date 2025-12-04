#ifndef LEXER_H
#define LEXER_H

#include "token.h"
#include "errors.h"
#include <string>
#include <cctype>

class Lexer {
private:
    std::string input;
    size_t position;
    size_t readPosition;
    char ch;
    size_t line;
    size_t column;
    std::string filename;
    ErrorReporter* errorReporter;

    void readChar();
    void skipWhitespace();
    Token lexIdentifier();
    Token lexNumber();
    Token lexString();
    std::string readIdentifier();
    std::string readNumber();
    void reportError(const std::string& message);

public:
    Lexer(const std::string& input, 
          const std::string& filename = "<stdin>",
          ErrorReporter* reporter = nullptr);
    Token nextToken();
    size_t getLine() const { return line; }
    size_t getColumn() const { return column; }
    SourceLocation getLocation() const { return SourceLocation(line, column, filename); }
};

#endif // LEXER_H
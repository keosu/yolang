#ifndef LEXER_H
#define LEXER_H

#include "token.h"
#include <string>
#include <cctype>

class Lexer {
private:
    std::string input;
    size_t position;
    size_t readPosition;
    char ch;

    void readChar();
    void skipWhitespace();
    Token lexIdentifier();
    Token lexNumber();
    Token lexString();
    std::string readIdentifier();
    std::string readNumber();

public:
    Lexer(const std::string& input);
    Token nextToken();
};

#endif // LEXER_H
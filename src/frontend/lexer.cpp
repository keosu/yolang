#include "lexer.h"
#include <iostream>

Lexer::Lexer(const std::string& input) : input(input), position(0), readPosition(0), ch(0) {
    readChar();
}

void Lexer::readChar() {
    if (readPosition >= input.length()) {
        ch = 0; // EOF
    } else {
        ch = input[readPosition];
    }
    position = readPosition;
    readPosition++;
}

Token Lexer::nextToken() {
    Token token;
    
    skipWhitespace();
    
    switch (ch) {
        case '=':
            if (input[readPosition] == '=') {
                readChar(); // consume '='
                token.type = Token::EQ;
                token.literal = "==";
            } else {
                token.type = Token::ASSIGN;
                token.literal = "=";
            }
            break;
        case ';':
            token.type = Token::SEMICOLON;
            token.literal = ";";
            break;
        case ':':
            token.type = Token::COLON;
            token.literal = ":";
            break;
        case ',':
            token.type = Token::COMMA;
            token.literal = ",";
            break;
        case '+':
            token.type = Token::PLUS;
            token.literal = "+";
            break;
        case '-':
            token.type = Token::MINUS;
            token.literal = "-";
            break;
        case '!':
            if (input[readPosition] == '=') {
                readChar(); // consume '='
                token.type = Token::NOT_EQ;
                token.literal = "!=";
            } else {
                token.type = Token::BANG;
                token.literal = "!";
            }
            break;
        case '*':
            token.type = Token::ASTERISK;
            token.literal = "*";
            break;
        case '/':
            token.type = Token::SLASH;
            token.literal = "/";
            break;
        case '<':
            if (input[readPosition] == '=') {
                readChar(); // consume '='
                token.type = Token::LTE;
                token.literal = "<=";
            } else {
                token.type = Token::LT;
                token.literal = "<";
            }
            break;
        case '>':
            if (input[readPosition] == '=') {
                readChar(); // consume '='
                token.type = Token::GTE;
                token.literal = ">=";
            } else {
                token.type = Token::GT;
                token.literal = ">";
            }
            break;
        case '(':
            token.type = Token::LPAREN;
            token.literal = "(";
            break;
        case ')':
            token.type = Token::RPAREN;
            token.literal = ")";
            break;
        case '{':
            token.type = Token::LBRACE;
            token.literal = "{";
            break;
        case '}':
            token.type = Token::RBRACE;
            token.literal = "}";
            break;
        case '[':
            token.type = Token::LBRACKET;
            token.literal = "[";
            break;
        case ']':
            token.type = Token::RBRACKET;
            token.literal = "]";
            break;
        case '"':
            token = lexString();
            return token;
        case 0:
            token.type = Token::END_OF_FILE;
            token.literal = "";
            break;
        default:
            if (isalpha(ch) || ch == '_') {
                token = lexIdentifier();
                return token;
            } else if (isdigit(ch)) {
                token = lexNumber();
                return token;
            } else {
                token.type = Token::ILLEGAL;
                token.literal = std::string(1, ch);
            }
    }
    
    readChar();
    return token;
}

void Lexer::skipWhitespace() {
    while (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '/') {
        // Handle comments
        if (ch == '/') {
            if (readPosition < input.length() && input[readPosition] == '/') {
                // Skip until end of line
                while (ch != '\n' && ch != 0) {
                    readChar();
                }
                continue;
            }
        }
        
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
            readChar();
        } else {
            break;
        }
    }
}

Token Lexer::lexIdentifier() {
    std::string identifier = readIdentifier();
    Token::Type type;
    
    if (isKeyword(identifier, type)) {
        return {type, identifier};
    } else {
        return {Token::IDENT, identifier};
    }
}

std::string Lexer::readIdentifier() {
    size_t pos = position;
    while (isalpha(ch) || isdigit(ch) || ch == '_') {
        readChar();
    }
    return input.substr(pos, position - pos);
}

Token Lexer::lexNumber() {
    std::string number = readNumber();
    return {Token::INT, number};
}

std::string Lexer::readNumber() {
    size_t pos = position;
    while (isdigit(ch)) {
        readChar();
    }
    return input.substr(pos, position - pos);
}

Token Lexer::lexString() {
    size_t pos = position + 1; // Skip the opening quote
    readChar(); // consume opening quote
    
    while (ch != '"' && ch != 0) {
        readChar();
    }
    
    std::string str = input.substr(pos, position - pos);
    readChar(); // consume closing quote
    
    return {Token::STRING, str};
}
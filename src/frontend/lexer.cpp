#include "lexer.h"
#include "logger.h"
#include <iostream>

Lexer::Lexer(const std::string& input, const std::string& filename, ErrorReporter* reporter) 
    : input(input), position(0), readPosition(0), ch(0), 
      line(1), column(0), filename(filename), errorReporter(reporter) {
    readChar();
}

void Lexer::readChar() {
    if (readPosition >= input.length()) {
        ch = 0; // EOF
    } else {
        ch = input[readPosition];
        if (ch == '\n') {
            line++;
            column = 0;
        } else {
            column++;
        }
    }
    position = readPosition;
    readPosition++;
}

void Lexer::reportError(const std::string& message) {
    if (errorReporter) {
        errorReporter->reportError(
            YolangError(ErrorType::LEXER_ERROR, message, getLocation())
        );
    } else {
        LOG_ERROR("Lexer error at {}:{}: {}", line, column, message);
    }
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
                reportError("Unexpected character: " + token.literal);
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
    std::string value;
    readChar(); // Skip opening quote
    
    while (ch != '"' && ch != 0) {
        if (ch == '\\') {
            readChar();
            switch (ch) {
                case 'n': value += '\n'; break;
                case 't': value += '\t'; break;
                case 'r': value += '\r'; break;
                case '\\': value += '\\'; break;
                case '"': value += '"'; break;
                default:
                    reportError("Unknown escape sequence: \\" + std::string(1, ch));
                    value += ch;
            }
        } else {
            value += ch;
        }
        readChar();
    }
    
    if (ch == 0) {
        reportError("Unterminated string literal");
    }
    
    readChar(); // Skip closing quote
    
    return Token{Token::STRING, value};
}

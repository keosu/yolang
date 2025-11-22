#ifndef TOKEN_H
#define TOKEN_H

#include <string>

struct Token {
    enum Type {
        // Special tokens
        ILLEGAL,
        END_OF_FILE,
        
        // Identifiers and literals
        IDENT,
        INT,
        FLOAT,
        STRING,
        
        // Operators
        ASSIGN,
        PLUS,
        MINUS,
        BANG,
        ASTERISK,
        SLASH,
        
        LT,
        LTE,
        GT,
        GTE,
        
        EQ,
        NOT_EQ,
        
        // Delimiters
        COMMA,
        SEMICOLON,
        COLON,
        
        LPAREN,
        RPAREN,
        LBRACE,
        RBRACE,
        LBRACKET,
        RBRACKET,
        
        // Keywords
        FUNCTION,
        LET,
        IF,
        ELSE,
        RETURN,
        TRUE,
        FALSE,
        WHILE,
        FOR
    } type;
    
    std::string literal;
};

std::string tokenToString(Token::Type type);
bool isKeyword(const std::string& identifier, Token::Type& type);

#endif // TOKEN_H
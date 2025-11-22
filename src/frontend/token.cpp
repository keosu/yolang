#include "token.h"
#include <unordered_map>

std::string tokenToString(Token::Type type) {
    switch (type) {
        case Token::ILLEGAL: return "ILLEGAL";
        case Token::END_OF_FILE: return "EOF";
        case Token::IDENT: return "IDENT";
        case Token::INT: return "INT";
        case Token::FLOAT: return "FLOAT";
        case Token::STRING: return "STRING";
        case Token::ASSIGN: return "=";
        case Token::PLUS: return "+";
        case Token::MINUS: return "-";
        case Token::BANG: return "!";
        case Token::ASTERISK: return "*";
        case Token::SLASH: return "/";
        case Token::LT: return "<";
        case Token::LTE: return "<=";
        case Token::GT: return ">";
        case Token::GTE: return ">=";
        case Token::EQ: return "==";
        case Token::NOT_EQ: return "!=";
        case Token::COMMA: return ",";
        case Token::SEMICOLON: return ";";
        case Token::COLON: return ":";
        case Token::LPAREN: return "(";
        case Token::RPAREN: return ")";
        case Token::LBRACE: return "{";
        case Token::RBRACE: return "}";
        case Token::LBRACKET: return "[";
        case Token::RBRACKET: return "]";
        case Token::FUNCTION: return "FUNCTION";
        case Token::LET: return "LET";
        case Token::IF: return "IF";
        case Token::ELSE: return "ELSE";
        case Token::RETURN: return "RETURN";
        case Token::TRUE: return "TRUE";
        case Token::FALSE: return "FALSE";
        case Token::WHILE: return "WHILE";
        case Token::FOR: return "FOR";
        default: return "UNKNOWN";
    }
}

bool isKeyword(const std::string& identifier, Token::Type& type) {
    static const std::unordered_map<std::string, Token::Type> keywords = {
        {"fn", Token::FUNCTION},
        {"let", Token::LET},
        {"if", Token::IF},
        {"else", Token::ELSE},
        {"return", Token::RETURN},
        {"true", Token::TRUE},
        {"false", Token::FALSE},
        {"while", Token::WHILE},
        {"for", Token::FOR}
    };
    
    auto it = keywords.find(identifier);
    if (it != keywords.end()) {
        type = it->second;
        return true;
    }
    
    return false;
}
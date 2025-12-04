#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include "ast.h"
#include "errors.h"
#include <memory>
#include <unordered_map>

enum Precedence {
    LOWEST,
    EQUALS,      // ==
    LESSGREATER, // > or <
    SUM,         // +
    PRODUCT,     // *
    PREFIX,      // -X or !X
    CALL         // myFunction(X)
};

class Parser {
private:
    Lexer lexer;
    Token currentToken;
    Token peekToken;
    ErrorReporter errorReporter;
    
    std::unordered_map<Token::Type, Precedence> precedences = {
        {Token::EQ, EQUALS},
        {Token::NOT_EQ, EQUALS},
        {Token::LT, LESSGREATER},
        {Token::GT, LESSGREATER},
        {Token::LTE, LESSGREATER},
        {Token::GTE, LESSGREATER},
        {Token::PLUS, SUM},
        {Token::MINUS, SUM},
        {Token::SLASH, PRODUCT},
        {Token::ASTERISK, PRODUCT},
        {Token::LPAREN, CALL}
    };

    void nextToken();
    bool expectPeek(Token::Type type);
    Precedence peekPrecedence();
    Precedence currentPrecedence();
    void reportError(const std::string& message);
    void synchronize();
    
    // Parsing functions
    std::unique_ptr<Statement> parseStatement();
    std::unique_ptr<ExpressionStatement> parseExpressionStatement();
    std::unique_ptr<LetStatement> parseLetStatement();
    std::unique_ptr<ReturnStatement> parseReturnStatement();
    std::unique_ptr<BlockStatement> parseBlockStatement();
    
    // Expression parsing
    std::unique_ptr<Expression> parseExpression(Precedence precedence);
    std::unique_ptr<Expression> parseIdentifier();
    std::unique_ptr<Expression> parseIntegerLiteral();
    std::unique_ptr<Expression> parseStringLiteral();
    std::unique_ptr<Expression> parseBooleanLiteral();
    std::unique_ptr<Expression> parsePrefixExpression();
    std::unique_ptr<Expression> parseInfixExpression(std::unique_ptr<Expression> left);
    std::unique_ptr<Expression> parseGroupedExpression();
    std::unique_ptr<Expression> parseIfExpression();
    std::unique_ptr<Expression> parseWhileExpression();
    std::unique_ptr<Expression> parseForExpression();
    std::unique_ptr<Expression> parseFunctionLiteral();
    std::unique_ptr<Expression> parseCallExpression(std::unique_ptr<Expression> function);
    std::unique_ptr<Expression> parseArrayLiteral();
    std::unique_ptr<Expression> parseHashLiteral();

public:
    Parser(Lexer lexer);
    
    std::unique_ptr<Program> parseProgram();
    const ErrorReporter& getErrorReporter() const { return errorReporter; }
    bool hasErrors() const { return errorReporter.hasErrors(); }
};

#endif // PARSER_H
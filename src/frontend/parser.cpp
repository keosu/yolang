#include "parser.h"
#include "logger.h"
#include <iostream>

Parser::Parser(Lexer lexer) : lexer(lexer) {
    nextToken();
    nextToken();
}

void Parser::nextToken() {
    currentToken = peekToken;
    peekToken = lexer.nextToken();
}

void Parser::reportError(const std::string& message) {
    errorReporter.reportError(
        YolangError(ErrorType::PARSER_ERROR, message, lexer.getLocation())
    );
    LOG_ERROR("Parser error at {}:{}: {}", lexer.getLine(), lexer.getColumn(), message);
}

void Parser::synchronize() {
    // Skip tokens until we reach a statement boundary
    nextToken();
    
    while (currentToken.type != Token::END_OF_FILE) {
        if (peekToken.type == Token::SEMICOLON) {
            nextToken();
            return;
        }
        
        switch (peekToken.type) {
            case Token::LET:
            case Token::IF:
            case Token::WHILE:
            case Token::FOR:
            case Token::RETURN:
            case Token::FUNCTION:
                return;
            default:
                break;
        }
        
        nextToken();
    }
}

std::unique_ptr<Program> Parser::parseProgram() {
    auto program = std::make_unique<Program>();
    
    while (currentToken.type != Token::END_OF_FILE) {
        auto stmt = parseStatement();
        if (stmt) {
            program->statements.push_back(std::move(stmt));
        }
        nextToken();
    }
    
    return program;
}

std::unique_ptr<Statement> Parser::parseStatement() {
    switch (currentToken.type) {
        case Token::LET:
            return parseLetStatement();
        case Token::RETURN:
            return parseReturnStatement();
        default:
            return parseExpressionStatement();
    }
}

std::unique_ptr<LetStatement> Parser::parseLetStatement() {
    auto stmt = std::make_unique<LetStatement>();
    
    if (!expectPeek(Token::IDENT)) {
        return nullptr;
    }
    
    stmt->name = currentToken.literal;
    
    if (!expectPeek(Token::ASSIGN)) {
        return nullptr;
    }
    
    nextToken();
    
    stmt->value = parseExpression(LOWEST);
    
    if (peekToken.type == Token::SEMICOLON) {
        nextToken();
    }
    
    return stmt;
}

std::unique_ptr<ReturnStatement> Parser::parseReturnStatement() {
    auto stmt = std::make_unique<ReturnStatement>();
    
    nextToken();
    
    stmt->returnValue = parseExpression(LOWEST);
    
    if (peekToken.type == Token::SEMICOLON) {
        nextToken();
    }
    
    return stmt;
}

std::unique_ptr<ExpressionStatement> Parser::parseExpressionStatement() {
    auto stmt = std::make_unique<ExpressionStatement>();
    stmt->expression = parseExpression(LOWEST);
    
    if (peekToken.type == Token::SEMICOLON) {
        nextToken();
    }
    
    return stmt;
}

std::unique_ptr<Expression> Parser::parseExpression(Precedence precedence) {
    std::unique_ptr<Expression> left;
    
    switch (currentToken.type) {
        case Token::IDENT:
            left = parseIdentifier();
            break;
        case Token::INT:
            left = parseIntegerLiteral();
            break;
        case Token::STRING:
            left = parseStringLiteral();
            break;
        case Token::TRUE:
        case Token::FALSE:
            left = parseBooleanLiteral();
            break;
        case Token::BANG:
        case Token::MINUS:
            left = parsePrefixExpression();
            break;
        case Token::LPAREN:
            left = parseGroupedExpression();
            break;
        case Token::LBRACKET:
            left = parseArrayLiteral();
            break;
        case Token::LBRACE:
            left = parseHashLiteral();
            break;
        case Token::IF:
            left = parseIfExpression();
            break;
        case Token::WHILE:
            left = parseWhileExpression();
            break;
        case Token::FOR:
            left = parseForExpression();
            break;
        case Token::FUNCTION:
            left = parseFunctionLiteral();
            break;
        default:
            return nullptr;
    }
    
    while (peekToken.type != Token::SEMICOLON && 
           peekToken.type != Token::END_OF_FILE &&
           precedence < peekPrecedence()) {
        switch (peekToken.type) {
            case Token::PLUS:
            case Token::MINUS:
            case Token::SLASH:
            case Token::ASTERISK:
            case Token::EQ:
            case Token::NOT_EQ:
            case Token::LT:
            case Token::LTE:
            case Token::GT:
            case Token::GTE:
                nextToken();
                left = parseInfixExpression(std::move(left));
                break;
            case Token::LPAREN:
                nextToken();
                left = parseCallExpression(std::move(left));
                break;
            default:
                return left;
        }
    }
    
    return left;
}

std::unique_ptr<Expression> Parser::parseIdentifier() {
    auto expr = std::make_unique<Identifier>(currentToken.literal);
    return expr;
}

std::unique_ptr<Expression> Parser::parseIntegerLiteral() {
    try {
        auto expr = std::make_unique<IntegerLiteral>(std::stoll(currentToken.literal));
        return expr;
    } catch (...) {
        return nullptr;
    }
}

std::unique_ptr<Expression> Parser::parseStringLiteral() {
    auto expr = std::make_unique<StringLiteral>(currentToken.literal);
    return expr;
}

std::unique_ptr<Expression> Parser::parseBooleanLiteral() {
    auto expr = std::make_unique<BooleanLiteral>(currentToken.type == Token::TRUE);
    return expr;
}

std::unique_ptr<Expression> Parser::parsePrefixExpression() {
    auto expr = std::make_unique<PrefixExpression>(currentToken.literal);
    nextToken();
    expr->right = parseExpression(PREFIX);
    return expr;
}

std::unique_ptr<Expression> Parser::parseInfixExpression(std::unique_ptr<Expression> left) {
    auto expr = std::make_unique<InfixExpression>(currentToken.literal);
    expr->left = std::move(left);
    Precedence precedence = currentPrecedence();
    nextToken();
    expr->right = parseExpression(precedence);
    return expr;
}

std::unique_ptr<Expression> Parser::parseGroupedExpression() {
    nextToken();
    auto expr = parseExpression(LOWEST);
    if (!expectPeek(Token::RPAREN)) {
        return nullptr;
    }
    return expr;
}

std::unique_ptr<Expression> Parser::parseIfExpression() {
    auto expr = std::make_unique<IfExpression>();
    
    if (!expectPeek(Token::LPAREN)) {
        return nullptr;
    }
    
    nextToken();
    expr->condition = parseExpression(LOWEST);
    
    if (!expectPeek(Token::RPAREN)) {
        return nullptr;
    }
    
    if (!expectPeek(Token::LBRACE)) {
        return nullptr;
    }
    
    expr->consequence = parseBlockStatement();
    
    if (peekToken.type == Token::ELSE) {
        nextToken();
        
        if (!expectPeek(Token::LBRACE)) {
            return nullptr;
        }
        
        expr->alternative = parseBlockStatement();
    }
    
    return expr;
}

std::unique_ptr<Expression> Parser::parseWhileExpression() {
    auto expr = std::make_unique<WhileExpression>();
    
    if (!expectPeek(Token::LPAREN)) {
        return nullptr;
    }
    
    nextToken();
    expr->condition = parseExpression(LOWEST);
    
    if (!expectPeek(Token::RPAREN)) {
        return nullptr;
    }
    
    if (!expectPeek(Token::LBRACE)) {
        return nullptr;
    }
    
    expr->body = parseBlockStatement();
    
    return expr;
}

std::unique_ptr<Expression> Parser::parseForExpression() {
    auto expr = std::make_unique<ForExpression>();
    
    if (!expectPeek(Token::LPAREN)) {
        return nullptr;
    }
    
    // Parse initializer
    nextToken();
    if (currentToken.type != Token::SEMICOLON) {
        expr->initializer = parseStatement();
    }
    
    // Skip semicolon if we didn't parse a statement (since statement parsing consumes it)
    if (currentToken.type == Token::SEMICOLON) {
        nextToken();
    }
    
    // Parse condition
    if (currentToken.type != Token::SEMICOLON) {
        expr->condition = parseExpression(LOWEST);
    }
    
    if (!expectPeek(Token::SEMICOLON)) {
        return nullptr;
    }
    
    // Parse increment
    // NOTE: This should be an expression, but the language needs assignment expressions
    // For now, we support statements in the increment position (non-standard)
    nextToken();
    if (currentToken.type != Token::RPAREN) {
        // Try to parse as expression first
        expr->increment = parseExpression(LOWEST);
    }
    
    if (!expectPeek(Token::RPAREN)) {
        return nullptr;
    }
    
    if (!expectPeek(Token::LBRACE)) {
        return nullptr;
    }
    
    expr->body = parseBlockStatement();
    
    return expr;
}

std::unique_ptr<Expression> Parser::parseFunctionLiteral() {
    auto expr = std::make_unique<FunctionLiteral>();
    
    if (!expectPeek(Token::LPAREN)) {
        return nullptr;
    }
    
    // Parse parameters
    if (peekToken.type != Token::RPAREN) {
        if (peekToken.type != Token::IDENT) {
            return nullptr;
        }
        
        nextToken();
        expr->parameters.push_back(currentToken.literal);
        
        while (peekToken.type == Token::COMMA) {
            nextToken(); // consume comma
            if (peekToken.type != Token::IDENT) {
                return nullptr;
            }
            nextToken(); // consume parameter
            expr->parameters.push_back(currentToken.literal);
        }
    }
    
    if (!expectPeek(Token::RPAREN)) {
        return nullptr;
    }
    
    if (!expectPeek(Token::LBRACE)) {
        return nullptr;
    }
    
    expr->body = parseBlockStatement();
    
    return expr;
}

std::unique_ptr<Expression> Parser::parseCallExpression(std::unique_ptr<Expression> function) {
    auto expr = std::make_unique<CallExpression>();
    expr->function = std::move(function);
    
    // Parse arguments
    nextToken();
    if (currentToken.type != Token::RPAREN) {
        expr->arguments.push_back(parseExpression(LOWEST));
        
        while (peekToken.type == Token::COMMA) {
            nextToken(); // consume comma
            nextToken(); // consume argument
            expr->arguments.push_back(parseExpression(LOWEST));
        }
    }
    
    if (!expectPeek(Token::RPAREN)) {
        return nullptr;
    }
    
    return expr;
}

std::unique_ptr<BlockStatement> Parser::parseBlockStatement() {
    auto block = std::make_unique<BlockStatement>();
    
    nextToken();
    
    while (currentToken.type != Token::RBRACE && currentToken.type != Token::END_OF_FILE) {
        auto stmt = parseStatement();
        if (stmt) {
            block->statements.push_back(std::move(stmt));
        }
        
        // Avoid infinite loop
        if (currentToken.type == Token::END_OF_FILE) {
            break;
        }
        
        // Only advance if we haven't consumed a SEMICOLON or RBRACE
        if (currentToken.type != Token::RBRACE && currentToken.type != Token::SEMICOLON) {
            nextToken();
        } else if (currentToken.type == Token::SEMICOLON) {
            nextToken();
        }
    }
    
    return block;
}

std::unique_ptr<Expression> Parser::parseArrayLiteral() {
    auto expr = std::make_unique<ArrayLiteral>();
    
    nextToken();
    
    // Handle empty array
    if (currentToken.type == Token::RBRACKET) {
        return expr;
    }
    
    // Parse first element
    expr->elements.push_back(parseExpression(LOWEST));
    
    // Parse remaining elements
    while (peekToken.type == Token::COMMA) {
        nextToken(); // consume comma
        nextToken(); // move to next element
        expr->elements.push_back(parseExpression(LOWEST));
    }
    
    // Expect closing bracket
    if (peekToken.type != Token::RBRACKET) {
        reportError("Expected ] after array elements, got " + peekToken.literal);
        return nullptr;
    }
    
    nextToken(); // consume ]
    
    return expr;
}

std::unique_ptr<Expression> Parser::parseHashLiteral() {
    auto expr = std::make_unique<HashLiteral>();
    
    nextToken();
    
    // Handle empty hash
    if (currentToken.type == Token::RBRACE) {
        return expr;
    }
    
    // Parse first pair
    auto key = parseExpression(LOWEST);
    if (!expectPeek(Token::COLON)) {
        return nullptr;
    }
    
    nextToken();
    auto value = parseExpression(LOWEST);
    expr->pairs.push_back(std::make_pair(std::move(key), std::move(value)));
    
    // Parse remaining pairs
    while (peekToken.type == Token::COMMA) {
        nextToken(); // consume comma
        nextToken(); // move to next key
        
        auto key = parseExpression(LOWEST);
        if (!expectPeek(Token::COLON)) {
            return nullptr;
        }
        
        nextToken();
        auto value = parseExpression(LOWEST);
        expr->pairs.push_back(std::make_pair(std::move(key), std::move(value)));
    }
    
    // Expect closing brace
    if (peekToken.type != Token::RBRACE) {
        reportError("Expected } after hash pairs, got " + peekToken.literal);
        return nullptr;
    }
    
    nextToken(); // consume }
    
    return expr;
}

bool Parser::expectPeek(Token::Type type) {
    if (peekToken.type == type) {
        nextToken();
        return true;
    } else {
        reportError("Expected " + tokenToString(type) + ", got " + tokenToString(peekToken.type));
        return false;
    }
}

Precedence Parser::peekPrecedence() {
    auto it = precedences.find(peekToken.type);
    if (it != precedences.end()) {
        return it->second;
    }
    return LOWEST;
}

Precedence Parser::currentPrecedence() {
    auto it = precedences.find(currentToken.type);
    if (it != precedences.end()) {
        return it->second;
    }
    return LOWEST;
}
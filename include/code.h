#ifndef CODE_H
#define CODE_H

#include "opcode.h"
#include "object.h"
#include "ast.h"
#include <vector>
#include <memory>
#include <unordered_map>

class Compiler {
private:
    std::vector<uint8_t> instructions;
    std::vector<std::unique_ptr<Object>> constants;
    std::unordered_map<std::string, uint16_t> symbolTable;

    size_t addConstant(std::unique_ptr<Object> obj);
    size_t emit(Opcode op, std::vector<uint16_t> operands = {});

    void compileProgram(const Program& program);
    void compileStatement(const Statement& statement);
    void compileExpression(const Expression& expression);
    void compileLetStatement(const LetStatement& stmt);
    void compileReturnStatement(const ReturnStatement& stmt);
    void compileExpressionStatement(const ExpressionStatement& stmt);
    void compileBlockStatement(const BlockStatement& stmt);
    void compileIdentifier(const Identifier& expr);
    void compileIntegerLiteral(const IntegerLiteral& expr);
    void compileStringLiteral(const StringLiteral& expr);
    void compileBooleanLiteral(const BooleanLiteral& expr);
    void compilePrefixExpression(const PrefixExpression& expr);
    void compileInfixExpression(const InfixExpression& expr);
    void compileIfExpression(const IfExpression& expr);
    void compileWhileExpression(const WhileExpression& expr);
    void compileForExpression(const ForExpression& expr);
    void compileFunctionLiteral(const FunctionLiteral& expr);
    void compileCallExpression(const CallExpression& expr);
    void compileArrayLiteral(const ArrayLiteral& expr);
    void compileHashLiteral(const HashLiteral& expr);

public:
    Compiler();
    void compile(const Node& node);
    std::vector<uint8_t> getInstructions() const;
    std::vector<std::unique_ptr<Object>> getConstants() const;
};

#endif // CODE_H
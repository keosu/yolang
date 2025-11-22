#ifndef LLVM_CODEGEN_H
#define LLVM_CODEGEN_H

#include "ast.h"
#include <string>
#include <memory>

#ifdef HAS_LLVM
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/Verifier.h>
#endif

class LLVMCodeGenerator {
private:
#ifdef HAS_LLVM
    llvm::LLVMContext context;
    std::unique_ptr<llvm::Module> module;
    std::unique_ptr<llvm::IRBuilder<>> builder;
#endif

public:
    LLVMCodeGenerator(const std::string& moduleName);
    
    bool generate(const Node& node);
    void printIR();
    
private:
    void generateProgram(const Program& program);
    void generateStatement(const Statement& statement);
    void generateExpression(const Expression& expression);
    
    // Statement generation
    void generateLetStatement(const LetStatement& stmt);
    void generateReturnStatement(const ReturnStatement& stmt);
    void generateExpressionStatement(const ExpressionStatement& stmt);
    void generateBlockStatement(const BlockStatement& stmt);
    
    // Expression generation
    void generateIdentifier(const Identifier& expr);
    void generateIntegerLiteral(const IntegerLiteral& expr);
    void generateStringLiteral(const StringLiteral& expr);
    void generateBooleanLiteral(const BooleanLiteral& expr);
    void generatePrefixExpression(const PrefixExpression& expr);
    void generateInfixExpression(const InfixExpression& expr);
    void generateIfExpression(const IfExpression& expr);
    void generateFunctionLiteral(const FunctionLiteral& expr);
    void generateCallExpression(const CallExpression& expr);
};

#endif // LLVM_CODEGEN_H
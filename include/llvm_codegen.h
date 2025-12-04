#ifndef LLVM_CODEGEN_H
#define LLVM_CODEGEN_H

#include "ast.h"
#include <string>
#include <memory>
#include <map>

// Check if LLVM is available
#ifdef HAS_LLVM
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/Verifier.h>
#include <llvm/IR/Value.h>
#endif

class LLVMCodeGenerator {
private:
    std::string moduleName;
    
#ifdef HAS_LLVM
    llvm::LLVMContext context;
    std::unique_ptr<llvm::Module> module;
    std::unique_ptr<llvm::IRBuilder<>> builder;
    std::map<std::string, llvm::Value*> namedValues;
#endif

public:
    LLVMCodeGenerator(const std::string& moduleName);
    ~LLVMCodeGenerator();
    
    bool generate(const Program& program);
    
#ifdef HAS_LLVM
    llvm::Module* getModule() { return module.get(); }
#endif
    
    // Statement generators
    void generateStatement(const Statement& statement);
    void generateLetStatement(const LetStatement& stmt);
    void generateReturnStatement(const ReturnStatement& stmt);
    void generateExpressionStatement(const ExpressionStatement& stmt);
    void generateBlockStatement(const BlockStatement& stmt);
    void generateProgram(const Program& program);

    // Expression generators
#ifdef HAS_LLVM
    llvm::Value* generateExpression(const Expression& expression);
    llvm::Value* generateIdentifier(const Identifier& expr);
    llvm::Value* generateIntegerLiteral(const IntegerLiteral& expr);
    llvm::Value* generateStringLiteral(const StringLiteral& expr);
    llvm::Value* generateBooleanLiteral(const BooleanLiteral& expr);
    llvm::Value* generatePrefixExpression(const PrefixExpression& expr);
    llvm::Value* generateInfixExpression(const InfixExpression& expr);
    llvm::Value* generateIfExpression(const IfExpression& expr);
    llvm::Value* generateWhileExpression(const WhileExpression& expr);
    llvm::Value* generateFunctionLiteral(const FunctionLiteral& expr);
    llvm::Value* generateCallExpression(const CallExpression& expr);
#else
    void* generateExpression(const Expression& expression);
    void* generateIdentifier(const Identifier& expr);
    void* generateIntegerLiteral(const IntegerLiteral& expr);
    void* generateStringLiteral(const StringLiteral& expr);
    void* generateBooleanLiteral(const BooleanLiteral& expr);
    void* generatePrefixExpression(const PrefixExpression& expr);
    void* generateInfixExpression(const InfixExpression& expr);
    void* generateIfExpression(const IfExpression& expr);
    void* generateWhileExpression(const WhileExpression& expr);
    void* generateFunctionLiteral(const FunctionLiteral& expr);
    void* generateCallExpression(const CallExpression& expr);
#endif

public:
    void printIR();
};

#endif // LLVM_CODEGEN_H
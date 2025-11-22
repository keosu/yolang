#include "llvm_codegen.h"
#include <iostream>

#ifdef HAS_LLVM
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/Verifier.h>
#include <llvm/Support/raw_ostream.h>
#endif

LLVMCodeGenerator::LLVMCodeGenerator(const std::string& moduleName) {
#ifdef HAS_LLVM
    module = std::make_unique<llvm::Module>(moduleName, context);
    builder = std::make_unique<llvm::IRBuilder<>>(context);
#endif
}

bool LLVMCodeGenerator::generate(const Node& node) {
#ifdef HAS_LLVM
    if (const Program* program = dynamic_cast<const Program*>(&node)) {
        generateProgram(*program);
        return !llvm::verifyModule(*module, &llvm::errs());
    }
#endif
    return true; // If LLVM is not available, pretend success
}

void LLVMCodeGenerator::printIR() {
#ifdef HAS_LLVM
    module->print(llvm::outs(), nullptr);
#else
    std::cout << "; LLVM support not available" << std::endl;
#endif
}

void LLVMCodeGenerator::generateProgram(const Program& program) {
#ifdef HAS_LLVM
    // Create a main function
    llvm::FunctionType* mainFuncType = llvm::FunctionType::get(
        llvm::Type::getInt32Ty(context), 
        false);
    
    llvm::Function* mainFunc = llvm::Function::Create(
        mainFuncType, 
        llvm::Function::ExternalLinkage, 
        "main", 
        module.get());
    
    // Create the entry block
    llvm::BasicBlock* entryBlock = llvm::BasicBlock::Create(context, "entry", mainFunc);
    builder->SetInsertPoint(entryBlock);
    
    // Generate code for each statement
    for (const auto& statement : program.statements) {
        if (statement) {
            generateStatement(*statement);
        }
    }
    
    // Return 0 at the end of main
    builder->CreateRet(llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0));
#endif
}

void LLVMCodeGenerator::generateStatement(const Statement& statement) {
#ifdef HAS_LLVM
    if (const LetStatement* letStmt = dynamic_cast<const LetStatement*>(&statement)) {
        generateLetStatement(*letStmt);
    } else if (const ReturnStatement* returnStmt = dynamic_cast<const ReturnStatement*>(&statement)) {
        generateReturnStatement(*returnStmt);
    } else if (const ExpressionStatement* exprStmt = dynamic_cast<const ExpressionStatement*>(&statement)) {
        generateExpressionStatement(*exprStmt);
    } else if (const BlockStatement* blockStmt = dynamic_cast<const BlockStatement*>(&statement)) {
        generateBlockStatement(*blockStmt);
    }
#endif
}

void LLVMCodeGenerator::generateExpression(const Expression& expression) {
#ifdef HAS_LLVM
    if (const Identifier* ident = dynamic_cast<const Identifier*>(&expression)) {
        generateIdentifier(*ident);
    } else if (const IntegerLiteral* intLit = dynamic_cast<const IntegerLiteral*>(&expression)) {
        generateIntegerLiteral(*intLit);
    } else if (const StringLiteral* strLit = dynamic_cast<const StringLiteral*>(&expression)) {
        generateStringLiteral(*strLit);
    } else if (const BooleanLiteral* boolLit = dynamic_cast<const BooleanLiteral*>(&expression)) {
        generateBooleanLiteral(*boolLit);
    } else if (const PrefixExpression* prefixExpr = dynamic_cast<const PrefixExpression*>(&expression)) {
        generatePrefixExpression(*prefixExpr);
    } else if (const InfixExpression* infixExpr = dynamic_cast<const InfixExpression*>(&expression)) {
        generateInfixExpression(*infixExpr);
    } else if (const IfExpression* ifExpr = dynamic_cast<const IfExpression*>(&expression)) {
        generateIfExpression(*ifExpr);
    } else if (const FunctionLiteral* funcLit = dynamic_cast<const FunctionLiteral*>(&expression)) {
        generateFunctionLiteral(*funcLit);
    } else if (const CallExpression* callExpr = dynamic_cast<const CallExpression*>(&expression)) {
        generateCallExpression(*callExpr);
    }
#endif
}

void LLVMCodeGenerator::generateLetStatement(const LetStatement& stmt) {
    // In a real implementation, we would generate code for variable assignment
    // For now, we just process the value expression
    if (stmt.value) {
        generateExpression(*stmt.value);
    }
}

void LLVMCodeGenerator::generateReturnStatement(const ReturnStatement& stmt) {
    // In a real implementation, we would generate code for return statement
    if (stmt.returnValue) {
        generateExpression(*stmt.returnValue);
    }
}

void LLVMCodeGenerator::generateExpressionStatement(const ExpressionStatement& stmt) {
    // In a real implementation, we would generate code for expression statement
    if (stmt.expression) {
        generateExpression(*stmt.expression);
    }
}

void LLVMCodeGenerator::generateBlockStatement(const BlockStatement& stmt) {
    // In a real implementation, we would generate code for block statement
    for (const auto& statement : stmt.statements) {
        if (statement) {
            generateStatement(*statement);
        }
    }
}

void LLVMCodeGenerator::generateIdentifier(const Identifier& expr) {
    // In a real implementation, we would generate code for identifier
}

void LLVMCodeGenerator::generateIntegerLiteral(const IntegerLiteral& expr) {
    // In a real implementation, we would generate code for integer literal
}

void LLVMCodeGenerator::generateStringLiteral(const StringLiteral& expr) {
    // In a real implementation, we would generate code for string literal
}

void LLVMCodeGenerator::generateBooleanLiteral(const BooleanLiteral& expr) {
    // In a real implementation, we would generate code for boolean literal
}

void LLVMCodeGenerator::generatePrefixExpression(const PrefixExpression& expr) {
    // In a real implementation, we would generate code for prefix expression
    if (expr.right) {
        generateExpression(*expr.right);
    }
}

void LLVMCodeGenerator::generateInfixExpression(const InfixExpression& expr) {
    // In a real implementation, we would generate code for infix expression
    if (expr.left) {
        generateExpression(*expr.left);
    }
    
    if (expr.right) {
        generateExpression(*expr.right);
    }
}

void LLVMCodeGenerator::generateIfExpression(const IfExpression& expr) {
    // In a real implementation, we would generate code for if expression
    if (expr.condition) {
        generateExpression(*expr.condition);
    }
    
    if (expr.consequence) {
        generateStatement(*expr.consequence);
    }
    
    if (expr.alternative) {
        generateStatement(*expr.alternative);
    }
}

void LLVMCodeGenerator::generateFunctionLiteral(const FunctionLiteral& expr) {
    // In a real implementation, we would generate code for function literal
    if (expr.body) {
        generateStatement(*expr.body);
    }
}

void LLVMCodeGenerator::generateCallExpression(const CallExpression& expr) {
    // In a real implementation, we would generate code for call expression
    if (expr.function) {
        generateExpression(*expr.function);
    }
    
    for (const auto& arg : expr.arguments) {
        if (arg) {
            generateExpression(*arg);
        }
    }
}
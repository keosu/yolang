#include "llvm_codegen.h"
#include <iostream>

#ifdef HAS_LLVM
#include <llvm/ADT/APInt.h>
#include <llvm/ADT/STLExtras.h>
#include <llvm/IR/Constants.h>
#include <llvm/IR/DerivedTypes.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Type.h>
#include <llvm/IR/Verifier.h>
#include <llvm/Support/raw_ostream.h>
#endif

LLVMCodeGenerator::LLVMCodeGenerator(const std::string& moduleName) 
#ifdef HAS_LLVM
    : context(),
      module(std::make_unique<llvm::Module>(moduleName, context)),
      builder(std::make_unique<llvm::IRBuilder<>>(context))
#endif
{
#ifdef HAS_LLVM
    // Set the target triple to x86_64 Linux (matching reference implementation)
    module->setTargetTriple("x86_64-pc-linux-gnu");
#endif
}

LLVMCodeGenerator::~LLVMCodeGenerator() = default;

bool LLVMCodeGenerator::generate(const Program& program) {
#ifdef HAS_LLVM
    generateProgram(program);
    return !llvm::verifyModule(*module, &llvm::errs());
#else
    return true;
#endif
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
    // Debug output
    // std::cerr << "Generating program with " << program.statements.size() << " statements" << std::endl;
    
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
            // std::cerr << "Generating statement" << std::endl;
            generateStatement(*statement);
        }
    }
    
    // Return 0 at the end of main
    builder->CreateRet(llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0));
#endif
}

void LLVMCodeGenerator::generateStatement(const Statement& statement) {
#ifdef HAS_LLVM
    // std::cerr << "Processing statement of type: " << typeid(statement).name() << std::endl;
    
    if (const LetStatement* letStmt = dynamic_cast<const LetStatement*>(&statement)) {
        // std::cerr << "Processing LetStatement" << std::endl;
        generateLetStatement(*letStmt);
    } else if (const ReturnStatement* returnStmt = dynamic_cast<const ReturnStatement*>(&statement)) {
        // std::cerr << "Processing ReturnStatement" << std::endl;
        generateReturnStatement(*returnStmt);
    } else if (const ExpressionStatement* exprStmt = dynamic_cast<const ExpressionStatement*>(&statement)) {
        // std::cerr << "Processing ExpressionStatement" << std::endl;
        generateExpressionStatement(*exprStmt);
    } else if (const BlockStatement* blockStmt = dynamic_cast<const BlockStatement*>(&statement)) {
        // std::cerr << "Processing BlockStatement" << std::endl;
        generateBlockStatement(*blockStmt);
    }
#endif
}

void LLVMCodeGenerator::generateExpressionStatement(const ExpressionStatement& stmt) {
#ifdef HAS_LLVM
    // Process the expression
    if (stmt.expression) {
        // Even though we don't use the return value, we still need to generate the expression
        // This is important for function calls that have side effects (like print)
        llvm::Value* result = generateExpression(*stmt.expression);
    }
#endif
}

#ifdef HAS_LLVM
llvm::Value* LLVMCodeGenerator::generateExpression(const Expression& expression) {
    // Debug: Print information about the expression type
    // std::cerr << "Processing Expression of type: " << typeid(expression).name() << std::endl;
    
    if (const Identifier* ident = dynamic_cast<const Identifier*>(&expression)) {
        // std::cerr << "Processing Identifier: " << ident->value << std::endl;
        return generateIdentifier(*ident);
    } else if (const IntegerLiteral* intLit = dynamic_cast<const IntegerLiteral*>(&expression)) {
        // std::cerr << "Processing IntegerLiteral: " << intLit->value << std::endl;
        return generateIntegerLiteral(*intLit);
    } else if (const StringLiteral* strLit = dynamic_cast<const StringLiteral*>(&expression)) {
        // std::cerr << "Processing StringLiteral: " << strLit->value << std::endl;
        return generateStringLiteral(*strLit);
    } else if (const BooleanLiteral* boolLit = dynamic_cast<const BooleanLiteral*>(&expression)) {
        // std::cerr << "Processing BooleanLiteral: " << boolLit->value << std::endl;
        return generateBooleanLiteral(*boolLit);
    } else if (const PrefixExpression* prefixExpr = dynamic_cast<const PrefixExpression*>(&expression)) {
        // std::cerr << "Processing PrefixExpression: " << prefixExpr->op << std::endl;
        return generatePrefixExpression(*prefixExpr);
    } else if (const InfixExpression* infixExpr = dynamic_cast<const InfixExpression*>(&expression)) {
        // std::cerr << "Processing InfixExpression: " << infixExpr->op << std::endl;
        return generateInfixExpression(*infixExpr);
    } else if (const IfExpression* ifExpr = dynamic_cast<const IfExpression*>(&expression)) {
        // std::cerr << "Processing IfExpression" << std::endl;
        return generateIfExpression(*ifExpr);
    } else if (const FunctionLiteral* funcLit = dynamic_cast<const FunctionLiteral*>(&expression)) {
        // std::cerr << "Processing FunctionLiteral" << std::endl;
        return generateFunctionLiteral(*funcLit);
    } else if (const CallExpression* callExpr = dynamic_cast<const CallExpression*>(&expression)) {
        // std::cerr << "Processing CallExpression" << std::endl;
        return generateCallExpression(*callExpr);
    }
    
    return nullptr;
}
#else
void* LLVMCodeGenerator::generateExpression(const Expression& expression) {
    return nullptr;
}
#endif

void LLVMCodeGenerator::generateLetStatement(const LetStatement& stmt) {
#ifdef HAS_LLVM
    // Process the value expression
    llvm::Value* value = nullptr;
    if (stmt.value) {
        value = generateExpression(*stmt.value);
    }
    
    // Store the variable in our symbol table
    if (value) {
        namedValues[stmt.name] = value;
    }
#endif
}

void LLVMCodeGenerator::generateReturnStatement(const ReturnStatement& stmt) {
#ifdef HAS_LLVM
    // Process the return value expression
    if (stmt.returnValue) {
        generateExpression(*stmt.returnValue);
    }
#endif
}

void LLVMCodeGenerator::generateBlockStatement(const BlockStatement& stmt) {
#ifdef HAS_LLVM
    // Process each statement in the block
    for (const auto& statement : stmt.statements) {
        if (statement) {
            generateStatement(*statement);
        }
    }
#endif
}

#ifdef HAS_LLVM
llvm::Value* LLVMCodeGenerator::generateIdentifier(const Identifier& expr) {
    // Look up the variable in our symbol table
    llvm::Value* val = namedValues[expr.value];
    if (!val) {
        // Create a dummy value if not found
        return llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0);
    }
    return val;
}
#else
void* LLVMCodeGenerator::generateIdentifier(const Identifier& expr) {
    return nullptr;
}
#endif

#ifdef HAS_LLVM
llvm::Value* LLVMCodeGenerator::generateIntegerLiteral(const IntegerLiteral& expr) {
    return llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), expr.value);
}
#else
void* LLVMCodeGenerator::generateIntegerLiteral(const IntegerLiteral& expr) {
    return nullptr;
}
#endif

#ifdef HAS_LLVM
llvm::Value* LLVMCodeGenerator::generateStringLiteral(const StringLiteral& expr) {
    // Create a global string constant
    llvm::Constant* strConst = llvm::ConstantDataArray::getString(context, expr.value, true);
    llvm::GlobalVariable* gvar = new llvm::GlobalVariable(
        *module,
        strConst->getType(),
        true,
        llvm::GlobalValue::PrivateLinkage,
        strConst,
        ".str"
    );
    
    // Get pointer to the string
    llvm::Value* zero = llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0);
    std::vector<llvm::Value*> indices = {zero, zero};
    return builder->CreateInBoundsGEP(strConst->getType(), gvar, indices, "strptr");
}
#else
void* LLVMCodeGenerator::generateStringLiteral(const StringLiteral& expr) {
    return nullptr;
}
#endif

#ifdef HAS_LLVM
llvm::Value* LLVMCodeGenerator::generateBooleanLiteral(const BooleanLiteral& expr) {
    return llvm::ConstantInt::get(llvm::Type::getInt1Ty(context), expr.value ? 1 : 0);
}
#else
void* LLVMCodeGenerator::generateBooleanLiteral(const BooleanLiteral& expr) {
    return nullptr;
}
#endif

#ifdef HAS_LLVM
llvm::Value* LLVMCodeGenerator::generatePrefixExpression(const PrefixExpression& expr) {
    // Process the operand
    llvm::Value* operand = nullptr;
    if (expr.right) {
        operand = generateExpression(*expr.right);
    }
    
    if (!operand) {
        return nullptr;
    }
    
    if (expr.op == "!") {
        return builder->CreateNot(operand, "nottmp");
    } else if (expr.op == "-") {
        return builder->CreateNeg(operand, "negtmp");
    }
    
    return operand;
}
#else
void* LLVMCodeGenerator::generatePrefixExpression(const PrefixExpression& expr) {
    return nullptr;
}
#endif

#ifdef HAS_LLVM
llvm::Value* LLVMCodeGenerator::generateInfixExpression(const InfixExpression& expr) {
    // Process left and right operands
    llvm::Value* left = nullptr;
    llvm::Value* right = nullptr;
    
    if (expr.left) {
        left = generateExpression(*expr.left);
    }
    
    if (expr.right) {
        right = generateExpression(*expr.right);
    }
    
    if (!left || !right) {
        return nullptr;
    }
    
    // Create operation based on the operator
    if (expr.op == "+") {
        return builder->CreateAdd(left, right, "addtmp");
    } else if (expr.op == "-") {
        return builder->CreateSub(left, right, "subtmp");
    } else if (expr.op == "*") {
        return builder->CreateMul(left, right, "multmp");
    } else if (expr.op == "/") {
        return builder->CreateSDiv(left, right, "divtmp");
    } else if (expr.op == ">") {
        return builder->CreateICmpSGT(left, right, "gttmp");
    } else if (expr.op == "<") {
        return builder->CreateICmpSLT(left, right, "lttmp");
    } else if (expr.op == "==") {
        return builder->CreateICmpEQ(left, right, "eqtmp");
    } else if (expr.op == "!=") {
        return builder->CreateICmpNE(left, right, "netmp");
    }
    
    return nullptr;
}
#else
void* LLVMCodeGenerator::generateInfixExpression(const InfixExpression& expr) {
    return nullptr;
}
#endif

#ifdef HAS_LLVM
llvm::Value* LLVMCodeGenerator::generateIfExpression(const IfExpression& expr) {
    llvm::Value* condValue = nullptr;
    
    // Process the condition
    if (expr.condition) {
        condValue = generateExpression(*expr.condition);
    }
    
    if (!condValue) {
        return nullptr;
    }
    
    // Convert condition to boolean if needed
    if (condValue->getType() != llvm::Type::getInt1Ty(context)) {
        condValue = builder->CreateICmpNE(
            condValue, 
            llvm::ConstantInt::get(condValue->getType(), 0), 
            "ifcond"
        );
    }
    
    // Get the current function
    llvm::Function* theFunction = builder->GetInsertBlock()->getParent();
    
    // Create blocks for the then and else cases
    llvm::BasicBlock* thenBB = llvm::BasicBlock::Create(context, "then", theFunction);
    llvm::BasicBlock* elseBB = llvm::BasicBlock::Create(context, "else");
    llvm::BasicBlock* mergeBB = llvm::BasicBlock::Create(context, "ifcont");
    
    builder->CreateCondBr(condValue, thenBB, elseBB);
    
    // Emit then block
    builder->SetInsertPoint(thenBB);
    
    llvm::Value* thenValue = nullptr;
    if (expr.consequence) {
        generateStatement(*expr.consequence);
    }
    
    builder->CreateBr(mergeBB);
    thenBB = builder->GetInsertBlock();
    
    // Emit else block
    theFunction->insert(theFunction->end(), elseBB);
    builder->SetInsertPoint(elseBB);
    
    llvm::Value* elseValue = nullptr;
    if (expr.alternative) {
        generateStatement(*expr.alternative);
    }
    
    builder->CreateBr(mergeBB);
    elseBB = builder->GetInsertBlock();
    
    // Emit merge block
    theFunction->insert(theFunction->end(), mergeBB);
    builder->SetInsertPoint(mergeBB);
    
    return llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0);
}
#else
void* LLVMCodeGenerator::generateIfExpression(const IfExpression& expr) {
    return nullptr;
}
#endif

#ifdef HAS_LLVM
llvm::Value* LLVMCodeGenerator::generateFunctionLiteral(const FunctionLiteral& expr) {
    // Process the function body
    if (expr.body) {
        generateStatement(*expr.body);
    }
    return llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0);
}
#else
void* LLVMCodeGenerator::generateFunctionLiteral(const FunctionLiteral& expr) {
    return nullptr;
}
#endif

#ifdef HAS_LLVM
llvm::Value* LLVMCodeGenerator::generateCallExpression(const CallExpression& expr) {
    // Handle built-in functions like print
    if (const Identifier* ident = dynamic_cast<const Identifier*>(expr.function.get())) {
        if (ident->value == "print") {
            // Create format string based on number of arguments
            std::string formatStrValue = "";
            for (size_t i = 0; i < expr.arguments.size(); ++i) {
                if (dynamic_cast<const StringLiteral*>(expr.arguments[i].get())) {
                    formatStrValue += "%s ";
                } else {
                    formatStrValue += "%d ";
                }
            }
            formatStrValue += "\n";
            
            // Create the format string constant
            llvm::Constant* formatStr = llvm::ConstantDataArray::getString(context, formatStrValue, true);
            llvm::GlobalVariable* gvar = new llvm::GlobalVariable(
                *module,
                formatStr->getType(),
                true,
                llvm::GlobalValue::PrivateLinkage,
                formatStr,
                ".str.print"
            );
            
            llvm::Value* zero = llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0);
            std::vector<llvm::Value*> indices = {zero, zero};
            llvm::Value* strPtr = builder->CreateInBoundsGEP(formatStr->getType(), gvar, indices, "strptr");
            
            // Create the printf function declaration if it doesn't exist
            llvm::Function* printfFunc = module->getFunction("printf");
            if (!printfFunc) {
                std::vector<llvm::Type*> printfArgTypes;
                printfArgTypes.push_back(llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0));
                
                llvm::FunctionType* printfType = llvm::FunctionType::get(
                    llvm::Type::getInt32Ty(context), 
                    printfArgTypes, 
                    true
                );
                
                printfFunc = llvm::Function::Create(
                    printfType, 
                    llvm::Function::ExternalLinkage,
                    "printf", 
                    module.get()
                );
            }
            
            // Prepare printf arguments
            std::vector<llvm::Value*> printfArgs;
            printfArgs.push_back(strPtr);
            
            // Process each argument
            for (const auto& arg : expr.arguments) {
                if (arg) {
                    llvm::Value* argValue = generateExpression(*arg);
                    if (argValue) {
                        printfArgs.push_back(argValue);
                    }
                }
            }
            
            llvm::Value* result = builder->CreateCall(printfFunc, printfArgs, "calltmp");
            
            return result;
        }
    }
    
    // Process the function expression
    if (expr.function) {
        generateExpression(*expr.function);
    }
    
    // Process each argument
    for (const auto& arg : expr.arguments) {
        if (arg) {
            generateExpression(*arg);
        }
    }
    
    return llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0);
}
#else
void* LLVMCodeGenerator::generateCallExpression(const CallExpression& expr) {
    return nullptr;
}
#endif

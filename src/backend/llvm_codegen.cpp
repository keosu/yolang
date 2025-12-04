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
      builder(std::make_unique<llvm::IRBuilder<>>(context)),
      yort_print_int_func(nullptr),
      yort_print_string_func(nullptr),
      yort_print_bool_func(nullptr),
      yort_print_array_func(nullptr),
      yort_print_hash_func(nullptr),
      yort_print_space_func(nullptr),
      yort_print_newline_func(nullptr),
      yort_input_func(nullptr),
      yort_input_prompt_func(nullptr),
      yort_array_create_func(nullptr),
      yort_hash_create_func(nullptr),
      yort_value_create_int_func(nullptr),
      yort_value_create_string_func(nullptr),
      yort_value_create_bool_func(nullptr),
      yort_array_push_func(nullptr),
      yort_hash_set_func(nullptr)
#endif
{
#ifdef HAS_LLVM
    // Set the target triple to x86_64 Linux (matching reference implementation)
    module->setTargetTriple("x86_64-pc-linux-gnu");
    
    // Declare runtime functions
    declareRuntimeFunctions();
#endif
}

LLVMCodeGenerator::~LLVMCodeGenerator() = default;

#ifdef HAS_LLVM
void LLVMCodeGenerator::declareRuntimeFunctions() {
    // Declare yort_print_int(int64_t)
    llvm::FunctionType* print_int_type = llvm::FunctionType::get(
        llvm::Type::getVoidTy(context),
        {llvm::Type::getInt64Ty(context)},
        false
    );
    yort_print_int_func = llvm::Function::Create(
        print_int_type,
        llvm::Function::ExternalLinkage,
        "yort_print_int",
        module.get()
    );
    
    // Declare yort_print_string(const char*)
    llvm::FunctionType* print_string_type = llvm::FunctionType::get(
        llvm::Type::getVoidTy(context),
        {llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0)},
        false
    );
    yort_print_string_func = llvm::Function::Create(
        print_string_type,
        llvm::Function::ExternalLinkage,
        "yort_print_string",
        module.get()
    );
    
    // Declare yort_print_bool(int)
    llvm::FunctionType* print_bool_type = llvm::FunctionType::get(
        llvm::Type::getVoidTy(context),
        {llvm::Type::getInt32Ty(context)},
        false
    );
    yort_print_bool_func = llvm::Function::Create(
        print_bool_type,
        llvm::Function::ExternalLinkage,
        "yort_print_bool",
        module.get()
    );
    
    // Declare yort_print_array(yort_array_t*)
    llvm::FunctionType* print_array_type = llvm::FunctionType::get(
        llvm::Type::getVoidTy(context),
        {llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0)},
        false
    );
    yort_print_array_func = llvm::Function::Create(
        print_array_type,
        llvm::Function::ExternalLinkage,
        "yort_print_array",
        module.get()
    );
    
    // Declare yort_print_hash(yort_hash_t*)
    llvm::FunctionType* print_hash_type = llvm::FunctionType::get(
        llvm::Type::getVoidTy(context),
        {llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0)},
        false
    );
    yort_print_hash_func = llvm::Function::Create(
        print_hash_type,
        llvm::Function::ExternalLinkage,
        "yort_print_hash",
        module.get()
    );
    
    // Declare yort_print_space()
    llvm::FunctionType* print_space_type = llvm::FunctionType::get(
        llvm::Type::getVoidTy(context),
        false
    );
    yort_print_space_func = llvm::Function::Create(
        print_space_type,
        llvm::Function::ExternalLinkage,
        "yort_print_space",
        module.get()
    );
    
    // Declare yort_print_newline()
    llvm::FunctionType* print_newline_type = llvm::FunctionType::get(
        llvm::Type::getVoidTy(context),
        false
    );
    yort_print_newline_func = llvm::Function::Create(
        print_newline_type,
        llvm::Function::ExternalLinkage,
        "yort_print_newline",
        module.get()
    );
    
    // Declare yort_input() -> char*
    llvm::FunctionType* input_type = llvm::FunctionType::get(
        llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0),
        false
    );
    yort_input_func = llvm::Function::Create(
        input_type,
        llvm::Function::ExternalLinkage,
        "yort_input",
        module.get()
    );
    
    // Declare yort_input_prompt(const char*) -> char*
    llvm::FunctionType* input_prompt_type = llvm::FunctionType::get(
        llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0),
        {llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0)},
        false
    );
    yort_input_prompt_func = llvm::Function::Create(
        input_prompt_type,
        llvm::Function::ExternalLinkage,
        "yort_input_prompt",
        module.get()
    );
    
    // Declare yort_array_create() -> yort_array_t* (as i8*)
    llvm::FunctionType* array_create_type = llvm::FunctionType::get(
        llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0),
        false
    );
    yort_array_create_func = llvm::Function::Create(
        array_create_type,
        llvm::Function::ExternalLinkage,
        "yort_array_create",
        module.get()
    );
    
    // Declare yort_hash_create() -> yort_hash_t* (as i8*)
    llvm::FunctionType* hash_create_type = llvm::FunctionType::get(
        llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0),
        false
    );
    yort_hash_create_func = llvm::Function::Create(
        hash_create_type,
        llvm::Function::ExternalLinkage,
        "yort_hash_create",
        module.get()
    );
    
    // Declare yort_value_create_int(int64_t) -> yort_value_t* (as i8*)
    llvm::FunctionType* value_create_int_type = llvm::FunctionType::get(
        llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0),
        {llvm::Type::getInt64Ty(context)},
        false
    );
    yort_value_create_int_func = llvm::Function::Create(
        value_create_int_type,
        llvm::Function::ExternalLinkage,
        "yort_value_create_int",
        module.get()
    );
    
    // Declare yort_value_create_string(const char*) -> yort_value_t* (as i8*)
    llvm::FunctionType* value_create_string_type = llvm::FunctionType::get(
        llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0),
        {llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0)},
        false
    );
    yort_value_create_string_func = llvm::Function::Create(
        value_create_string_type,
        llvm::Function::ExternalLinkage,
        "yort_value_create_string",
        module.get()
    );
    
    // Declare yort_value_create_bool(int) -> yort_value_t* (as i8*)
    llvm::FunctionType* value_create_bool_type = llvm::FunctionType::get(
        llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0),
        {llvm::Type::getInt32Ty(context)},
        false
    );
    yort_value_create_bool_func = llvm::Function::Create(
        value_create_bool_type,
        llvm::Function::ExternalLinkage,
        "yort_value_create_bool",
        module.get()
    );
    
    // Declare yort_array_push(yort_array_t*, yort_value_t*)
    llvm::FunctionType* array_push_type = llvm::FunctionType::get(
        llvm::Type::getVoidTy(context),
        {llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0),
         llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0)},
        false
    );
    yort_array_push_func = llvm::Function::Create(
        array_push_type,
        llvm::Function::ExternalLinkage,
        "yort_array_push",
        module.get()
    );
    
    // Declare yort_hash_set(yort_hash_t*, const char*, yort_value_t*)
    llvm::FunctionType* hash_set_type = llvm::FunctionType::get(
        llvm::Type::getVoidTy(context),
        {llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0),
         llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0),
         llvm::PointerType::get(llvm::Type::getInt8Ty(context), 0)},
        false
    );
    yort_hash_set_func = llvm::Function::Create(
        hash_set_type,
        llvm::Function::ExternalLinkage,
        "yort_hash_set",
        module.get()
    );
}
#endif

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
    } else if (const WhileExpression* whileExpr = dynamic_cast<const WhileExpression*>(&expression)) {
        // std::cerr << "Processing WhileExpression" << std::endl;
        return generateWhileExpression(*whileExpr);
    } else if (const FunctionLiteral* funcLit = dynamic_cast<const FunctionLiteral*>(&expression)) {
        // std::cerr << "Processing FunctionLiteral" << std::endl;
        return generateFunctionLiteral(*funcLit);
    } else if (const CallExpression* callExpr = dynamic_cast<const CallExpression*>(&expression)) {
        // std::cerr << "Processing CallExpression" << std::endl;
        return generateCallExpression(*callExpr);
    } else if (const ArrayLiteral* arrayLit = dynamic_cast<const ArrayLiteral*>(&expression)) {
        return generateArrayLiteral(*arrayLit);
    } else if (const HashLiteral* hashLit = dynamic_cast<const HashLiteral*>(&expression)) {
        return generateHashLiteral(*hashLit);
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
        
        // Track type information
        if (dynamic_cast<const ArrayLiteral*>(stmt.value.get())) {
            valueTypes[stmt.name] = "array";
        } else if (dynamic_cast<const HashLiteral*>(stmt.value.get())) {
            valueTypes[stmt.name] = "hash";
        } else if (dynamic_cast<const StringLiteral*>(stmt.value.get())) {
            valueTypes[stmt.name] = "string";
        } else if (dynamic_cast<const IntegerLiteral*>(stmt.value.get())) {
            valueTypes[stmt.name] = "int";
        } else if (dynamic_cast<const BooleanLiteral*>(stmt.value.get())) {
            valueTypes[stmt.name] = "bool";
        }
    }
    
    if (!value) {
        return;
    }
    
    // Check if variable already exists (update) or create new
    llvm::Value* varAlloca = namedValues[stmt.name];
    
    if (!varAlloca) {
        // Create a new alloca for this variable
        llvm::Function* theFunction = builder->GetInsertBlock()->getParent();
        llvm::IRBuilder<> tmpBuilder(&theFunction->getEntryBlock(), theFunction->getEntryBlock().begin());
        varAlloca = tmpBuilder.CreateAlloca(value->getType(), nullptr, stmt.name);
        namedValues[stmt.name] = varAlloca;
    }
    
    // Store the value
    builder->CreateStore(value, varAlloca);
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
    llvm::Value* varAlloca = namedValues[expr.value];
    if (!varAlloca) {
        // Create a dummy value if not found
        return llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0);
    }
    
    // Load the value from the alloca
    // For LLVM opaque pointers, we need to specify the type explicitly
    if (auto* allocaInst = llvm::dyn_cast<llvm::AllocaInst>(varAlloca)) {
        return builder->CreateLoad(allocaInst->getAllocatedType(), varAlloca, expr.value);
    }
    // Fallback: try to load as int32
    return builder->CreateLoad(llvm::Type::getInt32Ty(context), varAlloca, expr.value);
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
llvm::Value* LLVMCodeGenerator::generateWhileExpression(const WhileExpression& expr) {
    // Get the current function
    llvm::Function* theFunction = builder->GetInsertBlock()->getParent();
    
    // Create blocks for the while loop
    llvm::BasicBlock* condBB = llvm::BasicBlock::Create(context, "while_cond", theFunction);
    llvm::BasicBlock* bodyBB = llvm::BasicBlock::Create(context, "while_body");
    llvm::BasicBlock* afterBB = llvm::BasicBlock::Create(context, "while_end");
    
    // Jump to condition check
    builder->CreateBr(condBB);
    
    // Emit condition block
    builder->SetInsertPoint(condBB);
    llvm::Value* condValue = nullptr;
    if (expr.condition) {
        condValue = generateExpression(*expr.condition);
    }
    
    if (!condValue) {
        // If no condition, treat as false (don't enter loop)
        builder->CreateBr(afterBB);
    } else {
        // Convert condition to boolean if needed
        if (condValue->getType() != llvm::Type::getInt1Ty(context)) {
            condValue = builder->CreateICmpNE(
                condValue,
                llvm::ConstantInt::get(condValue->getType(), 0),
                "whilecond"
            );
        }
        
        // Branch based on condition
        builder->CreateCondBr(condValue, bodyBB, afterBB);
    }
    
    // Emit body block
    theFunction->insert(theFunction->end(), bodyBB);
    builder->SetInsertPoint(bodyBB);
    
    if (expr.body) {
        generateStatement(*expr.body);
    }
    
    // Jump back to condition
    builder->CreateBr(condBB);
    
    // Emit after block
    theFunction->insert(theFunction->end(), afterBB);
    builder->SetInsertPoint(afterBB);
    
    return llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0);
}
#else
void* LLVMCodeGenerator::generateWhileExpression(const WhileExpression& expr) {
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
    // Handle built-in functions
    if (const Identifier* ident = dynamic_cast<const Identifier*>(expr.function.get())) {
        // Handle input() function
        if (ident->value == "input") {
            if (expr.arguments.empty()) {
                // input() - no prompt
                return builder->CreateCall(yort_input_func, {}, "input_result");
            } else {
                // input(prompt) - with prompt
                llvm::Value* promptValue = generateExpression(*expr.arguments[0]);
                if (promptValue) {
                    return builder->CreateCall(yort_input_prompt_func, {promptValue}, "input_result");
                }
                return builder->CreateCall(yort_input_func, {}, "input_result");
            }
        }
        
        // Handle print() function  
        if (ident->value == "print") {
            // Use yort runtime functions for type-specific printing
            for (size_t i = 0; i < expr.arguments.size(); ++i) {
                if (i > 0) {
                    // Print space between arguments
                    builder->CreateCall(yort_print_space_func, {});
                }
                
                const auto& arg = expr.arguments[i];
                
                // Handle array literals - print as compile-time string
                if (const ArrayLiteral* arrLit = dynamic_cast<const ArrayLiteral*>(arg.get())) {
                    std::string arrStr = "[";
                    for (size_t j = 0; j < arrLit->elements.size(); ++j) {
                        if (j > 0) arrStr += ", ";
                        if (const IntegerLiteral* intLit = dynamic_cast<const IntegerLiteral*>(arrLit->elements[j].get())) {
                            arrStr += std::to_string(intLit->value);
                        } else if (const StringLiteral* strLit = dynamic_cast<const StringLiteral*>(arrLit->elements[j].get())) {
                            arrStr += strLit->value;
                        } else if (const BooleanLiteral* boolLit = dynamic_cast<const BooleanLiteral*>(arrLit->elements[j].get())) {
                            arrStr += boolLit->value ? "true" : "false";
                        }
                    }
                    arrStr += "]";
                    
                    llvm::Constant* strConst = llvm::ConstantDataArray::getString(context, arrStr, true);
                    llvm::GlobalVariable* gvar = new llvm::GlobalVariable(
                        *module, strConst->getType(), true,
                        llvm::GlobalValue::PrivateLinkage, strConst, ".str.array"
                    );
                    llvm::Value* zero = llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0);
                    std::vector<llvm::Value*> indices = {zero, zero};
                    llvm::Value* strPtr = builder->CreateInBoundsGEP(strConst->getType(), gvar, indices, "arrstr");
                    builder->CreateCall(yort_print_string_func, {strPtr});
                    continue;
                }
                
                // Handle hash literals - print as compile-time string
                if (const HashLiteral* hashLit = dynamic_cast<const HashLiteral*>(arg.get())) {
                    std::string hashStr = "{";
                    size_t pairIdx = 0;
                    for (const auto& pair : hashLit->pairs) {
                        if (pairIdx > 0) hashStr += ", ";
                        if (const StringLiteral* keyLit = dynamic_cast<const StringLiteral*>(pair.first.get())) {
                            hashStr += keyLit->value + ": ";
                        }
                        if (const IntegerLiteral* valLit = dynamic_cast<const IntegerLiteral*>(pair.second.get())) {
                            hashStr += std::to_string(valLit->value);
                        } else if (const StringLiteral* valLit = dynamic_cast<const StringLiteral*>(pair.second.get())) {
                            hashStr += valLit->value;
                        } else if (const BooleanLiteral* valLit = dynamic_cast<const BooleanLiteral*>(pair.second.get())) {
                            hashStr += valLit->value ? "true" : "false";
                        }
                        pairIdx++;
                    }
                    hashStr += "}";
                    
                    llvm::Constant* strConst = llvm::ConstantDataArray::getString(context, hashStr, true);
                    llvm::GlobalVariable* gvar = new llvm::GlobalVariable(
                        *module, strConst->getType(), true,
                        llvm::GlobalValue::PrivateLinkage, strConst, ".str.hash"
                    );
                    llvm::Value* zero = llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0);
                    std::vector<llvm::Value*> indices = {zero, zero};
                    llvm::Value* strPtr = builder->CreateInBoundsGEP(strConst->getType(), gvar, indices, "hashstr");
                    builder->CreateCall(yort_print_string_func, {strPtr});
                    continue;
                }
                
                // Handle string literals
                if (const StringLiteral* strLit = dynamic_cast<const StringLiteral*>(arg.get())) {
                    llvm::Value* strValue = generateExpression(*arg);
                    builder->CreateCall(yort_print_string_func, {strValue});
                    continue;
                }
                
                // Handle boolean literals
                if (const BooleanLiteral* boolLit = dynamic_cast<const BooleanLiteral*>(arg.get())) {
                    llvm::Value* boolValue = llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), boolLit->value ? 1 : 0);
                    builder->CreateCall(yort_print_bool_func, {boolValue});
                    continue;
                }
                
                // Handle integer literals and expressions
                if (const IntegerLiteral* intLit = dynamic_cast<const IntegerLiteral*>(arg.get())) {
                    llvm::Value* intValue = generateExpression(*arg);
                    if (intValue->getType()->isIntegerTy(32)) {
                        // Extend to 64-bit
                        intValue = builder->CreateSExt(intValue, llvm::Type::getInt64Ty(context), "ext64");
                    }
                    builder->CreateCall(yort_print_int_func, {intValue});
                    continue;
                }
                
                // Handle identifiers and expressions
                llvm::Value* argValue = generateExpression(*arg);
                if (argValue) {
                    // Check if this is an identifier with known type
                    const Identifier* ident = dynamic_cast<const Identifier*>(arg.get());
                    std::string varType = "";
                    if (ident && valueTypes.find(ident->value) != valueTypes.end()) {
                        varType = valueTypes[ident->value];
                    }
                    
                    // Check type and call appropriate print function
                    if (varType == "array") {
                        builder->CreateCall(yort_print_array_func, {argValue});
                    } else if (varType == "hash") {
                        builder->CreateCall(yort_print_hash_func, {argValue});
                    } else if (argValue->getType()->isIntegerTy(1)) {
                        // Boolean value (i1) - extend to i32 for yort_print_bool
                        llvm::Value* boolInt = builder->CreateZExt(argValue, llvm::Type::getInt32Ty(context), "bool_to_i32");
                        builder->CreateCall(yort_print_bool_func, {boolInt});
                    } else if (argValue->getType()->isIntegerTy()) {
                        // Integer value
                        if (argValue->getType()->isIntegerTy(32)) {
                            argValue = builder->CreateSExt(argValue, llvm::Type::getInt64Ty(context), "ext64");
                        }
                        builder->CreateCall(yort_print_int_func, {argValue});
                    } else if (argValue->getType()->isPointerTy()) {
                        // String value (char*)
                        builder->CreateCall(yort_print_string_func, {argValue});
                    }
                }
            }
            
            // Print newline at the end
            builder->CreateCall(yort_print_newline_func, {});
            
            return llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0);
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

llvm::Value* LLVMCodeGenerator::generateArrayLiteral(const ArrayLiteral& expr) {
    // Create array
    llvm::Value* arr = builder->CreateCall(yort_array_create_func, {}, "array");
    
    // Push each element
    for (const auto& elem : expr.elements) {
        llvm::Value* value = nullptr;
        
        if (const IntegerLiteral* intLit = dynamic_cast<const IntegerLiteral*>(elem.get())) {
            // Create int value
            llvm::Value* intVal = llvm::ConstantInt::get(llvm::Type::getInt64Ty(context), intLit->value);
            value = builder->CreateCall(yort_value_create_int_func, {intVal}, "int_val");
        } else if (const StringLiteral* strLit = dynamic_cast<const StringLiteral*>(elem.get())) {
            // Create string value
            llvm::Constant* strConst = llvm::ConstantDataArray::getString(context, strLit->value, true);
            llvm::GlobalVariable* gvar = new llvm::GlobalVariable(
                *module, strConst->getType(), true,
                llvm::GlobalValue::PrivateLinkage, strConst, ".str.arrelem"
            );
            llvm::Value* zero = llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0);
            std::vector<llvm::Value*> indices = {zero, zero};
            llvm::Value* strPtr = builder->CreateInBoundsGEP(strConst->getType(), gvar, indices, "strptr");
            value = builder->CreateCall(yort_value_create_string_func, {strPtr}, "str_val");
        } else if (const BooleanLiteral* boolLit = dynamic_cast<const BooleanLiteral*>(elem.get())) {
            // Create bool value
            llvm::Value* boolVal = llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), boolLit->value ? 1 : 0);
            value = builder->CreateCall(yort_value_create_bool_func, {boolVal}, "bool_val");
        } else {
            // For complex expressions, try to evaluate
            llvm::Value* exprVal = generateExpression(*elem);
            if (exprVal && exprVal->getType()->isIntegerTy()) {
                if (exprVal->getType()->isIntegerTy(32)) {
                    exprVal = builder->CreateSExt(exprVal, llvm::Type::getInt64Ty(context), "ext64");
                } else if (exprVal->getType()->isIntegerTy(1)) {
                    exprVal = builder->CreateZExt(exprVal, llvm::Type::getInt32Ty(context), "bool_to_i32");
                    value = builder->CreateCall(yort_value_create_bool_func, {exprVal}, "bool_val");
                    goto push_value;
                }
                value = builder->CreateCall(yort_value_create_int_func, {exprVal}, "expr_val");
            } else if (exprVal && exprVal->getType()->isPointerTy()) {
                value = builder->CreateCall(yort_value_create_string_func, {exprVal}, "expr_val");
            }
        }
        
        push_value:
        if (value) {
            builder->CreateCall(yort_array_push_func, {arr, value});
        }
    }
    
    return arr;
}

llvm::Value* LLVMCodeGenerator::generateHashLiteral(const HashLiteral& expr) {
    // Create hash
    llvm::Value* hash = builder->CreateCall(yort_hash_create_func, {}, "hash");
    
    // Set each key-value pair
    for (const auto& pair : expr.pairs) {
        // Get key (must be string)
        const StringLiteral* keyLit = dynamic_cast<const StringLiteral*>(pair.first.get());
        if (!keyLit) continue; // Skip non-string keys
        
        // Create key string constant
        llvm::Constant* keyConst = llvm::ConstantDataArray::getString(context, keyLit->value, true);
        llvm::GlobalVariable* keyVar = new llvm::GlobalVariable(
            *module, keyConst->getType(), true,
            llvm::GlobalValue::PrivateLinkage, keyConst, ".str.hashkey"
        );
        llvm::Value* zero = llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), 0);
        std::vector<llvm::Value*> indices = {zero, zero};
        llvm::Value* keyPtr = builder->CreateInBoundsGEP(keyConst->getType(), keyVar, indices, "keyptr");
        
        // Create value
        llvm::Value* value = nullptr;
        
        if (const IntegerLiteral* intLit = dynamic_cast<const IntegerLiteral*>(pair.second.get())) {
            llvm::Value* intVal = llvm::ConstantInt::get(llvm::Type::getInt64Ty(context), intLit->value);
            value = builder->CreateCall(yort_value_create_int_func, {intVal}, "int_val");
        } else if (const StringLiteral* strLit = dynamic_cast<const StringLiteral*>(pair.second.get())) {
            llvm::Constant* strConst = llvm::ConstantDataArray::getString(context, strLit->value, true);
            llvm::GlobalVariable* gvar = new llvm::GlobalVariable(
                *module, strConst->getType(), true,
                llvm::GlobalValue::PrivateLinkage, strConst, ".str.hashval"
            );
            llvm::Value* strPtr = builder->CreateInBoundsGEP(strConst->getType(), gvar, indices, "strptr");
            value = builder->CreateCall(yort_value_create_string_func, {strPtr}, "str_val");
        } else if (const BooleanLiteral* boolLit = dynamic_cast<const BooleanLiteral*>(pair.second.get())) {
            llvm::Value* boolVal = llvm::ConstantInt::get(llvm::Type::getInt32Ty(context), boolLit->value ? 1 : 0);
            value = builder->CreateCall(yort_value_create_bool_func, {boolVal}, "bool_val");
        } else {
            // For complex expressions
            llvm::Value* exprVal = generateExpression(*pair.second);
            if (exprVal && exprVal->getType()->isIntegerTy()) {
                if (exprVal->getType()->isIntegerTy(32)) {
                    exprVal = builder->CreateSExt(exprVal, llvm::Type::getInt64Ty(context), "ext64");
                } else if (exprVal->getType()->isIntegerTy(1)) {
                    exprVal = builder->CreateZExt(exprVal, llvm::Type::getInt32Ty(context), "bool_to_i32");
                    value = builder->CreateCall(yort_value_create_bool_func, {exprVal}, "bool_val");
                    goto set_hash;
                }
                value = builder->CreateCall(yort_value_create_int_func, {exprVal}, "expr_val");
            } else if (exprVal && exprVal->getType()->isPointerTy()) {
                value = builder->CreateCall(yort_value_create_string_func, {exprVal}, "expr_val");
            }
        }
        
        set_hash:
        if (value) {
            builder->CreateCall(yort_hash_set_func, {hash, keyPtr, value});
        }
    }
    
    return hash;
}

#else
void* LLVMCodeGenerator::generateCallExpression(const CallExpression& expr) {
    return nullptr;
}
#endif

#include "code.h"
#include "ast.h"
#include "object.h"
#include <unordered_map>
#include <iostream>

Compiler::Compiler() {
}

void Compiler::compile(const Node& node) {
    if (const Program* program = dynamic_cast<const Program*>(&node)) {
        compileProgram(*program);
    }
}

std::vector<uint8_t> Compiler::getInstructions() const {
    return instructions;
}

std::vector<std::unique_ptr<Object>> Compiler::getConstants() const {
    // Create a copy of constants
    std::vector<std::unique_ptr<Object>> result;
    for (const auto& constant : constants) {
        if (constant) {
            switch (constant->type()) {
                case INTEGER_OBJ: {
                    Integer* intObj = static_cast<Integer*>(constant.get());
                    result.push_back(std::make_unique<Integer>(intObj->value));
                    break;
                }
                case STRING_OBJ: {
                    String* strObj = static_cast<String*>(constant.get());
                    result.push_back(std::make_unique<String>(strObj->value));
                    break;
                }
                case BOOLEAN_OBJ: {
                    Boolean* boolObj = static_cast<Boolean*>(constant.get());
                    result.push_back(std::make_unique<Boolean>(boolObj->value));
                    break;
                }
                default:
                    result.push_back(std::make_unique<Null>());
                    break;
            }
        } else {
            result.push_back(std::make_unique<Null>());
        }
    }
    return result;
}

void Compiler::compileProgram(const Program& program) {
    for (const auto& statement : program.statements) {
        if (statement) {
            compileStatement(*statement);
        }
    }
}

void Compiler::compileStatement(const Statement& statement) {
    if (const LetStatement* letStmt = dynamic_cast<const LetStatement*>(&statement)) {
        compileLetStatement(*letStmt);
    } else if (const ReturnStatement* returnStmt = dynamic_cast<const ReturnStatement*>(&statement)) {
        compileReturnStatement(*returnStmt);
    } else if (const ExpressionStatement* exprStmt = dynamic_cast<const ExpressionStatement*>(&statement)) {
        compileExpressionStatement(*exprStmt);
    } else if (const BlockStatement* blockStmt = dynamic_cast<const BlockStatement*>(&statement)) {
        compileBlockStatement(*blockStmt);
    }
}

void Compiler::compileExpression(const Expression& expression) {
    if (const Identifier* ident = dynamic_cast<const Identifier*>(&expression)) {
        compileIdentifier(*ident);
    } else if (const IntegerLiteral* intLit = dynamic_cast<const IntegerLiteral*>(&expression)) {
        compileIntegerLiteral(*intLit);
    } else if (const StringLiteral* strLit = dynamic_cast<const StringLiteral*>(&expression)) {
        compileStringLiteral(*strLit);
    } else if (const BooleanLiteral* boolLit = dynamic_cast<const BooleanLiteral*>(&expression)) {
        compileBooleanLiteral(*boolLit);
    } else if (const PrefixExpression* prefixExpr = dynamic_cast<const PrefixExpression*>(&expression)) {
        compilePrefixExpression(*prefixExpr);
    } else if (const InfixExpression* infixExpr = dynamic_cast<const InfixExpression*>(&expression)) {
        compileInfixExpression(*infixExpr);
    } else if (const IfExpression* ifExpr = dynamic_cast<const IfExpression*>(&expression)) {
        compileIfExpression(*ifExpr);
    } else if (const WhileExpression* whileExpr = dynamic_cast<const WhileExpression*>(&expression)) {
        compileWhileExpression(*whileExpr);
    } else if (const ForExpression* forExpr = dynamic_cast<const ForExpression*>(&expression)) {
        compileForExpression(*forExpr);
    } else if (const FunctionLiteral* funcLit = dynamic_cast<const FunctionLiteral*>(&expression)) {
        compileFunctionLiteral(*funcLit);
    } else if (const CallExpression* callExpr = dynamic_cast<const CallExpression*>(&expression)) {
        compileCallExpression(*callExpr);
    } else if (const ArrayLiteral* arrayLit = dynamic_cast<const ArrayLiteral*>(&expression)) {
        compileArrayLiteral(*arrayLit);
    } else if (const HashLiteral* hashLit = dynamic_cast<const HashLiteral*>(&expression)) {
        compileHashLiteral(*hashLit);
    }
}

size_t Compiler::addConstant(std::unique_ptr<Object> obj) {
    constants.push_back(std::move(obj));
    return constants.size() - 1;
}

size_t Compiler::emit(Opcode op, std::vector<uint16_t> operands) {
    Instruction instruction(op, operands);
    size_t pos = instructions.size();
    
    for (uint8_t byte : instruction.bytes) {
        instructions.push_back(byte);
    }
    
    return pos;
}

void Compiler::compileLetStatement(const LetStatement& stmt) {
    // Add variable name to symbol table
    if (symbolTable.find(stmt.name) == symbolTable.end()) {
        symbolTable[stmt.name] = symbolTable.size();
    }
    
    if (stmt.value) {
        compileExpression(*stmt.value);
    } else {
        emit(OpNull);
    }
    
    // Get the variable index
    uint16_t varIndex = symbolTable[stmt.name];
    emit(OpSetGlobal, {varIndex});
}

void Compiler::compileReturnStatement(const ReturnStatement& stmt) {
    if (stmt.returnValue) {
        compileExpression(*stmt.returnValue);
    } else {
        emit(OpNull);
    }
    emit(OpReturnValue);
}

void Compiler::compileExpressionStatement(const ExpressionStatement& stmt) {
    if (stmt.expression) {
        compileExpression(*stmt.expression);
    }
    // Pop the result since it's a statement, not used in an expression context
    emit(OpPop);
}

void Compiler::compileBlockStatement(const BlockStatement& stmt) {
    for (const auto& statement : stmt.statements) {
        if (statement) {
            compileStatement(*statement);
        }
    }
}

void Compiler::compileIdentifier(const Identifier& expr) {
    // Check if it's a built-in function
    if (expr.value == "print" || expr.value == "input" || expr.value == "len" || 
        expr.value == "first" || expr.value == "rest" || expr.value == "push") {
        // For built-in functions, we put the function name as a string constant
        auto funcName = std::make_unique<String>(expr.value);
        size_t constIndex = addConstant(std::move(funcName));
        emit(OpConstant, {static_cast<uint16_t>(constIndex)});
    } else {
        // Look up variable in symbol table
        auto it = symbolTable.find(expr.value);
        if (it != symbolTable.end()) {
            emit(OpGetGlobal, {static_cast<uint16_t>(it->second)});
        } else {
            // For now, we just emit a placeholder for getting a global variable
            emit(OpGetGlobal, {0});
        }
    }
}

void Compiler::compileIntegerLiteral(const IntegerLiteral& expr) {
    auto integer = std::make_unique<Integer>(expr.value);
    size_t constIndex = addConstant(std::move(integer));
    emit(OpConstant, {static_cast<uint16_t>(constIndex)});
}

void Compiler::compileStringLiteral(const StringLiteral& expr) {
    auto str = std::make_unique<String>(expr.value);
    size_t constIndex = addConstant(std::move(str));
    emit(OpConstant, {static_cast<uint16_t>(constIndex)});
}

void Compiler::compileBooleanLiteral(const BooleanLiteral& expr) {
    if (expr.value) {
        emit(OpTrue);
    } else {
        emit(OpFalse);
    }
}

void Compiler::compilePrefixExpression(const PrefixExpression& expr) {
    if (expr.right) {
        compileExpression(*expr.right);
    } else {
        emit(OpNull);
    }
    
    if (expr.op == "!") {
        emit(OpBang);
    } else if (expr.op == "-") {
        emit(OpMinus);
    }
}

void Compiler::compileInfixExpression(const InfixExpression& expr) {
    // For some operators, we need to compile left before right
    // For others, like comparison operators, order doesn't matter
    if (expr.left) {
        compileExpression(*expr.left);
    } else {
        emit(OpNull);
    }
    
    if (expr.right) {
        compileExpression(*expr.right);
    } else {
        emit(OpNull);
    }
    
    if (expr.op == "+") {
        emit(OpAdd);
    } else if (expr.op == "-") {
        emit(OpSub);
    } else if (expr.op == "*") {
        emit(OpMul);
    } else if (expr.op == "/") {
        emit(OpDiv);
    } else if (expr.op == "==") {
        emit(OpEqual);
    } else if (expr.op == "!=") {
        emit(OpNotEqual);
    } else if (expr.op == ">") {
        emit(OpGreaterThan);
    } else if (expr.op == "<") {
        emit(OpLessThan);
    }
}

void Compiler::compileIfExpression(const IfExpression& expr) {
    // Compile condition
    if (expr.condition) {
        compileExpression(*expr.condition);
    } else {
        emit(OpNull);
    }
    
    // Emit jump-if-falsy instruction with placeholder offset
    size_t jumpNotTruthyPos = emit(OpJumpNotTruthy, {0});
    
    // Compile consequence
    if (expr.consequence) {
        compileStatement(*expr.consequence);
    }
    
    // Emit jump instruction to skip alternative
    size_t jumpPos = emit(OpJump, {0});
    
    // Calculate offset for the jump-if-falsy instruction
    size_t afterConsequencePos = instructions.size();
    instructions[jumpNotTruthyPos + 1] = static_cast<uint8_t>(afterConsequencePos >> 8);
    instructions[jumpNotTruthyPos + 2] = static_cast<uint8_t>(afterConsequencePos);
    
    // Compile alternative if it exists
    size_t afterAlternativePos = afterConsequencePos;
    if (expr.alternative) {
        compileStatement(*expr.alternative);
        afterAlternativePos = instructions.size();
    }
    
    // Update jump instruction to jump to the end
    instructions[jumpPos + 1] = static_cast<uint8_t>(afterAlternativePos >> 8);
    instructions[jumpPos + 2] = static_cast<uint8_t>(afterAlternativePos);
}

void Compiler::compileWhileExpression(const WhileExpression& expr) {
    // Record the position before the condition for looping back
    size_t loopStart = instructions.size();
    
    // Compile condition
    if (expr.condition) {
        compileExpression(*expr.condition);
    } else {
        emit(OpNull);
    }
    
    // Emit jump-if-falsy instruction with placeholder offset
    size_t jumpNotTruthyPos = emit(OpJumpNotTruthy, {0});
    
    // Compile body
    if (expr.body) {
        compileStatement(*expr.body);
    }
    
    // Jump back to the start of the loop
    emit(OpJump, {static_cast<uint16_t>(loopStart)});
    
    // Calculate offset for the jump-if-falsy instruction (exit loop)
    size_t afterLoopPos = instructions.size();
    instructions[jumpNotTruthyPos + 1] = static_cast<uint8_t>(afterLoopPos >> 8);
    instructions[jumpNotTruthyPos + 2] = static_cast<uint8_t>(afterLoopPos);
}

void Compiler::compileForExpression(const ForExpression& expr) {
    // Compile initializer
    if (expr.initializer) {
        compileStatement(*expr.initializer);
    }
    
    // Record the position before the condition for looping back
    size_t loopStart = instructions.size();
    
    // Compile condition
    if (expr.condition) {
        compileExpression(*expr.condition);
    } else {
        // If no condition, default to true (infinite loop)
        emit(OpTrue);
    }
    
    // Emit jump-if-falsy instruction with placeholder offset
    size_t jumpNotTruthyPos = emit(OpJumpNotTruthy, {0});
    
    // Compile body
    if (expr.body) {
        compileStatement(*expr.body);
    }
    
    // Compile increment
    if (expr.increment) {
        compileExpression(*expr.increment);
        // Pop the result of increment expression since we don't need it
        emit(OpPop);
    }
    
    // Jump back to the start of the loop (condition check)
    emit(OpJump, {static_cast<uint16_t>(loopStart)});
    
    // Calculate offset for the jump-if-falsy instruction (exit loop)
    size_t afterLoopPos = instructions.size();
    instructions[jumpNotTruthyPos + 1] = static_cast<uint8_t>(afterLoopPos >> 8);
    instructions[jumpNotTruthyPos + 2] = static_cast<uint8_t>(afterLoopPos);
}

void Compiler::compileFunctionLiteral(const FunctionLiteral& expr) {
    // For now, we just emit a placeholder
    // In a real implementation, we would compile the function body separately
    emit(OpNull);
}

void Compiler::compileCallExpression(const CallExpression& expr) {
    // Compile the function
    if (expr.function) {
        compileExpression(*expr.function);
    } else {
        emit(OpNull);
    }
    
    // Compile the arguments
    for (const auto& arg : expr.arguments) {
        if (arg) {
            compileExpression(*arg);
        } else {
            emit(OpNull);
        }
    }
    
    // Emit call instruction with number of arguments
    emit(OpCall, {static_cast<uint16_t>(expr.arguments.size())});
}

void Compiler::compileArrayLiteral(const ArrayLiteral& expr) {
    // Compile the elements
    for (const auto& element : expr.elements) {
        if (element) {
            compileExpression(*element);
        } else {
            emit(OpNull);
        }
    }
    
    // Emit array instruction with number of elements
    emit(OpArray, {static_cast<uint16_t>(expr.elements.size())});
}

void Compiler::compileHashLiteral(const HashLiteral& expr) {
    // Compile the pairs
    for (const auto& pair : expr.pairs) {
        if (pair.first) {
            compileExpression(*pair.first);
        } else {
            emit(OpNull);
        }
        
        if (pair.second) {
            compileExpression(*pair.second);
        } else {
            emit(OpNull);
        }
    }
    
    // Emit hash instruction with number of pairs
    emit(OpHash, {static_cast<uint16_t>(expr.pairs.size())});
}
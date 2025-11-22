#include "vm.h"
#include "std.h"
#include <iostream>

VM::VM(const std::vector<uint8_t>& bytecode, const std::vector<std::unique_ptr<Object>>& constants) 
    : bytecode(bytecode), ip(0), sp(0) {
    // Copy constants
    for (const auto& constant : constants) {
        // In a real implementation we would deep copy
        this->constants.push_back(std::unique_ptr<Object>(nullptr));
    }
    
    // Initialize stack
    stack.resize(STACK_SIZE);
    
    // Initialize globals
    globals.resize(GLOBALS_SIZE);
}

std::unique_ptr<Object> VM::run() {
    while (ip < bytecode.size()) {
        Opcode op = static_cast<Opcode>(bytecode[ip++]);
        
        switch (op) {
            case OpConstant: 
                {
                    uint16_t constIndex = readUint16();
                    if (constIndex >= constants.size()) {
                        return std::make_unique<Error>("constant index out of bounds");
                    }
                    // In a real implementation, we would push the constant object
                    push(std::make_unique<Null>());
                }
                break;
                
            case OpAdd:
                {
                    if (sp < 2) {
                        return std::make_unique<Error>("stack underflow in OpAdd");
                    }
                    auto right = pop();
                    auto left = pop();
                    push(std::make_unique<Null>());
                }
                break;
                
            case OpSub:
                {
                    if (sp < 2) {
                        return std::make_unique<Error>("stack underflow in OpSub");
                    }
                    auto right = pop();
                    auto left = pop();
                    push(std::make_unique<Null>());
                }
                break;
                
            case OpMul:
                {
                    if (sp < 2) {
                        return std::make_unique<Error>("stack underflow in OpMul");
                    }
                    auto right = pop();
                    auto left = pop();
                    push(std::make_unique<Null>());
                }
                break;
                
            case OpDiv:
                {
                    if (sp < 2) {
                        return std::make_unique<Error>("stack underflow in OpDiv");
                    }
                    auto right = pop();
                    auto left = pop();
                    push(std::make_unique<Null>());
                }
                break;
                
            case OpPop:
                pop();
                break;
                
            case OpTrue:
                push(std::make_unique<Boolean>(true));
                break;
                
            case OpFalse:
                push(std::make_unique<Boolean>(false));
                break;
                
            case OpEqual:
                {
                    auto right = pop();
                    auto left = pop();
                    // In a real implementation, we would compare the objects
                    push(std::make_unique<Boolean>(false));
                }
                break;
                
            case OpNotEqual:
                {
                    auto right = pop();
                    auto left = pop();
                    // In a real implementation, we would compare the objects
                    push(std::make_unique<Boolean>(true));
                }
                break;
                
            case OpGreaterThan:
                {
                    auto right = pop();
                    auto left = pop();
                    // In a real implementation, we would compare the objects
                    push(std::make_unique<Boolean>(false));
                }
                break;
                
            case OpMinus:
                {
                    auto operand = pop();
                    // In a real implementation, we would negate the operand
                    push(std::make_unique<Null>());
                }
                break;
                
            case OpBang:
                {
                    auto operand = pop();
                    // In a real implementation, we would negate the boolean value
                    push(std::make_unique<Boolean>(false));
                }
                break;
                
            case OpJump:
                {
                    uint16_t pos = readUint16();
                    ip = pos;
                }
                break;
                
            case OpJumpNotTruthy:
                {
                    uint16_t pos = readUint16();
                    auto condition = pop();
                    // In a real implementation, we would check if the condition is truthy
                    // For now, we just jump always
                    ip = pos;
                }
                break;
                
            case OpNull:
                push(std::make_unique<Null>());
                break;
                
            case OpSetGlobal:
                {
                    uint16_t globalIndex = readUint16();
                    auto value = pop();
                    if (globalIndex < globals.size()) {
                        globals[globalIndex] = std::move(value);
                    }
                }
                break;
                
            case OpGetGlobal:
                {
                    uint16_t globalIndex = readUint16();
                    if (globalIndex < globals.size()) {
                        push(std::make_unique<Null>());
                    } else {
                        push(std::make_unique<Null>());
                    }
                }
                break;
                
            case OpArray:
                {
                    uint16_t numElements = readUint16();
                    auto array = std::make_unique<Array>();
                    // In a real implementation, we would pop elements from the stack
                    // and add them to the array
                    push(std::move(array));
                }
                break;
                
            case OpHash:
                {
                    uint16_t numPairs = readUint16();
                    auto hash = std::make_unique<Hash>();
                    // In a real implementation, we would pop pairs from the stack
                    // and add them to the hash
                    push(std::move(hash));
                }
                break;
                
            case OpCall:
                {
                    uint16_t numArgs = readUint16();
                    // In a real implementation, we would call the function
                    // with the provided arguments
                    push(std::make_unique<Null>());
                }
                break;
                
            case OpReturnValue:
                {
                    auto returnValue = pop();
                    // In a real implementation, we would return from the function
                    // with the return value
                    return returnValue;
                }
                break;
                
            case OpReturn:
                push(std::make_unique<Null>());
                break;
                
            default:
                std::cerr << "Unknown opcode: " << static_cast<int>(op) << std::endl;
                return std::make_unique<Error>("unknown opcode");
        }
    }
    
    // If we've run out of instructions, pop and return the final result
    if (sp > 0) {
        return pop();
    }
    
    return std::make_unique<Null>();
}

std::unique_ptr<Object> VM::pop() {
    if (sp == 0) {
        return std::make_unique<Error>("stack underflow");
    }
    
    sp--;
    return std::move(stack[sp]);
}

void VM::push(std::unique_ptr<Object> obj) {
    if (sp >= STACK_SIZE) {
        // In a real implementation, we would return an error
        return;
    }
    
    stack[sp] = std::move(obj);
    sp++;
}

uint16_t VM::readUint16() {
    uint16_t result = static_cast<uint16_t>(bytecode[ip]) << 8;
    result |= static_cast<uint16_t>(bytecode[ip+1]);
    ip += 2;
    return result;
}

uint8_t VM::readUint8() {
    return bytecode[ip++];
}
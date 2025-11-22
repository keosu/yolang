#include "vm.h"
#include <iostream>

VM::VM(const std::vector<uint8_t>& bytecode, const std::vector<std::unique_ptr<Object>>& constants) 
    : bytecode(bytecode), ip(0), sp(0) {
    // Copy constants
    for (const auto& constant : constants) {
        // Note: This is simplified, in a real implementation we would need to deep copy
        this->constants.push_back(std::unique_ptr<Object>(nullptr));
    }
    
    // Initialize stack
    stack.reserve(STACK_SIZE);
    for (size_t i = 0; i < STACK_SIZE; i++) {
        stack.push_back(std::unique_ptr<Object>(nullptr));
    }
    
    // Initialize globals
    globals.reserve(GLOBALS_SIZE);
    for (size_t i = 0; i < GLOBALS_SIZE; i++) {
        globals.push_back(std::unique_ptr<Object>(nullptr));
    }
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
                    auto right = pop();
                    auto left = pop();
                    // In a real implementation, we would perform the addition
                    push(std::make_unique<Null>());
                }
                break;
                
            case OpPop:
                pop();
                break;
                
            default:
                std::cerr << "Unknown opcode: " << static_cast<int>(op) << std::endl;
                return std::make_unique<Error>("unknown opcode");
        }
    }
    
    return pop();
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
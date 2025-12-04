#include "vm.h"
#include "std.h"
#include <iostream>
#include <algorithm>
#include <unordered_map>

VM::VM(const std::vector<uint8_t>& bytecode, const std::vector<std::unique_ptr<Object>>& constants) 
    : bytecode(bytecode), ip(0), sp(0) {
    // Copy constants
    for (const auto& constant : constants) {
        if (constant) {
            switch (constant->type()) {
                case INTEGER_OBJ: {
                    Integer* intObj = static_cast<Integer*>(constant.get());
                    this->constants.push_back(std::make_unique<Integer>(intObj->value));
                    break;
                }
                case STRING_OBJ: {
                    String* strObj = static_cast<String*>(constant.get());
                    this->constants.push_back(std::make_unique<String>(strObj->value));
                    break;
                }
                case BOOLEAN_OBJ: {
                    Boolean* boolObj = static_cast<Boolean*>(constant.get());
                    this->constants.push_back(std::make_unique<Boolean>(boolObj->value));
                    break;
                }
                default:
                    this->constants.push_back(std::make_unique<Null>());
                    break;
            }
        } else {
            this->constants.push_back(std::make_unique<Null>());
        }
    }
    
    // Initialize stack
    stack.resize(STACK_SIZE);
    
    // Initialize globals
    globals.resize(GLOBALS_SIZE);
    
    // Initialize symbol table for global variables
    globalSymbols["print"] = 0;  // print function at index 0
    
    // Initialize standard library
    stdLib = std::make_unique<StandardLibrary>();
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
                    // Create a copy of the constant
                    if (constants[constIndex]) {
                        switch (constants[constIndex]->type()) {
                            case INTEGER_OBJ: {
                                Integer* intObj = static_cast<Integer*>(constants[constIndex].get());
                                push(std::make_unique<Integer>(intObj->value));
                                break;
                            }
                            case STRING_OBJ: {
                                String* strObj = static_cast<String*>(constants[constIndex].get());
                                push(std::make_unique<String>(strObj->value));
                                break;
                            }
                            case BOOLEAN_OBJ: {
                                Boolean* boolObj = static_cast<Boolean*>(constants[constIndex].get());
                                push(std::make_unique<Boolean>(boolObj->value));
                                break;
                            }
                            default:
                                push(std::make_unique<Null>());
                                break;
                        }
                    } else {
                        push(std::make_unique<Null>());
                    }
                }
                break;
                
            case OpAdd:
                {
                    if (sp < 2) {
                        return std::make_unique<Error>("stack underflow in OpAdd");
                    }
                    auto right = pop();
                    auto left = pop();
                    
                    if (left->type() == INTEGER_OBJ && right->type() == INTEGER_OBJ) {
                        long long leftVal = static_cast<Integer*>(left.get())->value;
                        long long rightVal = static_cast<Integer*>(right.get())->value;
                        push(std::make_unique<Integer>(leftVal + rightVal));
                    } else {
                        push(std::make_unique<Null>());
                    }
                }
                break;
                
            case OpSub:
                {
                    if (sp < 2) {
                        return std::make_unique<Error>("stack underflow in OpSub");
                    }
                    auto right = pop();
                    auto left = pop();
                    
                    if (left->type() == INTEGER_OBJ && right->type() == INTEGER_OBJ) {
                        long long leftVal = static_cast<Integer*>(left.get())->value;
                        long long rightVal = static_cast<Integer*>(right.get())->value;
                        push(std::make_unique<Integer>(leftVal - rightVal));
                    } else {
                        push(std::make_unique<Null>());
                    }
                }
                break;
                
            case OpMul:
                {
                    if (sp < 2) {
                        return std::make_unique<Error>("stack underflow in OpMul");
                    }
                    auto right = pop();
                    auto left = pop();
                    
                    if (left->type() == INTEGER_OBJ && right->type() == INTEGER_OBJ) {
                        long long leftVal = static_cast<Integer*>(left.get())->value;
                        long long rightVal = static_cast<Integer*>(right.get())->value;
                        push(std::make_unique<Integer>(leftVal * rightVal));
                    } else {
                        push(std::make_unique<Null>());
                    }
                }
                break;
                
            case OpDiv:
                {
                    if (sp < 2) {
                        return std::make_unique<Error>("stack underflow in OpDiv");
                    }
                    auto right = pop();
                    auto left = pop();
                    
                    if (left->type() == INTEGER_OBJ && right->type() == INTEGER_OBJ) {
                        long long leftVal = static_cast<Integer*>(left.get())->value;
                        long long rightVal = static_cast<Integer*>(right.get())->value;
                        if (rightVal != 0) {
                            push(std::make_unique<Integer>(leftVal / rightVal));
                        } else {
                            push(std::make_unique<Error>("division by zero"));
                        }
                    } else {
                        push(std::make_unique<Null>());
                    }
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
                    
                    if (left->type() == INTEGER_OBJ && right->type() == INTEGER_OBJ) {
                        long long leftVal = static_cast<Integer*>(left.get())->value;
                        long long rightVal = static_cast<Integer*>(right.get())->value;
                        push(std::make_unique<Boolean>(leftVal == rightVal));
                    } else if (left->type() == BOOLEAN_OBJ && right->type() == BOOLEAN_OBJ) {
                        bool leftVal = static_cast<Boolean*>(left.get())->value;
                        bool rightVal = static_cast<Boolean*>(right.get())->value;
                        push(std::make_unique<Boolean>(leftVal == rightVal));
                    } else {
                        push(std::make_unique<Boolean>(false));
                    }
                }
                break;
                
            case OpNotEqual:
                {
                    auto right = pop();
                    auto left = pop();
                    
                    if (left->type() == INTEGER_OBJ && right->type() == INTEGER_OBJ) {
                        long long leftVal = static_cast<Integer*>(left.get())->value;
                        long long rightVal = static_cast<Integer*>(right.get())->value;
                        push(std::make_unique<Boolean>(leftVal != rightVal));
                    } else if (left->type() == BOOLEAN_OBJ && right->type() == BOOLEAN_OBJ) {
                        bool leftVal = static_cast<Boolean*>(left.get())->value;
                        bool rightVal = static_cast<Boolean*>(right.get())->value;
                        push(std::make_unique<Boolean>(leftVal != rightVal));
                    } else {
                        push(std::make_unique<Boolean>(true));
                    }
                }
                break;
                
            case OpGreaterThan:
                {
                    auto right = pop();
                    auto left = pop();
                    
                    if (left->type() == INTEGER_OBJ && right->type() == INTEGER_OBJ) {
                        long long leftVal = static_cast<Integer*>(left.get())->value;
                        long long rightVal = static_cast<Integer*>(right.get())->value;
                        push(std::make_unique<Boolean>(leftVal > rightVal));
                    } else {
                        push(std::make_unique<Boolean>(false));
                    }
                }
                break;
                
            case OpLessThan:
                {
                    auto right = pop();
                    auto left = pop();
                    
                    if (left->type() == INTEGER_OBJ && right->type() == INTEGER_OBJ) {
                        long long leftVal = static_cast<Integer*>(left.get())->value;
                        long long rightVal = static_cast<Integer*>(right.get())->value;
                        push(std::make_unique<Boolean>(leftVal < rightVal));
                    } else {
                        push(std::make_unique<Boolean>(false));
                    }
                }
                break;
                
            case OpMinus:
                {
                    auto operand = pop();
                    
                    if (operand->type() == INTEGER_OBJ) {
                        long long val = static_cast<Integer*>(operand.get())->value;
                        push(std::make_unique<Integer>(-val));
                    } else {
                        push(std::make_unique<Null>());
                    }
                }
                break;
                
            case OpBang:
                {
                    auto operand = pop();
                    
                    if (operand->type() == BOOLEAN_OBJ) {
                        bool val = static_cast<Boolean*>(operand.get())->value;
                        push(std::make_unique<Boolean>(!val));
                    } else {
                        push(std::make_unique<Boolean>(false));
                    }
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
                    bool isTruthy = false;
                    
                    if (condition) {
                        switch (condition->type()) {
                            case BOOLEAN_OBJ:
                                isTruthy = static_cast<Boolean*>(condition.get())->value;
                                break;
                            case INTEGER_OBJ:
                                isTruthy = static_cast<Integer*>(condition.get())->value != 0;
                                break;
                            default:
                                isTruthy = true;
                                break;
                        }
                    }
                    
                    if (!isTruthy) {
                        ip = pos;
                    }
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
                    if (globalIndex < globals.size() && globals[globalIndex]) {
                        // Use deep copy for all types (including nested structures)
                        push(deepCopyObject(globals[globalIndex].get()));
                    } else {
                        push(std::make_unique<Null>());
                    }
                }
                break;
                
            case OpArray:
                {
                    uint16_t numElements = readUint16();
                    auto array = std::make_unique<Array>();
                    // Pop elements from the stack and add them to the array
                    if (sp >= numElements) {
                        for (uint16_t i = 0; i < numElements; ++i) {
                            array->elements.push_back(pop());
                        }
                        // Reverse the order since we popped from the stack
                        std::reverse(array->elements.begin(), array->elements.end());
                    }
                    push(std::move(array));
                }
                break;
                
            case OpHash:
                {
                    uint16_t numPairs = readUint16();
                    auto hash = std::make_unique<Hash>();
                    // Pop pairs from the stack and add them to the hash
                    if (sp >= numPairs * 2) {
                        for (uint16_t i = 0; i < numPairs; ++i) {
                            auto value = pop();
                            auto key = pop();
                            if (key && value) {
                                hash->pairs[key->inspect()] = std::move(value);
                            }
                        }
                    }
                    push(std::move(hash));
                }
                break;
                
            case OpCall:
                {
                    uint16_t numArgs = readUint16();
                    // Collect arguments - we need to copy them, not move them
                    // because the standard library expects to read from them
                    std::vector<std::unique_ptr<Object>> args;
                    if (sp >= numArgs + 1) {  // +1 for the function itself
                        // Collect references to arguments without popping yet
                        std::vector<Object*> argRefs;
                        for (uint16_t i = 0; i < numArgs; ++i) {
                            if (sp > i + 1) {
                                argRefs.push_back(stack[sp - i - 1].get());
                            }
                        }
                        // Reverse to get correct order
                        std::reverse(argRefs.begin(), argRefs.end());
                        
                        // Create deep copies of the arguments (supports nested structures)
                        for (auto* argRef : argRefs) {
                            args.push_back(deepCopyObject(argRef));
                        }
                        
                        // Now pop the arguments
                        for (uint16_t i = 0; i < numArgs; ++i) {
                            pop();
                        }
                        
                        // Pop the function
                        auto functionObj = pop();
                        
                        // Check if it's a built-in function
                        if (functionObj && functionObj->type() == STRING_OBJ) {
                            String* funcName = static_cast<String*>(functionObj.get());
                            auto result = stdLib->callFunction(funcName->value, args);
                            push(std::move(result));
                        } else {
                            push(std::make_unique<Null>());
                        }
                    } else {
                        push(std::make_unique<Error>("stack underflow in OpCall"));
                    }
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
        return std::make_unique<Null>();
    }
    
    sp--;
    return std::move(stack[sp]);
}

void VM::push(std::unique_ptr<Object> obj) {
    if (sp >= STACK_SIZE) {
        // In a real implementation, we would handle this error appropriately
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

// Deep copy an object recursively
std::unique_ptr<Object> VM::deepCopyObject(const Object* obj) {
    if (!obj) {
        return std::make_unique<Null>();
    }
    
    switch (obj->type()) {
        case INTEGER_OBJ:
            return std::make_unique<Integer>(static_cast<const Integer*>(obj)->value);
            
        case STRING_OBJ:
            return std::make_unique<String>(static_cast<const String*>(obj)->value);
            
        case BOOLEAN_OBJ:
            return std::make_unique<Boolean>(static_cast<const Boolean*>(obj)->value);
            
        case ARRAY_OBJ: {
            auto arr = std::make_unique<Array>();
            const Array* srcArray = static_cast<const Array*>(obj);
            for (const auto& elem : srcArray->elements) {
                arr->elements.push_back(deepCopyObject(elem.get())); // Recursive!
            }
            return arr;
        }
        
        case HASH_OBJ: {
            auto hash = std::make_unique<Hash>();
            const Hash* srcHash = static_cast<const Hash*>(obj);
            for (const auto& pair : srcHash->pairs) {
                hash->pairs[pair.first] = deepCopyObject(pair.second.get()); // Recursive!
            }
            return hash;
        }
        
        case NULL_OBJ:
            return std::make_unique<Null>();
            
        default:
            return std::make_unique<Null>();
    }
}
#ifndef OPCODE_H
#define OPCODE_H

#include <cstdint>
#include <string>
#include <vector>

enum Opcode : uint8_t {
    OpConstant = 0,
    OpAdd,
    OpSub,
    OpMul,
    OpDiv,
    OpPop,
    OpTrue,
    OpFalse,
    OpEqual,
    OpNotEqual,
    OpGreaterThan,
    OpLessThan,
    OpMinus,
    OpBang,
    OpJumpNotTruthy,
    OpJump,
    OpNull,
    OpSetGlobal,
    OpGetGlobal,
    OpArray,
    OpHash,
    OpIndex,
    OpCall,
    OpReturnValue,
    OpReturn,
    OpGetLocal,
    OpSetLocal
};

std::string opcodeToString(Opcode op);
uint8_t opcodeArgCount(Opcode op);

struct Instruction {
    std::vector<uint8_t> bytes;
    
    Instruction() {}
    
    Instruction(Opcode op) {
        bytes.push_back(static_cast<uint8_t>(op));
    }
    
    Instruction(Opcode op, std::vector<uint16_t> operands) {
        bytes.push_back(static_cast<uint8_t>(op));
        for (uint16_t operand : operands) {
            bytes.push_back(static_cast<uint8_t>(operand >> 8));
            bytes.push_back(static_cast<uint8_t>(operand));
        }
    }
    
    std::string toString() const;
};

#endif // OPCODE_H
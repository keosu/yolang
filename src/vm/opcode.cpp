#include "opcode.h"
#include <sstream>
#include <iomanip>

std::string opcodeToString(Opcode op) {
    switch (op) {
        case OpConstant: return "OpConstant";
        case OpAdd: return "OpAdd";
        case OpSub: return "OpSub";
        case OpMul: return "OpMul";
        case OpDiv: return "OpDiv";
        case OpPop: return "OpPop";
        case OpTrue: return "OpTrue";
        case OpFalse: return "OpFalse";
        case OpEqual: return "OpEqual";
        case OpNotEqual: return "OpNotEqual";
        case OpGreaterThan: return "OpGreaterThan";
        case OpLessThan: return "OpLessThan";
        case OpMinus: return "OpMinus";
        case OpBang: return "OpBang";
        case OpJumpNotTruthy: return "OpJumpNotTruthy";
        case OpJump: return "OpJump";
        case OpNull: return "OpNull";
        case OpSetGlobal: return "OpSetGlobal";
        case OpGetGlobal: return "OpGetGlobal";
        case OpArray: return "OpArray";
        case OpHash: return "OpHash";
        case OpIndex: return "OpIndex";
        case OpCall: return "OpCall";
        case OpReturnValue: return "OpReturnValue";
        case OpReturn: return "OpReturn";
        case OpGetLocal: return "OpGetLocal";
        case OpSetLocal: return "OpSetLocal";
        default: return "Unknown";
    }
}

uint8_t opcodeArgCount(Opcode op) {
    switch (op) {
        case OpConstant:
        case OpJumpNotTruthy:
        case OpJump:
        case OpSetGlobal:
        case OpGetGlobal:
        case OpArray:
        case OpHash:
        case OpCall:
        case OpGetLocal:
        case OpSetLocal:
            return 2; // 2 bytes for uint16_t
        case OpIndex:
        case OpReturnValue:
        case OpReturn:
        case OpPop:
        case OpTrue:
        case OpFalse:
        case OpEqual:
        case OpNotEqual:
        case OpGreaterThan:
        case OpLessThan:
        case OpMinus:
        case OpBang:
        case OpNull:
        case OpAdd:
        case OpSub:
        case OpMul:
        case OpDiv:
            return 0;
        default:
            return 0;
    }
}

std::string Instruction::toString() const {
    if (bytes.empty()) {
        return "<empty>";
    }
    
    Opcode op = static_cast<Opcode>(bytes[0]);
    std::ostringstream oss;
    oss << opcodeToString(op);
    
    if (bytes.size() > 1) {
        oss << " ";
        for (size_t i = 1; i < bytes.size(); i++) {
            if (i > 1) oss << " ";
            oss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(bytes[i]);
        }
    }
    
    return oss.str();
}
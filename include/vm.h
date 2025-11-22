#ifndef VM_H
#define VM_H

#include "object.h"
#include "opcode.h"
#include <vector>
#include <cstdint>
#include <memory>

const size_t STACK_SIZE = 2048;
const size_t GLOBALS_SIZE = 65536;

class VM {
private:
    std::vector<uint8_t> bytecode;
    size_t ip; // instruction pointer
    
    std::vector<std::unique_ptr<Object>> constants;
    
    // Stack
    std::vector<std::unique_ptr<Object>> stack;
    size_t sp; // stack pointer (always points to the next free slot)
    
    // Globals
    std::vector<std::unique_ptr<Object>> globals;
    
public:
    VM(const std::vector<uint8_t>& bytecode, const std::vector<std::unique_ptr<Object>>& constants);
    
    std::unique_ptr<Object> run();
    
private:
    std::unique_ptr<Object> pop();
    void push(std::unique_ptr<Object> obj);
    uint16_t readUint16();
    uint8_t readUint8();
};

#endif // VM_H
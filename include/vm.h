#ifndef VM_H
#define VM_H

#include "code.h"
#include "object.h"
#include "std.h"
#include <vector>
#include <memory>
#include <unordered_map>

const size_t STACK_SIZE = 2048;
const size_t GLOBALS_SIZE = 65536;

class VM {
private:
    std::vector<uint8_t> bytecode;
    size_t ip; // instruction pointer
    std::vector<std::unique_ptr<Object>> stack;
    size_t sp; // stack pointer
    std::vector<std::unique_ptr<Object>> constants;
    std::vector<std::unique_ptr<Object>> globals;
    std::unordered_map<std::string, uint16_t> globalSymbols;
    std::unique_ptr<StandardLibrary> stdLib;

    std::unique_ptr<Object> pop();
    void push(std::unique_ptr<Object> obj);
    uint16_t readUint16();
    uint8_t readUint8();
    std::unique_ptr<Object> deepCopyObject(const Object* obj);

public:
    VM(const std::vector<uint8_t>& bytecode, const std::vector<std::unique_ptr<Object>>& constants);
    std::unique_ptr<Object> run();
};

#endif // VM_H
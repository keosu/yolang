#ifndef CODE_H
#define CODE_H

#include "opcode.h"
#include "ast.h"
#include <vector>
#include <memory>
#include <unordered_map>

class Compiler {
private:
    std::vector<uint8_t> instructions;
    std::vector<std::unique_ptr<Object>> constants;
    
public:
    Compiler();
    
    void compile(const Node& node);
    std::vector<uint8_t> getInstructions() const;
    std::vector<std::unique_ptr<Object>> getConstants() const;
    
private:
    void compileProgram(const Program& program);
    void compileStatement(const Statement& statement);
    void compileExpression(const Expression& expression);
    
    size_t addConstant(std::unique_ptr<Object> obj);
    size_t emit(Opcode op, std::vector<uint16_t> operands = {});
};

// Forward declaration for Object
class Object;

#endif // CODE_H
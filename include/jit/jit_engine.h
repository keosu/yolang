#ifndef JIT_ENGINE_H
#define JIT_ENGINE_H

#include <string>
#include <memory>

#ifdef HAS_LLVM
#include <llvm/IR/Module.h>
#include <llvm/ExecutionEngine/Orc/LLJIT.h>
#endif

class JITEngine {
public:
    JITEngine();
    ~JITEngine();
    
    // Initialize LLVM JIT
    bool initialize();
    
    // Execute module using JIT
    int executeModule(llvm::Module* module);
    
    // Register runtime symbols
    void registerRuntimeSymbols();
    
private:
#ifdef HAS_LLVM
    std::unique_ptr<llvm::orc::LLJIT> jit;
#endif
    bool initialized;
};

#endif // JIT_ENGINE_H


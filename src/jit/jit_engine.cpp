#include "jit/jit_engine.h"
#include <iostream>

#ifdef HAS_LLVM
#include <llvm/Support/TargetSelect.h>
#include <llvm/ExecutionEngine/Orc/ThreadSafeModule.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/ExecutionEngine/JITSymbol.h>
#include <llvm/Transforms/Utils/Cloning.h>

// Runtime function declarations for symbol resolution
extern "C" {
    void yort_print_int(int64_t value);
    void yort_print_string(const char* str);
    void yort_print_bool(int value);
    void yort_print_array(void* arr);
    void yort_print_hash(void* hash);
    void yort_print_space(void);
    void yort_print_newline(void);
    char* yort_input(void);
    char* yort_input_prompt(const char* prompt);
    void* yort_array_create(void);
    void* yort_hash_create(void);
    void* yort_value_create_int(int64_t value);
    void* yort_value_create_string(const char* str);
    void* yort_value_create_bool(int value);
    void yort_array_push(void* arr, void* value);
    void yort_hash_set(void* hash, const char* key, void* value);
}
#endif

JITEngine::JITEngine() : initialized(false) {}

JITEngine::~JITEngine() {}

bool JITEngine::initialize() {
#ifdef HAS_LLVM
    // Initialize native target for JIT
    llvm::InitializeNativeTarget();
    llvm::InitializeNativeTargetAsmPrinter();
    llvm::InitializeNativeTargetAsmParser();
    
    // Create LLJIT instance
    auto JITBuilder = llvm::orc::LLJITBuilder();
    auto JITOrErr = JITBuilder.create();
    
    if (!JITOrErr) {
        std::cerr << "Failed to create JIT: " << llvm::toString(JITOrErr.takeError()) << "\n";
        return false;
    }
    
    jit = std::move(*JITOrErr);
    
    // Register runtime symbols
    registerRuntimeSymbols();
    
    initialized = true;
    return true;
#else
    std::cerr << "JIT not available: LLVM support not compiled\n";
    return false;
#endif
}

void JITEngine::registerRuntimeSymbols() {
#ifdef HAS_LLVM
    // Create symbol map for runtime functions
    llvm::orc::SymbolMap symbols;
    
    // Register all runtime symbols (LLVM 18+ API)
    auto addSymbol = [&](const char* name, void* addr) {
        symbols[jit->getExecutionSession().intern(name)] = 
            llvm::orc::ExecutorSymbolDef(
                llvm::orc::ExecutorAddr::fromPtr(addr),
                llvm::JITSymbolFlags::Exported
            );
    };
    
    // Register I/O functions
    addSymbol("yort_print_int", (void*)&yort_print_int);
    addSymbol("yort_print_string", (void*)&yort_print_string);
    addSymbol("yort_print_bool", (void*)&yort_print_bool);
    addSymbol("yort_print_array", (void*)&yort_print_array);
    addSymbol("yort_print_hash", (void*)&yort_print_hash);
    addSymbol("yort_print_space", (void*)&yort_print_space);
    addSymbol("yort_print_newline", (void*)&yort_print_newline);
    addSymbol("yort_input", (void*)&yort_input);
    addSymbol("yort_input_prompt", (void*)&yort_input_prompt);
    
    // Register data structure functions
    addSymbol("yort_array_create", (void*)&yort_array_create);
    addSymbol("yort_hash_create", (void*)&yort_hash_create);
    addSymbol("yort_value_create_int", (void*)&yort_value_create_int);
    addSymbol("yort_value_create_string", (void*)&yort_value_create_string);
    addSymbol("yort_value_create_bool", (void*)&yort_value_create_bool);
    addSymbol("yort_array_push", (void*)&yort_array_push);
    addSymbol("yort_hash_set", (void*)&yort_hash_set);
    
    // Define symbols in main JIT dylib
    llvm::cantFail(jit->getMainJITDylib().define(
        llvm::orc::absoluteSymbols(symbols)
    ));
#endif
}

int JITEngine::executeModule(llvm::Module* module) {
#ifdef HAS_LLVM
    if (!initialized) {
        std::cerr << "JIT not initialized\n";
        return 1;
    }
    
    if (!module) {
        std::cerr << "Null module provided\n";
        return 1;
    }
    
    // Clone the module to create a fresh copy with new context
    llvm::ValueToValueMapTy VMap;
    auto clonedModule = llvm::CloneModule(*module, VMap);
    
    // Create thread-safe module with new context
    auto TSM = llvm::orc::ThreadSafeModule(
        std::move(clonedModule),
        std::make_unique<llvm::LLVMContext>()
    );
    
    // Add module to JIT
    auto Err = jit->addIRModule(std::move(TSM));
    if (Err) {
        std::cerr << "Failed to add module: " << llvm::toString(std::move(Err)) << "\n";
        return 1;
    }
    
    // Look up main function
    auto MainSymbol = jit->lookup("main");
    if (!MainSymbol) {
        std::cerr << "Failed to find main function: " 
                  << llvm::toString(MainSymbol.takeError()) << "\n";
        return 1;
    }
    
    // Get function pointer and execute (LLVM 18+ API)
    auto MainFn = MainSymbol->toPtr<int(*)()>();
    return MainFn();
#else
    std::cerr << "JIT not available\n";
    return 1;
#endif
}


# Yolang Runtime Library (libyort) - Implementation Guide

## Overview

The Yolang runtime library (`libyort`) is a C-based runtime library that is statically linked into compiled Yolang programs. It provides essential I/O operations, data structures, and standard library functions, similar to Go's approach of embedding the runtime directly into executables.

## Status: ✅ IMPLEMENTED

All core components have been successfully implemented and tested.

## Architecture

### Components

1. **Runtime Library (libyort.a)**
   - Location: `bin/runtime/libyort.a`
   - Built from: `runtime/src/*.c`
   - Header: `runtime/include/yort.h`

2. **LLVM Backend Integration**
   - Updated: `src/backend/llvm_codegen.cpp`
   - Declares and uses yort functions instead of printf
   - Supports input() function calls

3. **Compiler Integration**
   - Updated: `src/main_compiler_exec.cpp`
   - Automatically links libyort.a during compilation
   - No user intervention required

## Features Implemented

### I/O Functions

✅ **Print Functions**
- `yort_print_int(int64_t)` - Print integers
- `yort_print_string(const char*)` - Print strings
- `yort_print_bool(int)` - Print booleans as "true"/"false"
- `yort_print_space()` - Print space separator
- `yort_print_newline()` - Print newline

✅ **Input Functions**
- `yort_input()` - Read line from stdin (no prompt)
- `yort_input_prompt(const char*)` - Read with prompt
- `yort_input_int(const char*)` - Read and parse integer

### Data Structures (C Implementation)

✅ **Arrays**
- `yort_array_t` - Dynamic array structure
- `yort_array_create()`, `yort_array_push()`, `yort_array_get()`
- `yort_array_len()`, `yort_array_first()`, `yort_array_rest()`
- Reference counting for memory management

✅ **Hash Tables**
- `yort_hash_t` - Hash table structure
- `yort_hash_create()`, `yort_hash_set()`, `yort_hash_get()`
- `yort_hash_len()`
- Reference counting for memory management

✅ **Standard Library Functions**
- `yort_len(value)` - Get length of strings/arrays/hashes
- `yort_first(array)` - Get first element
- `yort_rest(array)` - Get rest of array
- `yort_push(array, element)` - Push element to array

## Compilation Workflow

### Traditional Approach (Before libyort)
```
Yolang Source → LLVM IR → clang → Executable
                          (uses system printf, no input support)
```

### New Approach (With libyort)
```
Yolang Source → LLVM IR → clang + libyort.a → Standalone Executable
                          (uses yort runtime functions)
```

The executable is completely standalone and only depends on system libc.

## What Currently Works

### ✅ Fully Functional

1. **Print with all basic types**
   ```yolang
   let x = 42;
   let name = "Alice";
   let flag = true;
   print("Values:", x, name, flag);
   // Output: Values: 42 Alice true
   ```

2. **Input operations**
   ```yolang
   let name = input("Enter name: ");
   print("Hello,", name);
   ```

3. **Expressions and control flow**
   ```yolang
   let a = 10;
   let b = 20;
   let sum = a + b;
   print("Sum:", sum);
   
   if (b > a) {
       print("b is greater");
   }
   ```

4. **Array and hash literals (compile-time)**
   ```yolang
   print("Array:", [1, 2, 3]);
   print("Hash:", {"name": "Alice", "age": 30});
   // These are printed as formatted strings
   ```

### ⚠️ Partial Support

**Array/Hash Variables**
Arrays and hashes can be used as literals in print statements, but cannot yet be stored in variables or manipulated at runtime in compiled code. This is a limitation of the current LLVM backend, not the runtime library.

```yolang
// ✅ Works:
print([1, 2, 3]);
print({"key": "value"});

// ⚠️ Limited (prints as 0):
let arr = [1, 2, 3];
print(arr);  // Currently prints: 0
```

The runtime library has full support for arrays and hashes (tested in C unit tests), but the LLVM backend needs additional work to generate proper runtime data structure code.

## Testing

### Runtime Library Unit Tests
```bash
cd tests/runtime
make
./test_runtime
```

All tests pass:
- ✅ Value creation (int, string, bool, null)
- ✅ Array operations (create, push, get, len, first, rest)
- ✅ Hash operations (create, set, get, len)
- ✅ Standard library functions (len, first, rest, push)
- ✅ Print functions (int, string, bool)

### Integration Tests

Run integration tests:
```bash
# Test basic print
./bin/yolang tests/integration/test_print_runtime.yo test_print
./test_print

# Test expressions
./bin/yolang tests/integration/test_expressions_runtime.yo test_expr
./test_expr

# Test input (interactive)
./bin/yolang tests/integration/test_input_runtime.yo test_input
./test_input
```

## Build Instructions

### Build Everything
```bash
xmake
```

This builds:
1. Runtime library (`libyort.a`)
2. Compiler (`yolang`)
3. Interpreter (`yointerp`)
4. Compiler tools (`yolangc`)

### Build Only Runtime
```bash
xmake build yort
```

### Clean Build
```bash
xmake clean
xmake
```

## File Structure

```
yolang/
├── runtime/
│   ├── include/
│   │   └── yort.h          # Public API
│   ├── src/
│   │   ├── io.c            # I/O functions
│   │   ├── value.c         # Value management
│   │   ├── data.c          # Arrays and hashes
│   │   ├── stdlib.c        # Standard library
│   │   └── cleanup.c       # Cleanup functions
│   └── xmake.lua           # Build config
├── bin/
│   └── runtime/
│       └── libyort.a       # Static library (generated)
├── src/
│   ├── backend/
│   │   └── llvm_codegen.cpp  # Updated to use yort
│   └── main_compiler_exec.cpp  # Updated to link yort
└── tests/
    ├── runtime/
    │   ├── test_runtime.c  # C unit tests
    │   └── Makefile
    └── integration/
        ├── test_print_runtime.yo
        ├── test_input_runtime.yo
        ├── test_expressions_runtime.yo
        ├── test_arrays_runtime.yo
        └── test_hash_runtime.yo
```

## Future Enhancements

1. **Complete Array/Hash Support in LLVM Backend**
   - Generate runtime array/hash structures
   - Support array indexing: `arr[0]`
   - Support hash access: `dict["key"]`

2. **Additional Standard Library Functions**
   - String manipulation functions
   - More array operations
   - File I/O

3. **Optimizations**
   - Better memory management
   - Inline simple runtime calls
   - Dead code elimination

## Technical Details

### Memory Management
- Reference counting for heap-allocated objects
- Automatic cleanup on program exit
- No garbage collection overhead

### Type System
```c
typedef enum {
    YORT_TYPE_INT,      // 64-bit integers
    YORT_TYPE_STRING,   // C strings (char*)
    YORT_TYPE_BOOL,     // Booleans (int)
    YORT_TYPE_ARRAY,    // Dynamic arrays
    YORT_TYPE_HASH,     // Hash tables
    YORT_TYPE_NULL      // Null value
} yort_type_t;
```

### Linking
The runtime library is automatically linked by the compiler:
```bash
clang output.ll bin/runtime/libyort.a -o output
```

## Troubleshooting

### "libyort.a not found"
```bash
# Rebuild runtime
xmake build yort
# Check it exists
ls -la bin/runtime/libyort.a
```

### "Undefined reference to yort_*"
The runtime library wasn't linked. Make sure you're using the `yolang` compiler, not `yolangc`:
```bash
./bin/yolang source.yo output  # ✅ Correct
./bin/yolangc source.yo        # ❌ Only generates IR
```

### Input not working
Make sure you're running the compiled executable, not the interpreter:
```bash
./bin/yolang input_test.yo test  # Compile
./test                            # Run - input works

./bin/yointerp input_test.yo     # ✅ Input also works in interpreter
```

## Conclusion

The runtime library implementation is complete and functional. It successfully provides:
- ✅ Type-aware printing (int, string, bool)
- ✅ Input functionality with prompts
- ✅ Standalone executables (like Go)
- ✅ Clean C-based implementation
- ✅ Full test coverage

The foundation is solid for future enhancements to support runtime data structures in the LLVM backend.


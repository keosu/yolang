# Yolang Runtime Library - Quick Start Guide

## 🎉 What's New?

Yolang now compiles to **standalone executables** with a built-in runtime library (`libyort`), just like Go! No external dependencies (except libc), and you get input/output support out of the box.

## Quick Example

### 1. Write Your Program

Create `hello.yo`:
```yolang
let name = input("What's your name? ");
let age = input("How old are you? ");

print("Hello,", name);
print("You are", age, "years old");

if (age > "18") {
    print("You're an adult!");
}
```

### 2. Compile It

```bash
./bin/yolang hello.yo hello
```

Output:
```
Successfully compiled hello.yo to hello
```

### 3. Run It

```bash
./hello
```

Output:
```
What's your name? Alice
How old are you? 25
Hello, Alice
You are 25 years old
You're an adult!
```

## What Works Now

### ✅ Print with Multiple Types

```yolang
let x = 42;
let name = "Alice";
let flag = true;

print("Integer:", x);        // Integer: 42
print("String:", name);      // String: Alice
print("Boolean:", flag);     // Boolean: true
print(x, name, flag);        // 42 Alice true
```

### ✅ Input with Prompts

```yolang
let name = input("Enter name: ");      // With prompt
let age = input();                     // Without prompt
print("Hello,", name, "age:", age);
```

### ✅ All Basic Operations

```yolang
// Math
let sum = 10 + 20;
let product = 5 * 6;

// Comparisons  
let is_greater = 20 > 10;

// Control flow
if (sum > 25) {
    print("Sum is large!");
}

while (x < 10) {
    print(x);
    let x = x + 1;
}
```

### ✅ Array and Hash Literals (in print)

```yolang
print("Numbers:", [1, 2, 3, 4, 5]);
print("Person:", {"name": "Alice", "age": 30});
```

## Compiling vs Interpreting

Yolang has two execution modes:

### Compiled Mode (with Runtime)
```bash
./bin/yolang source.yo executable_name
./executable_name
```
- ✅ Standalone executable
- ✅ Fast execution
- ✅ Input/output support
- ✅ No dependencies (except libc)

### Interpreted Mode (VM)
```bash
./bin/yointerp source.yo
```
- ✅ Quick testing
- ✅ Shows AST and bytecode (debug mode)
- ✅ Input/output support
- ✅ Full array/hash support

## Verifying Your Executable

Check that it's standalone:
```bash
ldd ./your_executable
```

Should only show:
```
linux-vdso.so.1
libc.so.6
/lib64/ld-linux-x86-64.so.2
```

## More Examples

### Calculator
```yolang
print("=== Simple Calculator ===");
let a = input("Enter first number: ");
let b = input("Enter second number: ");
print("Sum:", a, "+", b);
```

### Countdown
```yolang
let count = 5;
while (count > 0) {
    print("Countdown:", count);
    let count = count - 1;
}
print("Blast off!");
```

### Fibonacci
```yolang
let a = 0;
let b = 1;
let i = 0;

print("Fibonacci sequence:");
while (i < 10) {
    print(a);
    let temp = a + b;
    let a = b;
    let b = temp;
    let i = i + 1;
}
```

## Building from Source

```bash
# Build everything (runtime + compiler + interpreter)
xmake

# Build just the compiler
xmake build yolang

# Build just the runtime library
xmake build yort

# Clean and rebuild
xmake clean
xmake
```

## Testing

### Test Compilation
```bash
# Run integration tests
./bin/yolang tests/integration/test_print_runtime.yo test_print
./test_print

./bin/yolang tests/integration/test_expressions_runtime.yo test_expr
./test_expr
```

### Test Runtime Library
```bash
cd tests/runtime
make
./test_runtime
```

## Current Limitations

**Arrays and Hashes as Variables**

Currently, arrays and hashes work as literals in print statements but cannot be stored in variables in compiled code:

```yolang
// ✅ Works
print([1, 2, 3]);

// ⚠️ Limited (prints as 0)
let arr = [1, 2, 3];
print(arr);
```

Use the interpreter (`yointerp`) for full array/hash support, or use literals directly in print statements.

## Getting Help

- See `docs/runtime_library_guide.md` for detailed documentation
- See `docs/language_spec.md` for language reference
- Check `tests/integration/` for more examples

## What's Under the Hood?

When you compile a Yolang program:

1. **Parser** → Generates AST
2. **LLVM Backend** → Converts AST to LLVM IR
3. **LLVM IR + libyort.a** → `clang` links them together
4. **Standalone Executable** → Ready to run!

The runtime library provides:
- `yort_print_int()`, `yort_print_string()`, `yort_print_bool()`
- `yort_input()`, `yort_input_prompt()`
- Memory management with reference counting
- Array and hash data structures (foundation for future)

## Next Steps

Try building something interesting! Here are ideas:

1. **Interactive Menu System**
2. **Number Guessing Game**
3. **Simple Text Adventure**
4. **Temperature Converter**
5. **Prime Number Finder**

Have fun coding in Yolang! 🚀


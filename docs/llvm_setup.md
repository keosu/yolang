# LLVM Setup Guide

This document explains how to properly configure LLVM for the Yolang project.

## Current Status

The Yolang project has two main components:
1. `yointerp` - The interpreter (no LLVM dependency)
2. `yolangc` and `yolang` - The compiler and compiler+executor (require LLVM)

**Note**: Currently, the compiler (`yolangc`) only generates and prints LLVM IR to stdout. It does not automatically compile the IR to a native executable. This is an area for future enhancement.

## LLVM Dependency Management

### Option 1: Using xmake packages (Recommended)

If you have xmake properly configured with package management:

```bash
# Install LLVM via xmake
xmake require llvm

# Configure to use xmake packages
xmake f -p linux --requirement="llvm"
xmake
```

### Option 2: Using system LLVM

If you have LLVM installed on your system:

1. Check your LLVM installation:
   ```bash
   llvm-config --version
   llvm-config --libs
   llvm-config --ldflags
   llvm-config --cxxflags
   ```

2. Modify the xmake.lua file to include proper LLVM linking:
   ```lua
   target("yolangc")
       set_kind("binary")
       add_files("src/main_compiler.cpp")
       add_files("src/frontend/*.cpp")
       add_files("src/backend/*.cpp")
       add_files("src/std/*.cpp")
       
       -- Add system LLVM
       add_syslinks("LLVM-18")  -- or appropriate version
       add_linkdirs("/usr/lib/llvm-18/lib")  -- or appropriate path
       add_includedirs("/usr/lib/llvm-18/include")  -- or appropriate path
       add_cxflags("-std=c++17", "-fexceptions")
   
       add_includedirs("include")
       set_targetdir("bin")
   ```

### Option 3: Manual LLVM linking

For manual LLVM linking, you might need to specify individual LLVM libraries:

```lua
target("yolangc")
    set_kind("binary")
    add_files("src/main_compiler.cpp")
    add_files("src/frontend/*.cpp")
    add_files("src/backend/*.cpp")
    add_files("src/std/*.cpp")
    
    -- Add specific LLVM libraries
    add_syslinks(
        "LLVMCore",
        "LLVMExecutionEngine", 
        "LLVMRuntimeDyld",
        "LLVMX86CodeGen",
        "LLVMX86AsmPrinter",
        "LLVMX86Desc",
        "LLVMX86Info",
        "LLVMMC",
        "LLVMSupport",
        "LLVMAnalysis",
        "LLVMScalarOpts",
        "LLVMTransformUtils",
        "LLVMInstCombine",
        "LLVMTarget",
        "LLVMMCJIT"
    )
    add_linkdirs("/usr/lib/llvm-18/lib")
    add_includedirs("/usr/lib/llvm-18/include")
    add_cxflags("-std=c++17", "-fexceptions")

    add_includedirs("include")
    set_targetdir("bin")
```

## Testing LLVM Integration

To test that LLVM is properly linked:

1. Build the project:
   ```bash
   xmake
   ```

2. Run the compiler with a simple test file:
   ```bash
   echo 'let x = 42; print("Value:", x);' > test.yo
   ./bin/yolangc test.yo
   ```

   This should output LLVM IR to stdout.

## Troubleshooting

### Common Issues

1. **Library not found errors**: Make sure LLVM libraries are installed and the paths are correct.

2. **Version mismatch**: Ensure the LLVM version used for compilation matches the headers.

3. **Missing dependencies**: Some LLVM installations might be missing certain components.

4. **Exception handling**: Make sure `-fexceptions` flag is enabled when compiling.

### Checking Your Installation

To verify your LLVM installation:

```bash
# Check if llvm-config is available
which llvm-config

# Check LLVM version
llvm-config --version

# Check compilation flags
llvm-config --cxxflags

# Check linking flags
llvm-config --ldflags

# Check available libraries
llvm-config --libs
```

## Platform-Specific Notes

### Ubuntu/Debian

```bash
# Install LLVM
sudo apt-get install llvm-18-dev libllvm18 llvm-18-tools

# Or for older versions
sudo apt-get install llvm-dev libllvm12 llvm-12-dev
```

### CentOS/RHEL

```bash
sudo yum install llvm-devel
```

### macOS

```bash
# Using Homebrew
brew install llvm
```

Then update paths in xmake.lua accordingly.

## Future Enhancements

The current implementation only generates LLVM IR. Future enhancements could include:

1. Automatically compiling the generated IR to native executables
2. Adding optimization passes
3. Supporting more complex language features
4. Improving error handling and reporting

## Best Practices

1. Always use the same LLVM version for compilation and linking
2. Prefer using `llvm-config` to get the correct flags
3. Test with the interpreter first (`yointerp`) which doesn't require LLVM
4. Document your LLVM setup for future reference
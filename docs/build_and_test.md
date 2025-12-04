# Build and Test Guide

This document explains how to build and test the Yolang project using xmake.

## Building the Project

### Prerequisites

1. Install xmake (version 2.5.1 or higher)
2. Install LLVM development libraries (if not using xmake packages)

### Building with xmake

To build the project, simply run:

```bash
cd /path/to/yolang
xmake
```

This will build all targets:
- `yolangc`: The compiler
- `yointerp`: The interpreter
- `yolang`: The compiler that executes the generated program

### LLVM Dependency Management

The project supports two ways of managing LLVM dependencies:

1. **Using xmake packages** (recommended):
   ```bash
   xmake f -p linux -a x86_64 --requirement="llvm 12.x"
   xmake
   ```

2. **Using system LLVM** (fallback):
   If xmake packages are not available, the build system will try to link against system LLVM libraries.

## Running Tests

### Using xmake test

To run all tests:

```bash
xmake test
```

This will run all registered tests defined in the `tests/xmake.lua` file.

### Individual test targets

You can also run individual test targets:

```bash
# Run lexer tests
xmake run lexer_test

# Run interpreter with test file
xmake run interp_test

# Run compiler with test file
xmake run compiler_test
```

## Unit Testing

The project supports unit testing with Catch2. To use Catch2:

1. Install Catch2:
   ```bash
   xmake require catch2
   ```

2. Reconfigure and build:
   ```bash
   xmake f -c
   xmake
   ```

3. Run unit tests:
   ```bash
   xmake run unittest_example
   ```

If Catch2 is not available, a simple built-in test framework will be used instead.

## 当前测试状态

当前测试框架存在以下问题：
1. 多个测试同时运行时输出混乱
2. 测试失败主要因为输出混乱而非功能问题

建议的手动测试方法：
1. 分别测试每个组件的功能
2. 使用简单的测试用例验证核心功能
3. 逐步增加复杂性以验证高级功能

## 最佳实践

1. 始终在干净的构建环境中进行测试
2. 使用简单的测试用例来验证基本功能
3. 逐步增加测试复杂性
4. 检查生成的 LLVM IR 是否符合预期
5. 验证解释器和编译器的输出一致性
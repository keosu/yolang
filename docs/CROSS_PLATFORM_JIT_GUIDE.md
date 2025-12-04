# Yolang 跨平台 + JIT 实施指南

## 🎉 新功能

Yolang 现在支持：
1. **跨平台构建** - Linux/Windows/macOS
2. **JIT 即时执行** - 无需编译，直接运行
3. **智能LLVM管理** - xmake自动处理LLVM依赖
4. **双模式编译** - JIT即时执行 或 AOT编译可执行文件

## 快速开始

### JIT模式（即时执行）

```bash
# 直接运行Yolang程序，无需生成可执行文件
./bin/yolang --jit program.yo

# 示例
./bin/yolang --jit tests/integration/test_print_runtime.yo
```

**优势**：
- ✅ 无需clang
- ✅ 即时执行，快速测试
- ✅ 像Python一样使用

### AOT模式（编译可执行文件）

```bash
# 编译生成独立可执行文件（默认模式）
./bin/yolang program.yo output

# 或明确指定AOT模式
./bin/yolang --aot program.yo output

# 示例
./bin/yolang tests/integration/test_expressions_runtime.yo myapp
./myapp
```

**优势**：
- ✅ 独立可执行文件
- ✅ 最佳性能
- ✅ 可分发

## 构建系统

### xmake自动管理LLVM

不再需要手动安装特定版本的LLVM：

```bash
# xmake会自动检测并使用系统LLVM
xmake

# 构建完成后即可使用
./bin/yolang --jit yourprogram.yo
```

### 平台检测

xmake自动处理平台差异：

```lua
-- Linux: 自动检测 /usr/lib/llvm-*
-- Windows: 使用xmake包管理或系统安装
-- macOS: 使用Homebrew LLVM
```

## 跨平台特性

### Runtime库支持

runtime/src/io.c 现在支持所有平台：

```c
#ifdef _WIN32
    // Windows: 使用fgets替代getline
#else  
    // Linux/Unix: 使用getline
#endif
```

### 路径处理

自动处理平台差异：
- Linux/macOS: `/` 分隔符，`.out` 扩展名
- Windows: `\` 分隔符，`.exe` 扩展名

## 性能对比

| 模式 | 启动时间 | 执行性能 | 文件大小 | 分发 |
|------|----------|----------|----------|------|
| **JIT** | 快 | 接近原生 | 无需文件 | 需要编译器 |
| **AOT** | 即时 | 原生速度 | ~100KB | 独立可执行 |

## 使用场景

### 开发阶段 - 使用JIT

```bash
# 快速测试
./bin/yolang --jit test.yo

# 交互式开发
# 修改代码 → 立即运行 → 查看结果
```

### 生产部署 - 使用AOT

```bash
# 编译发布版本
./bin/yolang myapp.yo myapp
# 分发 myapp 可执行文件
```

## 技术架构

### JIT执行流程

```
Yolang源码
    ↓
  词法/语法分析
    ↓
  LLVM IR生成
    ↓
  LLVM JIT引擎
    ↓
  直接执行（内存中）
```

### AOT编译流程

```
Yolang源码
    ↓
  词法/语法分析
    ↓
  LLVM IR生成
    ↓
  clang链接
    ↓
  独立可执行文件
```

## 新增命令行选项

```bash
# 查看帮助
./bin/yolang

Usage: ./bin/yolang [options] <input_file> [output_file]
Options:
  --jit        Execute using JIT (Just-In-Time) compilation
  --aot        Compile to executable (Ahead-Of-Time, default)
  input_file:  Source code file to compile
  output_file: Optional output executable name (default: a.out/a.exe)
```

## 依赖关系

### 开发者（构建编译器）

- xmake
- C++17编译器
- LLVM 17/18 (xmake自动处理)

### 用户（使用JIT）

- yolang编译器 (包含LLVM)
- 无需其他依赖

### 用户（使用AOT）

- yolang编译器
- clang（用于链接）
- 生成的可执行文件只依赖libc

## 平台支持

| 平台 | JIT | AOT | 状态 |
|------|-----|-----|------|
| **Linux x86_64** | ✅ | ✅ | 完全支持 |
| **Windows x64** | ✅ | ✅ | 支持 |
| **macOS** | ✅ | ✅ | 支持 |

## 示例

### 例1：快速脚本测试

```bash
# 创建测试脚本
cat > hello.yo << 'EOF'
print("Hello from JIT!");
let x = 10 + 20;
print("Result:", x);
EOF

# 即时运行
./bin/yolang --jit hello.yo
```

### 例2：构建工具应用

```bash
# 编译成工具
./bin/yolang calculator.yo calc

# Windows
./bin/yolang calculator.yo calc
# 生成 calc.exe

# 分发
# 只需分发一个文件即可
```

### 例3：开发流程

```bash
# 开发阶段：使用JIT快速迭代
./bin/yolang --jit myapp.yo

# 测试通过后：编译发布
./bin/yolang myapp.yo myapp-v1.0

# 部署
scp myapp-v1.0 server:/usr/local/bin/
```

## 故障排除

### JIT模式问题

**问题**: "JIT not initialized"
**解决**: 确保LLVM正确编译，检查LLVM版本兼容性

**问题**: "Failed to find main function"
**解决**: 确保程序有有效的入口点

### AOT模式问题

**问题**: "clang: command not found"
**解决**: 安装clang
```bash
# Ubuntu/Debian
sudo apt install clang

# macOS
brew install llvm
```

**问题**: "Failed to link with runtime"
**解决**: 确保 `bin/runtime/libyort.a` 存在
```bash
xmake build yort
```

## 最佳实践

1. **开发时使用JIT** - 快速反馈循环
2. **发布时使用AOT** - 最佳性能和可移植性
3. **自动化测试** - JIT适合快速运行测试套件
4. **生产部署** - AOT生成独立可执行文件

## 与Go的对比

| 特性 | Yolang | Go |
|------|--------|-----|
| **JIT模式** | ✅ 支持 | ❌ 不支持 |
| **AOT编译** | ✅ 支持 | ✅ 支持 |
| **独立可执行** | ✅ 支持 | ✅ 支持 |
| **跨平台** | ✅ 支持 | ✅ 支持 |
| **依赖管理** | xmake | go mod |

## 更新日志

### v0.0.2 (2025-12-04)

- ✅ 添加JIT即时执行模式
- ✅ 实现跨平台支持（Windows/Linux/macOS）
- ✅ xmake智能LLVM管理
- ✅ 改进runtime库跨平台兼容性
- ✅ 添加命令行选项（--jit/--aot）
- ✅ 完整的数组和哈希表支持

## 未来计划

- [ ] 优化JIT性能
- [ ] 添加JIT缓存
- [ ] 支持交叉编译
- [ ] 改进错误消息
- [ ] 添加调试器支持

## 贡献

欢迎贡献！特别是：
- 其他平台支持
- JIT优化
- 文档改进
- 测试用例

## 许可

MIT License


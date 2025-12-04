# Yolang 示例程序

本目录包含完整的Yolang示例程序，用于演示语言特性和进行集成测试。

## 运行示例

### 使用解释器运行
```bash
./bin/yointerp tests/examples/<example>.yo
```

### 使用编译器运行
```bash
./bin/yolang tests/examples/<example>.yo
./a.out
```

## 示例列表

### 1. simple_program.yo
基本程序示例，演示变量声明和print函数。

```bash
./bin/yointerp tests/examples/simple_program.yo
```

### 2. fibonacci.yo
斐波那契数列生成器，演示while循环和算术运算。

```bash
./bin/yointerp tests/examples/fibonacci.yo
# 输出: 0, 1, 1, 2, 3, 5, 8, 13, 21, 34
```

### 3. calculator.yo
简单计算器，演示基本算术运算。

```bash
./bin/yointerp tests/examples/calculator.yo
```

### 4. while_loops.yo
While循环示例。

```bash
./bin/yointerp tests/examples/while_loops.yo
```

### 5. nested_loops.yo
嵌套循环示例。

```bash
./bin/yointerp tests/examples/nested_loops.yo
```

### 6. input_test.yo ⭐ NEW
演示input()函数的基本用法，从控制台读取输入。

```bash
# 交互式运行
./bin/yointerp tests/examples/input_test.yo

# 或使用管道输入
echo -e "Alice\n42" | ./bin/yointerp tests/examples/input_test.yo
```

**程序输出**:
```
What is your name?
Hello,  Alice
Enter a number:
You entered:  42
```

### 7. input_with_prompt.yo ⭐ NEW
演示带提示消息的input()函数。

```bash
# 交互式运行
./bin/yointerp tests/examples/input_with_prompt.yo

# 或使用管道输入
echo -e "Bob\n25" | ./bin/yointerp tests/examples/input_with_prompt.yo
```

**程序输出**:
```
Enter your name: Welcome,  Bob
Enter your age: You are  25  years old
```

### 8. interactive_demo.yo ⭐ NEW
完整的交互式演示程序，综合展示input()和print()的使用。

```bash
# 交互式运行
./bin/yointerp tests/examples/interactive_demo.yo

# 或使用管道输入测试
echo -e "Charlie\n30\nred\n100\n200" | ./bin/yointerp tests/examples/interactive_demo.yo
```

**程序输出**:
```
=== Yolang Interactive Demo ===
What is your name? Nice to meet you,  Charlie !
How old are you? So you are  30  years old.
What's your favorite color? Charlie 's favorite color is  red .
Let's do some math!
Enter first number: Enter second number: You entered:  100  and  200
=== Demo Complete ===
Thank you for trying Yolang!
```

## 输入/输出函数

### print(...) 函数
打印任意数量的参数到标准输出，参数之间用空格分隔。

```yo
print("Hello, World!");
print("The answer is:", 42);
let x = 10;
print("x =", x);
```

### input([prompt]) 函数 ⭐ NEW
从标准输入读取一行文本。

**语法**:
- `input()` - 无提示消息
- `input("提示消息")` - 带提示消息

**返回值**: 字符串类型

**示例**:
```yo
// 带提示
let name = input("What is your name? ");
print("Hello,", name);

// 不带提示
let age = input();
print("Age:", age);
```

## 注意事项

1. **input()函数返回字符串**: 所有输入都作为字符串返回，即使输入的是数字
2. **换行符处理**: input()自动去除输入行末的换行符
3. **管道输入**: 可以使用`echo -e "line1\nline2" | ./bin/yointerp`进行非交互式测试
4. **解释器输出**: 使用`yointerp`时会显示编译和执行过程的详细信息

## 集成测试

这些示例程序也用于集成测试（tests/integration/end_to_end_test.cpp）。运行集成测试：

```bash
xmake test e2e
```





# Runtime Integration Tests

These tests verify that compiled Yolang programs work correctly with the libyort runtime library.

## Test Files

1. **test_print_runtime.yo** - Tests print functionality with different types
2. **test_input_runtime.yo** - Tests input functionality (interactive)
3. **test_arrays_runtime.yo** - Tests array literals
4. **test_hash_runtime.yo** - Tests hash literals
5. **test_expressions_runtime.yo** - Tests expressions and control flow

## Running Tests

### Build the compiler and runtime
```bash
cd /home/keosu/yolang
xmake
```

### Compile and run a test
```bash
# Example: test print functionality
./bin/yolang tests/integration/test_print_runtime.yo
./a.out

# Or with custom output name
./bin/yolang tests/integration/test_print_runtime.yo test_print
./test_print
```

### Run all tests
```bash
for test in tests/integration/test_*_runtime.yo; do
    echo "Testing: $test"
    ./bin/yolang "$test" "$(basename $test .yo)"
    ./$(basename $test .yo)
    echo "---"
done
```

## Expected Output

### test_print_runtime.yo
```
Hello from Yolang!
Integer: 42
String: Alice
Boolean: true
Multiple args: 42 Alice true
```

### test_arrays_runtime.yo
```
Numbers: [1, 2, 3, 4, 5]
Names: [Alice, Bob, Charlie]
Mixed: [42, hello, true]
Array test completed!
```

### test_hash_runtime.yo
```
Person: {name: Alice, age: 30}
Config: {debug: true, port: 8080}
Hash test completed!
```

### test_expressions_runtime.yo
```
a = 10
b = 20
a + b = 30
b - a = 10
a * b = 200
b / a = 2
b > a: true
b is greater than a
Expression test completed!
```

## Verification

After running a test:
1. Check that the executable is standalone (no dependencies except libc)
2. Verify output matches expected results
3. Check for memory leaks with valgrind (optional):
   ```bash
   valgrind --leak-check=full ./test_print
   ```


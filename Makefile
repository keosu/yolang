# Makefile for Yolang Programming Language

# Variables
BUILD_DIR = bin
TESTS_DIR = tests
XMAKE = xmake

# Default target
.PHONY: all
all: build

# Build the project
.PHONY: build
build:
	$(XMAKE)

# Clean build artifacts
.PHONY: clean
clean:
	$(XMAKE) clean

# Run all tests with interpreter
.PHONY: test-interp
test-interp: build
	@echo "Testing with interpreter..."
	@for test in $(TESTS_DIR)/*.yo; do \
		echo "Running $$test..."; \
		./$(BUILD_DIR)/yointerp "$$test"; \
		echo; \
	done

# Generate LLVM IR for all tests
.PHONY: test-llvm
test-llvm: build
	@echo "Generating LLVM IR..."
	@for test in $(TESTS_DIR)/*.yo; do \
		echo "Processing $$test..."; \
		./$(BUILD_DIR)/yolang "$$test" > "$$test.ll"; \
		echo "Generated $$test.ll"; \
	done

# Compile all tests to executables
.PHONY: test-compile
test-compile: build
	@echo "Compiling to executables..."
	@for test in $(TESTS_DIR)/*.yo; do \
		basename=$$(basename "$$test" .yo); \
		echo "Compiling $$test..."; \
		./$(BUILD_DIR)/yolangc "$$test" "$$basename"; \
		echo "Generated $$basename"; \
	done

# Install dependencies (Ubuntu/Debian)
.PHONY: install-deps
install-deps:
	sudo apt-get update
	sudo apt-get install -y xmake llvm-dev clang

# Help
.PHONY: help
help:
	@echo "Yolang Makefile"
	@echo "=============="
	@echo "Available targets:"
	@echo "  all           - Build the project (default)"
	@echo "  build         - Build the project"
	@echo "  clean         - Clean build artifacts"
	@echo "  test-interp   - Run all tests with interpreter"
	@echo "  test-llvm     - Generate LLVM IR for all tests"
	@echo "  test-compile  - Compile all tests to executables"
	@echo "  install-deps  - Install dependencies (Ubuntu/Debian)"
	@echo "  help          - Show this help message"
# Compiler and flags
CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Iinclude -O3

# Project structure
SRC_DIR := src
BUILD_DIR := build
TARGET := lox

# Find all .cpp files recursively
SRCS := $(shell find $(SRC_DIR) -name '*.cpp')
OBJS := $(SRCS:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)
INCLUDE_DIRS := $(shell find include -type d)
CXXFLAGS += $(addprefix -I, $(INCLUDE_DIRS))


# Default rule
all: $(TARGET)

# Link step
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@


# Compile step
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR) $(TARGET)

# Run program
run: $(TARGET)
	./$(TARGET) lox_script/main.lox 


# Debug build: add flags
debug: CXXFLAGS += -g -O2 -DDEBUG_TRACE_EXECUTION
debug: $(TARGET)

# Run program
run: $(TARGET)
	./$(TARGET) lox_script/main.lox

# Debug + run (optional convenience)
debug-run: debug
	./$(TARGET) lox_script/main.lox






#########
# TESTS #
#########



######################
# Scanner test files #
######################

# Build Scanner Test
TEST_SCANNER_SRC = src/test_harness/test_scanner.cpp
TEST_SCANNER_OBJ = build/test_harness/test_scanner.o
scanner_test_harness: build/test_harness/test_scanner.o build/frontend/scanner.o build/common/error.o build/common/util.o
	$(CXX) $(CXXFLAGS) $^ -o test_scanner
build/test_harness/test_scanner.o: src/test_harness/test_scanner.cpp
	mkdir -p build/test_harness
	$(CXX) $(CXXFLAGS) -c $< -o $@
SCANNER_TEST_DIR = test/frontend/scanner_test
SCANNER_TESTS = $(wildcard $(SCANNER_TEST_DIR)/*.lox)
# Target to run all scanner tests
.PHONY: test_scanner
test_scanner: scanner_test_harness
	@echo "Running scanner tests..."
	@passed=0; failed=0; \
	for testfile in $(SCANNER_TESTS); do \
		output="$${testfile%.lox}.out"; \
		expected="$${testfile}.expected"; \
		echo "Running $$testfile -> $$output..."; \
		./test_scanner $$testfile $$output; \
		if diff -q $$output $$expected >/dev/null; then \
			echo "PASS: $$testfile"; \
			passed=$$((passed+1)); \
		else \
			echo "FAIL: $$testfile"; \
			diff $$output $$expected; \
			failed=$$((failed+1)); \
		fi; \
	done; \
	echo "Scanner tests done. Passed: $$passed, Failed: $$failed"; \
	if [ $$failed -ne 0 ]; then exit 1; fi















.PHONY: all clean run print


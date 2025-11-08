# ===================================================================
# 🚀 Robust & Scalable Makefile for Graph-Based Routing System
# ===================================================================

# ---------- Compiler and Project Settings ----------
CXX         := g++
CXXFLAGS    := -std=c++17 -O2 -Wall
LDFLAGS     :=
TARGET      := phase1

# ---------- Automatic Source & Header Discovery ----------
SRCS := $(wildcard src/*.cpp)
HEADERS := $(wildcard include/*.hpp)
OBJS := $(SRCS:.cpp=.o)

# ---------- Include Path ----------
CXXFLAGS += -Iinclude

# ---------- Python Scripts for Testing ----------
PYTHON        := python3
SCRIPTS_DIR   := scripts
GEN_VALID     := $(SCRIPTS_DIR)/generate_valid_testcases.py
GEN_EXPECTED  := $(SCRIPTS_DIR)/generate_expected_outputs.py
VALIDATOR     := $(SCRIPTS_DIR)/smart_validator.py

# ---------- Directory Definitions ----------
TESTCASE_DIR := testcases
OUTPUT_DIR   := outputs

# ---------- Terminal Colors ----------
GREEN  := \033[1;32m
RED    := \033[1;31m
YELLOW := \033[1;33m
CYAN   := \033[1;36m
RESET  := \033[0m

# ===================================================================
# 🧱 Primary Targets
# ===================================================================

# The default target. 'make' now runs the full test pipeline.
all: runtests

# ------------------------------------------
# 🏗️  Compile the C++ source code
# Usage: make compile
# ------------------------------------------
compile: $(TARGET)

# Main build rule for the executable
$(TARGET): $(OBJS)
	@echo "$(CYAN)🔗 Linking executable '$(TARGET)'...$(RESET)"
	@$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)
	@echo "$(GREEN)✅ Build successful. Executable is '$(TARGET)'.$(RESET)"

# Pattern rule for building object files from source files
%.o: %.cpp $(HEADERS)
	@echo "$(CYAN)🔧 Compiling '$<'...$(RESET)"
	@$(CXX) $(CXXFLAGS) -c $< -o $@

# ------------------------------------------
# 🧩 Test Generation
# Usage: make generate
# ------------------------------------------
generate:
	@echo "\n$(CYAN)🧩 Generating test cases and expected outputs...$(RESET)"
	@mkdir -p $(TESTCASE_DIR)/valid
	@$(PYTHON) $(GEN_VALID)
	@$(PYTHON) $(GEN_EXPECTED)
	@echo "$(GREEN)✅ Test case generation complete.$(RESET)"

# ------------------------------------------
# 🚀 Test Execution & Validation
# ------------------------------------------
run: compile
	@echo "\n$(CYAN)🚀 Running '$(TARGET)' on all valid testcases...$(RESET)"
	@mkdir -p $(OUTPUT_DIR)
	@for i in $$(seq -w 1 50); do \
		graph="$(TESTCASE_DIR)/valid/testcase_$${i}_graph.json"; \
		queries="$(TESTCASE_DIR)/valid/testcase_$${i}_queries.json"; \
		output="$(OUTPUT_DIR)/testcase_$${i}_output.json"; \
		if [ -f "$$graph" ] && [ -f "$$queries" ]; then \
			printf "$(YELLOW)▶️  Running testcase $$i...$(RESET)\n"; \
			./$(TARGET) $$graph $$queries $$output >/dev/null 2>&1 || \
				printf "$(RED)❌ Error running testcase $$i.$(RESET)\n"; \
		fi; \
	done
	@echo "$(GREEN)✅ All testcases executed.$(RESET)"

validate:
	@echo "\n$(CYAN)🔍 Validating all outputs...$(RESET)"
	@pass=0; fail=0; total=0; \
	for i in $$(seq -w 1 50); do \
		expected="$(TESTCASE_DIR)/valid/testcase_$${i}_expected.json"; \
		actual="$(OUTPUT_DIR)/testcase_$${i}_output.json"; \
		if [ -f "$$expected" ] && [ -f "$$actual" ]; then \
			total=$$((total+1)); \
			if $(PYTHON) $(VALIDATOR) "$$expected" "$$actual" > /dev/null; then \
				printf "$(GREEN)✅ Testcase $$i PASSED$(RESET)\n"; pass=$$((pass+1)); \
			else \
				printf "$(RED)❌ Testcase $$i FAILED$(RESET)\n"; fail=$$((fail+1)); \
			fi; \
		fi; \
	done; \
	echo "\n$(CYAN)📊 VALIDATION SUMMARY: $$pass / $$total passed.$(RESET)"

# ------------------------------------------
# 🧪 Full Pipeline Command
# Usage: make runtests (or just 'make')
# ------------------------------------------
runtests: clean generate compile run validate
	@echo "\n$(GREEN)🎯 Full test pipeline completed!$(RESET)"

# ------------------------------------------
# 🧹 Cleanup
# Usage: make clean
# ------------------------------------------
clean:
	@echo "\n$(CYAN)🧹 Cleaning up project...$(RESET)"
	@rm -f $(TARGET)
	@rm -f $(OBJS)
	@rm -rf $(OUTPUT_DIR) $(TESTCASE_DIR)
	@echo "$(GREEN)✅ Cleaned successfully.$(RESET)"

# ------------------------------------------
# 🧾 Help Menu
# Usage: make help
# ------------------------------------------
help:
	@echo "\n$(CYAN)📘 Available Makefile Commands:$(RESET)"
	@echo "  $(YELLOW)make$(RESET)             - Performs the full clean→generate→compile→run→validate cycle."
	@echo "  $(YELLOW)make compile$(RESET)     - Compiles the C++ source code into the 'phase1' executable."
	@echo "  $(YELLOW)make generate$(RESET)    - Generates all test cases and their expected answers."
	@echo "  $(YELLOW)make run$(RESET)         - Runs the compiled program on all test cases."
	@echo "  $(YELLOW)make validate$(RESET)    - Compares your program's output with the expected answers."
	@echo "  $(YELLOW)make runtests$(RESET)    - Alias for the default 'make' command."
	@echo "  $(YELLOW)make clean$(RESET)       - Deletes all compiled and generated files."
	@echo "  $(YELLOW)make help$(RESET)        - Displays this help message."
	@echo ""

.PHONY: all compile generate run validate runtests clean help
#!/bin/bash

# ===================================================================
# 🧪 Custom Testcase Validator Script
# ===================================================================
# This script allows testers to validate their own testcases by:
# 1. Placing graph.json, queries.json, and expected_output.json in 'tester/' folder
# 2. Running the compiled executable on the testcase
# 3. Comparing the output with expected output using smart_validator.py

# ---------- Color Definitions ----------
GREEN='\033[1;32m'
RED='\033[1;31m'
YELLOW='\033[1;33m'
CYAN='\033[1;36m'
RESET='\033[0m'

# ---------- Configuration ----------
TARGET="./phase1"
TESTER_DIR="tester"
SCRIPTS_DIR="scripts"
VALIDATOR="$SCRIPTS_DIR/smart_validator.py"

# ---------- Required Files ----------
GRAPH_FILE="$TESTER_DIR/graph.json"
QUERIES_FILE="$TESTER_DIR/queries.json"
EXPECTED_OUTPUT="$TESTER_DIR/expected_output.json"
ACTUAL_OUTPUT="$TESTER_DIR/output.json"

# ===================================================================
# Utility Functions
# ===================================================================

print_header() {
    echo -e "\n${CYAN}━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━${RESET}"
    echo -e "${CYAN}🧪 Custom Testcase Validator${RESET}"
    echo -e "${CYAN}━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━${RESET}\n"
}

check_executable() {
    if [ ! -f "$TARGET" ]; then
        echo -e "${RED}❌ ERROR: Executable '$TARGET' not found.${RESET}"
        echo -e "${YELLOW}   Please compile first: ${RESET}make compile${RESET}"
        exit 1
    fi
}

check_input_files() {
    local missing=0
    
    if [ ! -f "$GRAPH_FILE" ]; then
        echo -e "${RED}❌ Missing: $GRAPH_FILE${RESET}"
        missing=1
    fi
    
    if [ ! -f "$QUERIES_FILE" ]; then
        echo -e "${RED}❌ Missing: $QUERIES_FILE${RESET}"
        missing=1
    fi
    
    if [ ! -f "$EXPECTED_OUTPUT" ]; then
        echo -e "${RED}❌ Missing: $EXPECTED_OUTPUT${RESET}"
        missing=1
    fi
    
    if [ $missing -eq 1 ]; then
        echo -e "\n${YELLOW}📁 Required files in 'tester/' folder:${RESET}"
        echo -e "   • graph.json"
        echo -e "   • queries.json"
        echo -e "   • expected_output.json\n"
        exit 1
    fi
}

check_validator() {
    if [ ! -f "$VALIDATOR" ]; then
        echo -e "${RED}❌ ERROR: Validator script '$VALIDATOR' not found.${RESET}"
        exit 1
    fi
}

run_testcase() {
    echo -e "${YELLOW}▶️  Running testcase...${RESET}"
    echo -e "${YELLOW}   Input: $GRAPH_FILE${RESET}"
    echo -e "${YELLOW}   Input: $QUERIES_FILE${RESET}"
    echo -e "${YELLOW}   Output (generated): $ACTUAL_OUTPUT${RESET}"
    
    if ./phase1 "$GRAPH_FILE" "$QUERIES_FILE" "$ACTUAL_OUTPUT" > /dev/null 2>&1; then
        echo -e "${GREEN}✅ Testcase executed successfully.${RESET}"
        return 0
    else
        echo -e "${RED}❌ ERROR: Failed to execute testcase.${RESET}"
        return 1
    fi
}

validate_output() {
    echo -e "${YELLOW}🔍 Validating output...${RESET}"
    echo -e "${YELLOW}   Expected: $EXPECTED_OUTPUT${RESET}"
    echo -e "${YELLOW}   Actual:   $ACTUAL_OUTPUT${RESET}\n"
    
    # Verify expected_output.json exists and is unchanged
    if [ ! -f "$EXPECTED_OUTPUT" ]; then
        echo -e "${RED}❌ ERROR: expected_output.json is missing!${RESET}\n"
        return 1
    fi
    
    # DEBUG: Show Query 15 from both files
    echo -e "${CYAN}[DEBUG] Checking Query 15 path values:${RESET}"
    echo -e "${CYAN}Expected file content:${RESET}"
    grep -A 8 '"id": 15' "$EXPECTED_OUTPUT" | grep -E '"path"|"id"'
    echo -e "${CYAN}Actual file content:${RESET}"
    grep -A 8 '"id": 15' "$ACTUAL_OUTPUT" | grep -E '"path"|"id"'
    echo ""
    
    # Run validator and capture output
    validator_output=$(python3 "$VALIDATOR" "$EXPECTED_OUTPUT" "$ACTUAL_OUTPUT" 2>&1)
    validator_exit_code=$?
    
    if [ $validator_exit_code -eq 0 ]; then
        echo -e "\n${GREEN}━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━${RESET}"
        echo -e "${GREEN}✅ VALIDATION PASSED - Output matches expected result!${RESET}"
        echo -e "${GREEN}━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━${RESET}\n"
        return 0
    else
        echo -e "\n${RED}━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━${RESET}"
        echo -e "${RED}❌ VALIDATION FAILED - Output does not match expected result.${RESET}"
        echo -e "${RED}━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━${RESET}\n"
        echo -e "${RED}Validator Details:${RESET}"
        echo -e "$validator_output\n"
        return 1
    fi
}

cleanup() {
    if [ -f "$ACTUAL_OUTPUT" ]; then
        rm -f "$ACTUAL_OUTPUT"
    fi
}

show_help() {
    echo -e "${CYAN}📘 Usage:${RESET}"
    echo -e "   ./test.sh          - Run validation on tester folder"
    echo -e "   ./test.sh --help   - Show this help message"
    echo -e "   ./test.sh --clean  - Remove generated output.json\n"
    echo -e "${CYAN}📁 Expected folder structure:${RESET}"
    echo -e "   tester/"
    echo -e "   ├── graph.json"
    echo -e "   ├── queries.json"
    echo -e "   └── expected_output.json\n"
}

# ===================================================================
# Main Execution
# ===================================================================

main() {
    # Handle command-line arguments
    case "${1:-}" in
        --help)
            show_help
            exit 0
            ;;
        --clean)
            echo -e "${YELLOW}🧹 Cleaning up generated files...${RESET}"
            cleanup
            echo -e "${GREEN}✅ Cleaned successfully.${RESET}\n"
            exit 0
            ;;
    esac
    
    print_header
    
    # Validation checks
    echo -e "${YELLOW}🔎 Performing pre-flight checks...${RESET}"
    check_executable
    check_input_files
    check_validator
    check_json_validity
    echo -e "${GREEN}✅ All checks passed.${RESET}\n"
        
    # Execute testcase
    if ! run_testcase; then
        cleanup
        exit 1
    fi
    
    # Validate output
    if validate_output; then
        cleanup
        echo -e "${CYAN}📄 Output cleaned up.${RESET}\n"
        exit 0
    else
        echo -e "${YELLOW}📄 Generated output NOT cleaned (for debugging):${RESET}"
        echo -e "   • Expected: $EXPECTED_OUTPUT"
        echo -e "   • Actual:   $ACTUAL_OUTPUT"
        echo -e "\n${YELLOW}Compare them manually:${RESET}"
        echo -e "   diff $EXPECTED_OUTPUT $ACTUAL_OUTPUT\n"
        exit 1
    fi
}

# Run main function
main "$@"
# Graph-Based Routing System - Phase 1

## Prerequisites

You need to download and install:

**1. C++ Compiler (C++17 or later)**
   - macOS: `xcode-select --install`
   - Linux: `sudo apt-get install build-essential`
   - Windows: Download MinGW from [mingw-w64.org](https://www.mingw-w64.org/)

**2. Make**
   - macOS: Included with Xcode Command Line Tools
   - Linux: Included in build-essential
   - Windows: Included with MinGW

**3. Python 3.6+**
   - Download from [python.org](https://www.python.org/downloads/)
   - Or: `brew install python3` (macOS) / `sudo apt-get install python3` (Linux)

---

## How to Run

### Quick Start (Full Pipeline)

```bash
make runtests
```

This will:
1. Generate 50 test cases
2. Compile the program
3. Run all tests
4. Validate results

### Individual Steps

```bash
make generate    # Generate 50 test cases only
make compile     # Compile only
make run         # Run on all tests only
make validate    # Validate results only
make clean       # Clean up all files
```

### Display Help

```bash
make help
```

---

## Project Structure

```
Phase-1/
├── include/              # Header files
│   ├── Graph.hpp
│   ├── pathfinding.hpp
│   ├── check.hpp
│   ├── handle.hpp
│   ├── common.hpp
│   └── nlohmann/json.hpp
├── src/
│   └── phase1.cpp
├── scripts/              # Test generation & validation
│   ├── generate_valid_testcases.py
│   ├── generate_expected_outputs.py
│   └── smart_validator.py
├── testcases/            # Auto-generated test cases
├── outputs/              # Program outputs
├── Makefile
└── README.md
```

---

## Expected Output

After running `make runtests`:

```
🚀 Generating 50 fixed valid test cases...
✅ Test 01: 5 nodes, 7 edges, 20 queries
✅ Test 02: 10 nodes, 15 edges, 20 queries
...
✅ All testcases executed.

🔍 Validating all outputs...
✅ Testcase 01 PASSED
✅ Testcase 02 PASSED
...
📊 VALIDATION SUMMARY: 50 / 50 passed.
🎯 Full test pipeline completed!
```

---

## Troubleshooting

**Compilation error: "Unknown type name 'json'"**
- Check that `nlohmann/json.hpp` exists in `include/`

**Error: "Failed to open graph.json"**
- Run `make generate` to create test cases first

**Slow execution on large tests**
- This is normal for tests with 40,000+ nodes
- Expected runtime: ~2-3 seconds total

---

**Status:** ✅ Phase 1 Complete - All 50/50 Tests Passing
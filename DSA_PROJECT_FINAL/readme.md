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

## Quick Start

### Run Full Pipeline (Recommended)

```bash
make runtests
```

This automatically:
1. ✅ Generates 50 test cases
2. ✅ Compiles the program
3. ✅ Runs all tests
4. ✅ Validates all results

### Expected Output

```
🚀 Generating 50 fixed valid test cases...
✅ Test 01: 5 nodes, 7 edges, 20 queries
✅ Test 02: 10 nodes, 15 edges, 20 queries
...
✅ Build successful. Executable is 'phase1'.
🚀 Running 'phase1' on all valid testcases...
✅ All testcases executed.
🔍 Validating all outputs...
✅ Testcase 01 PASSED
✅ Testcase 02 PASSED
...
📊 VALIDATION SUMMARY: 50 / 50 passed.
🎯 Full test pipeline completed!
```

---

## Individual Commands

```bash
make generate    # Generate 50 test cases only
make compile     # Compile C++ code only
make run         # Run on all tests only
make validate    # Validate results only
make clean       # Delete all generated files
make help        # Display help menu
```

---

## Custom Testcase Validation

### Step 1: Prepare Your Test Files

Create a `tester/` folder in project root:

```bash
mkdir -p tester
```

### Step 2: Add Three Files

Place these files in `tester/` folder:

```
tester/
├── graph.json              (your graph with nodes and edges)
├── queries.json            (your queries/events)
└── expected_output.json    (the correct expected output)
```

### Step 3: Run Validation

```bash
chmod +x test.sh
./test.sh
```

### Example Output

**✅ If Test PASSES:**
```
🧪 Custom Testcase Validator

🔎 Performing pre-flight checks...
✅ All checks passed.

▶️  Running testcase...
✅ Testcase executed successfully.

🔍 Validating output...

✅ VALIDATION PASSED - Output matches expected result!

📄 Output cleaned up.
```

**❌ If Test FAILS:**
```
❌ VALIDATION FAILED - Output does not match expected result.

Validator Details:
At query_id=15.path[0]: Value mismatch - expected '4', got '1'

EXPECTED: {...}
ACTUAL: {...}

📄 Generated output NOT cleaned (for debugging):
   • Expected: tester/expected_output.json
   • Actual:   tester/output.json

Compare them manually:
   diff tester/expected_output.json tester/output.json
```

### More Options

```bash
./test.sh --help    # Show help message
./test.sh --clean   # Remove generated output.json
```

---

## Project Structure

```
Phase-1/
├── include/                           # Header files
│   ├── Graph.hpp
│   ├── pathfinding.hpp
│   ├── check.hpp
│   ├── handle.hpp
│   ├── common.hpp
│   └── nlohmann/json.hpp
├── src/
│   └── phase1.cpp
├── scripts/                           # Test generation & validation
│   ├── generate_valid_testcases.py
│   ├── generate_expected_outputs.py
│   └── smart_validator.py             # STRICT validator
├── testcases/                         # Auto-generated 50 test cases
│   └── valid/
│       ├── testcase_01_graph.json
│       ├── testcase_01_queries.json
│       ├── testcase_01_expected.json
│       └── ...
├── outputs/                           # Program outputs during testing
├── tester/                            # Custom testcase folder
│   ├── graph.json
│   ├── queries.json
│   ├── expected_output.json
│   └── output.json                    # Generated during ./test.sh
├── Makefile
├── test.sh                            # Custom testcase validator
├── phase1                             # Compiled executable
└── README.md
```

---

## How the Validator Works

### smart_validator.py (STRICT MODE)

The validator checks **EVERYTHING** in both JSON files **EXCEPT** `processing_time`:

✅ **Checks:**
- Query IDs
- All paths (for shortest_path queries)
- All distances and times
- All node arrays (for KNN queries)
- All POI types
- All constraints
- Every field and value

✅ **Ignores:**
- `processing_time` field
- JSON formatting/indentation
- Field ordering in objects

✅ **Tolerates:**
- Float precision differences (±1% or ±1e-6)

### Example Validations

**✅ PASS - Same results:**
```json
Expected: {"id": 1, "done": true, "processing_time": 0.001}
Actual:   {"id": 1, "done": true, "processing_time": 0.002}
Result: ✅ PASS (processing_time ignored)
```

**❌ FAIL - Different paths:**
```json
Expected: {"path": [4, 0, 2, 3]}
Actual:   {"path": [1, 0, 2, 3]}
Result: ❌ FAIL (path mismatch detected)
```

**❌ FAIL - Different distances:**
```json
Expected: {"minimum_distance": 1000.0}
Actual:   {"minimum_distance": 2000.0}
Result: ❌ FAIL (distance mismatch detected)
```

---

## Test Case Generation

### What `generate_valid_testcases.py` Creates

- 50 test cases with scaling node counts (5 to 100,000)
- Random graphs with realistic structure
- Mixed query types (remove_edge, modify_edge, shortest_path, knn)
- Reproducible with fixed seed (SEED=42)

### What `generate_expected_outputs.py` Creates

- Correct outputs for all test cases
- Uses Dijkstra for shortest path
- Time-based routing with speed profiles
- KNN with both euclidean and graph-based metrics

---

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Compilation error: "Unknown type name 'json'" | Check `include/nlohmann/json.hpp` exists |
| Error: "Failed to open graph.json" | Run `make generate` first |
| test.sh: "Executable './phase1' not found" | Run `make compile` first |
| Validation FAILED with path mismatch | Check your shortest_path implementation |
| Validation FAILED with distance mismatch | Check your Dijkstra cost calculation |
| Slow execution on large tests | Normal for 40,000+ node graphs (2-3 sec expected) |

---

## Performance Benchmarks

Expected runtime for all 50 tests:

| Test | Nodes | Time |
|------|-------|------|
| 01-10 | 5-100 | ~0.1s |
| 11-20 | 200-3000 | ~0.5s |
| 21-30 | 4000-9000 | ~1.0s |
| 31-40 | 10000-20000 | ~1.5s |
| 41-50 | 21000-100000 | ~2.5s |
| **Total** | **All 50** | **~5-7s** |

---

## Implementation Details

### Query Types

1. **remove_edge**: Remove an edge from the graph
2. **modify_edge**: Modify edge properties (length, speed, etc.)
3. **shortest_path**: Find shortest path (distance or time mode)
4. **knn**: Find k nearest neighbors (euclidean or graph-based)

### Graph State Management

- Edges can be removed and re-added
- Edge modifications are cumulative
- Graph state persists across queries in same testcase

### Shortest Path Modes

- **distance**: Uses edge length
- **time**: Uses speed_profile (96 time slots, 15-min each)

### KNN Metrics

- **euclidean**: Straight-line distance
- **shortest_path**: Graph-based distance

---

## Status

✅ **Phase 1 Complete**
- 50/50 test cases passing
- STRICT validator working correctly
- Custom testcase support enabled
- Full documentation provided

**Next Steps:** Ready for Phase 2 implementation
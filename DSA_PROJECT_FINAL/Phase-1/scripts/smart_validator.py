"""
=====================================================================
            DEFINITIVE SMART VALIDATOR (v3 - Final Corrected)
=====================================================================
This version fixes the TypeError bug by correctly separating the special-case
shortest path logic from the general-purpose recursive comparison function.

- Shortest Path Tie-Breaking: Passes a test if the COST (distance/time)
  is correct, even if the path array itself differs.
- KNN Order Independence: Sorts KNN results before comparison.
- Robust Recursion: Will not crash on non-dictionary types.
"""

import json
import sys

def normalize(result):
    """Remove processing_time and sort lists for consistent comparison."""
    if 'nodes' in result and isinstance(result['nodes'], list):
        result['nodes'].sort()
    return {k: v for k, v in result.items() if k != 'processing_time'}

def compare_floats(f1, f2, tolerance=0.01, abs_tol=1e-6):
    """Compare two floats with a relative and absolute tolerance."""
    if f1 == f2:
        return True
    if abs(f1 - f2) < abs_tol:
        return True
    # Handle division by zero
    if f1 == 0:
        return abs(f2) < abs_tol
    return abs(f1 - f2) / abs(f1) <= tolerance

def _deep_compare_recursive(expected, actual):
    """
    A generic, recursive comparison function for any data structure.
    It does NOT contain any special logic for specific query types.
    Returns a (bool, reason) tuple.
    """
    if type(expected) != type(actual):
        return False, f"Type mismatch: expected {type(expected).__name__}, got {type(actual).__name__}"
    
    if isinstance(expected, dict):
        if expected.keys() != actual.keys():
            missing = sorted(list(set(expected.keys()) - set(actual.keys())))
            extra = sorted(list(set(actual.keys()) - set(expected.keys())))
            return False, f"Key mismatch: missing={missing}, extra={extra}"
        
        for k in sorted(expected.keys()):
            are_equal, reason = _deep_compare_recursive(expected[k], actual[k])
            if not are_equal:
                return False, f"Mismatch in key '{k}': {reason}"
        return True, ""

    elif isinstance(expected, list):
        if len(expected) != len(actual):
            return False, f"List length mismatch: expected {len(expected)}, got {len(actual)}"
        
        for i, (e, a) in enumerate(zip(expected, actual)):
            are_equal, reason = _deep_compare_recursive(e, a)
            if not are_equal:
                return False, f"Mismatch at list index [{i}]: {reason}"
        return True, ""

    elif isinstance(expected, float):
        if not compare_floats(expected, actual):
            return False, f"Float value mismatch: expected {expected}, got {actual}"
        return True, ""
    
    else:
        if expected != actual:
            return False, f"Value mismatch: expected '{expected}', got '{actual}'"
        return True, ""

def run_validation(expected_file, actual_file):
    """
    The main validation orchestrator. It handles the special logic for
    different query types before falling back to the generic comparison.
    """
    try:
        with open(expected_file) as f:
            expected_data = json.load(f)
        with open(actual_file) as f:
            actual_data = json.load(f)
    except Exception as e:
        print(f"CRITICAL ERROR: Could not read or parse JSON file. {e}", file=sys.stderr)
        return False

    exp_results = {r["id"]: normalize(r) for r in expected_data.get("results", [])}
    act_results = {r["id"]: normalize(r) for r in actual_data.get("results", [])}

    if exp_results.keys() != act_results.keys():
        print("FATAL: The set of query IDs in output does not match expected.", file=sys.stderr)
        return False

    all_passed = True
    for qid in sorted(exp_results.keys()):
        expected = exp_results[qid]
        actual = act_results[qid]
        
        is_match = False
        reason = "Unknown comparison failure"

        # --- SPECIAL LOGIC FOR SHORTEST PATH RESULTS ---
        if "path" in expected:
            if expected.get("possible") is False:
                if actual.get("possible") is False:
                    is_match = True # Correctly found no path
                else:
                    reason = "Path possibility mismatch: expected impossible, actual found a path."
            elif actual.get("possible") is False:
                reason = "Path possibility mismatch: expected a path, actual found none."
            else:
                cost_key = "minimum_distance" if "minimum_distance" in expected else "minimum_time"
                if cost_key not in actual:
                    reason = f"Key mismatch: expected cost key '{cost_key}' not found."
                else:
                    if compare_floats(expected[cost_key], actual[cost_key]):
                        is_match = True # Cost is correct, so we PASS.
                    else:
                        # Cost is wrong, let it fall through to the generic diff for a detailed report.
                        is_match, reason = _deep_compare_recursive(expected, actual)
        else:
            # --- FALLBACK TO GENERIC COMPARISON FOR ALL OTHER QUERY TYPES ---
            is_match, reason = _deep_compare_recursive(expected, actual)

        if not is_match:
            all_passed = False
            print(f"\n❌ MISMATCH IN QUERY ID: {qid}", file=sys.stderr)
            print(f"   REASON: {reason}", file=sys.stderr)
            print(f"   EXPECTED: {json.dumps(expected)}", file=sys.stderr)
            print(f"   ACTUAL:   {json.dumps(actual)}", file=sys.stderr)

    return all_passed

def main():
    if len(sys.argv) != 3:
        print("Usage: python smart_validator.py <expected.json> <actual.json>", file=sys.stderr)
        sys.exit(1)
    
    if not run_validation(sys.argv[1], sys.argv[2]):
        # Exit with a failure code if any mismatch was found
        sys.exit(1)

if __name__ == "__main__":
    main()
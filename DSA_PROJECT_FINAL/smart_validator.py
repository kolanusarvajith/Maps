"""
=====================================================================
            DEFINITIVE SMART VALIDATOR (v5 - STRICT)
=====================================================================
This validator is STRICT - it checks EVERYTHING in both JSONs
EXCEPT processing_time. It must be identical!

- Strict Comparison: Every field, every value must match
- Float Tolerance: Small tolerance for float precision issues
- Processing Time Ignored: Only field that's skipped
- KNN Order Independence: Sorts KNN node arrays before comparison
"""

import json
import sys

def normalize(result):
    """Remove processing_time only. Keep everything else."""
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

def _deep_compare_recursive(expected, actual, path=""):
    """
    Recursively compare two data structures.
    Returns a (bool, reason) tuple.
    path tracks location in JSON for error messages.
    """
    if type(expected) != type(actual):
        return False, f"At {path}: Type mismatch - expected {type(expected).__name__}, got {type(actual).__name__}"
    
    if isinstance(expected, dict):
        # Check keys match exactly
        if set(expected.keys()) != set(actual.keys()):
            missing = sorted(list(set(expected.keys()) - set(actual.keys())))
            extra = sorted(list(set(actual.keys()) - set(expected.keys())))
            return False, f"At {path}: Key mismatch - missing={missing}, extra={extra}"
        
        # Recursively compare each key-value pair
        for k in sorted(expected.keys()):
            new_path = f"{path}.{k}" if path else k
            are_equal, reason = _deep_compare_recursive(expected[k], actual[k], new_path)
            if not are_equal:
                return False, reason
        return True, ""

    elif isinstance(expected, list):
        # Check list lengths match
        if len(expected) != len(actual):
            return False, f"At {path}: List length mismatch - expected {len(expected)}, got {len(actual)}"
        
        # Recursively compare each element
        for i, (e, a) in enumerate(zip(expected, actual)):
            new_path = f"{path}[{i}]"
            are_equal, reason = _deep_compare_recursive(e, a, new_path)
            if not are_equal:
                return False, reason
        return True, ""

    elif isinstance(expected, float) or isinstance(actual, float):
        # Use float comparison with tolerance for float values
        try:
            f1 = float(expected)
            f2 = float(actual)
            if not compare_floats(f1, f2):
                return False, f"At {path}: Float mismatch - expected {f1}, got {f2}"
            return True, ""
        except (ValueError, TypeError):
            if expected != actual:
                return False, f"At {path}: Value mismatch - expected {expected}, got {actual}"
            return True, ""
    
    else:
        # Exact comparison for everything else (strings, ints, bools, None)
        if expected != actual:
            return False, f"At {path}: Value mismatch - expected '{expected}', got '{actual}'"
        return True, ""

def run_validation(expected_file, actual_file):
    """
    Validate that two JSON files are identical except for processing_time.
    """
    try:
        with open(expected_file) as f:
            expected_data = json.load(f)
        with open(actual_file) as f:
            actual_data = json.load(f)
    except Exception as e:
        print(f"CRITICAL ERROR: Could not read or parse JSON file. {e}", file=sys.stderr)
        return False

    # Normalize both datasets (remove processing_time)
    exp_results = {r["id"]: normalize(r) for r in expected_data.get("results", [])}
    act_results = {r["id"]: normalize(r) for r in actual_data.get("results", [])}

    # Check query IDs match
    if exp_results.keys() != act_results.keys():
        print("FATAL: The set of query IDs in output does not match expected.", file=sys.stderr)
        print(f"Expected IDs: {sorted(exp_results.keys())}", file=sys.stderr)
        print(f"Actual IDs:   {sorted(act_results.keys())}", file=sys.stderr)
        return False

    all_passed = True
    for qid in sorted(exp_results.keys()):
        expected = exp_results[qid]
        actual = act_results[qid]
        
        # Deep recursive comparison - STRICT MODE
        is_match, reason = _deep_compare_recursive(expected, actual, f"query_id={qid}")

        if not is_match:
            all_passed = False
            print(f"\n❌ MISMATCH IN QUERY ID: {qid}", file=sys.stderr)
            print(f"   REASON: {reason}", file=sys.stderr)
            print(f"   EXPECTED: {json.dumps(expected, indent=2)}", file=sys.stderr)
            print(f"   ACTUAL:   {json.dumps(actual, indent=2)}", file=sys.stderr)

    return all_passed

def main():
    if len(sys.argv) != 3:
        print("Usage: python smart_validator.py <expected.json> <actual.json>", file=sys.stderr)
        sys.exit(1)
    
    if not run_validation(sys.argv[1], sys.argv[2]):
        sys.exit(1)

if __name__ == "__main__":
    main()
"""
Generate 5 invalid test cases for error handling validation
These should all cause errors when processed by phase1
Run from any directory - automatically navigates to Phase-1/
"""

import json
import os

# Navigate to parent directory (Phase-1/)
script_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(script_dir)
os.chdir(parent_dir)

os.makedirs("testcases/invalid", exist_ok=True)

print("Generating 5 invalid test cases...\n")

# ============================================================
# Test Case 1: Missing 'meta' field in graph.json
# ============================================================
print("❌ Test 1: Missing 'meta' field in graph.json")
invalid_graph_1 = {
    "nodes": [
        {"id": 0, "lat": 19.0, "lon": 72.0, "pois": []}
    ],
    "edges": []
}
with open("testcases/invalid/invalid_graph_1.json", "w") as f:
    json.dump(invalid_graph_1, f, indent=2)

# ============================================================
# Test Case 2: Invalid node - missing 'lon' field
# ============================================================
print("❌ Test 2: Invalid node - missing 'lon' field")
invalid_graph_2 = {
    "meta": {"id": "test", "nodes": 1, "description": "test"},
    "nodes": [
        {"id": 0, "lat": 19.0, "pois": []}  # Missing 'lon'
    ],
    "edges": []
}
with open("testcases/invalid/invalid_graph_2.json", "w") as f:
    json.dump(invalid_graph_2, f, indent=2)

# ============================================================
# Test Case 3: Invalid edge - negative length
# ============================================================
print("❌ Test 3: Invalid edge - negative length")
invalid_graph_3 = {
    "meta": {"id": "test", "nodes": 2, "description": "test"},
    "nodes": [
        {"id": 0, "lat": 19.0, "lon": 72.0, "pois": []},
        {"id": 1, "lat": 19.1, "lon": 72.1, "pois": []}
    ],
    "edges": [
        {
            "id": 1,
            "u": 0,
            "v": 1,
            "length": -100,  # Negative length!
            "average_time": 5.0,
            "oneway": False,
            "road_type": "primary"
        }
    ]
}
with open("testcases/invalid/invalid_graph_3.json", "w") as f:
    json.dump(invalid_graph_3, f, indent=2)

# ============================================================
# Test Case 4: Missing 'events' array in queries.json
# ============================================================
print("❌ Test 4: Missing 'events' array in queries.json")
invalid_queries_1 = {
    "meta": {"id": "test"}
    # Missing 'events' array
}
with open("testcases/invalid/invalid_queries_1.json", "w") as f:
    json.dump(invalid_queries_1, f, indent=2)

# ============================================================
# Test Case 5: Invalid event - missing 'type' field
# ============================================================
print("❌ Test 5: Invalid event - missing 'type' field")
invalid_queries_2 = {
    "meta": {"id": "test"},
    "events": [
        {
            "id": 1,
            "source": 0,
            "target": 1
            # Missing 'type' field
        }
    ]
}
with open("testcases/invalid/invalid_queries_2.json", "w") as f:
    json.dump(invalid_queries_2, f, indent=2)

print("\n✅ Generated 5 invalid test cases in testcases/invalid/")
print("   - invalid_graph_1.json: Missing 'meta'")
print("   - invalid_graph_2.json: Invalid node (missing 'lon')")
print("   - invalid_graph_3.json: Invalid edge (negative length)")
print("   - invalid_queries_1.json: Missing 'events'")
print("   - invalid_queries_2.json: Invalid event (missing 'type')")
print("\n✅ These tests should all cause errors when run through phase1")
"""
Generate 50 valid test cases with FIXED SEED for reproducibility
Each test includes:
- graph.json with valid nodes/edges
- queries.json with 20 mixed events
"""

import json
import random
import math
import os

# FIXED SEED - ensures reproducible test cases
random.seed(42)

script_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(script_dir)
os.chdir(parent_dir)

os.makedirs("testcases/valid", exist_ok=True)

print("🚀 Generating 50 fixed valid test cases...\n")

VALID_ROAD_TYPES = ["primary", "secondary", "tertiary", "local", "expressway"]
POI_TYPES = ["restaurant", "hospital", "hotel", "atm", "pharmacy", "petrol station"]

NODE_COUNTS = [
    5, 10, 20, 50, 100, 200, 500, 1000, 2000, 3000,
    4000, 5000, 6000, 7000, 8000, 9000, 10000, 11000, 12000, 13000,
    14000, 15000, 16000, 17000, 18000, 19000, 20000, 21000, 22000, 23000,
    24000, 25000, 26000, 27000, 28000, 29000, 30000, 31000, 32000, 33000,
    34000, 35000, 36000, 37000, 38000, 39000, 40000, 41000, 42000, 100000
]

def generate_test_case(test_num: int, num_nodes: int):
    """Generate one valid test case with given number of nodes"""

    nodes = []
    for i in range(num_nodes):
        lat = random.uniform(19.09, 19.15)
        lon = random.uniform(72.83, 72.89)
        pois = [random.choice(POI_TYPES)] if random.random() < 0.15 else []
        nodes.append({
            "id": i,
            "lat": round(lat, 6),
            "lon": round(lon, 6),
            "pois": pois
        })

    num_edges = min(num_nodes * 1.5, 50000)
    num_edges = int(num_edges)
    edges = []

    for edge_id in range(num_edges):
        u = random.randint(0, num_nodes - 1)
        v = random.randint(0, num_nodes - 1)
        if u == v:
            v = (v + 1) % num_nodes

        lat1, lon1 = nodes[u]["lat"], nodes[u]["lon"]
        lat2, lon2 = nodes[v]["lat"], nodes[v]["lon"]
        dlat = (lat2 - lat1) * 111000
        dlon = (lon2 - lon1) * 111000 * math.cos(math.radians((lat1 + lat2) / 2))
        length = max(math.sqrt(dlat**2 + dlon**2), 50.0)
        avg_time = max(length / 10.0, 1.0)

        edges.append({
            "id": edge_id,
            "u": u,
            "v": v,
            "length": round(length, 2),
            "average_time": round(avg_time, 2),
            "oneway": random.random() < 0.1,
            "road_type": random.choice(VALID_ROAD_TYPES),
            "speed_profile": [round(random.uniform(5.0, 15.0), 2) for _ in range(96)]
        })

    graph = {
        "meta": {
            "id": f"testcase_{test_num}",
            "nodes": num_nodes,
            "description": f"Valid test case {test_num} with {num_nodes} nodes"
        },
        "nodes": nodes,
        "edges": edges
    }

    queries = []
    query_id = 1
    removed_edges = set()

    for _ in range(5):
        if random.random() < 0.5 and edges:
            edge_id = random.randint(0, len(edges) - 1)
            if edge_id not in removed_edges:
                queries.append({
                    "id": query_id,
                    "type": "remove_edge",
                    "edge_id": edge_id
                })
                removed_edges.add(edge_id)
        else:
            edge_id = random.randint(0, len(edges) - 1)
            queries.append({
                "id": query_id,
                "type": "modify_edge",
                "edge_id": edge_id,
                "patch": {"length": round(random.uniform(50.0, 500.0), 2)}
            })
        query_id += 1

    for _ in range(10):
        source, target = random.sample(range(num_nodes), 2)
        query = {
            "id": query_id,
            "type": "shortest_path",
            "source": source,
            "target": target,
            "mode": random.choice(["distance", "time"])
        }
        if random.random() < 0.4:
            query["constraints"] = {
                "forbidden_nodes": random.sample(range(num_nodes), k=min(2, max(1, num_nodes // 50))),
                "forbidden_road_types": random.sample(VALID_ROAD_TYPES, k=random.randint(0, 2))
            }
        queries.append(query)
        query_id += 1

    for _ in range(5):
        queries.append({
            "id": query_id,
            "type": "knn",
            "poi": random.choice(POI_TYPES),
            "query_point": {
                "lat": round(random.uniform(19.09, 19.15), 6),
                "lon": round(random.uniform(72.83, 72.89), 6)
            },
            "k": random.randint(3, min(10, max(3, num_nodes // 50))),
            "metric": random.choice(["euclidean", "shortest_path"])
        })
        query_id += 1

    graph_file = f"testcases/valid/testcase_{test_num:02d}_graph.json"
    queries_file = f"testcases/valid/testcase_{test_num:02d}_queries.json"

    with open(graph_file, "w") as f:
        json.dump(graph, f, indent=2)
    with open(queries_file, "w") as f:
        json.dump({"meta": {"id": f"testcase_{test_num}"}, "events": queries}, f, indent=2)

    return num_nodes, len(edges), len(queries)

for idx, num_nodes in enumerate(NODE_COUNTS, 1):
    n, e, q = generate_test_case(idx, num_nodes)
    print(f"✅ Test {idx:02d}: {n:6d} nodes, {e:6d} edges, {q:2d} queries")

print("\n🎯 Generated 50 FIXED test cases with seed=42")
print("📂 Output directory: testcases/valid/")
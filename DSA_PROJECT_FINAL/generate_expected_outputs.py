"""
Generate expected outputs with FIXED SEED matching the test cases
"""

import json
import os
from collections import defaultdict
from heapq import heappush, heappop
import math
import gc
import random

# FIXED SEED - must match generate_valid_testcases.py
random.seed(42)

script_dir = os.path.dirname(os.path.abspath(__file__))
parent_dir = os.path.dirname(script_dir)
os.chdir(parent_dir)

os.makedirs("testcases/valid", exist_ok=True)

def find_nearest_node(nodes, lat, lon):
    """Finds the graph node ID closest to a given lat/lon coordinate."""
    best_dist_sq = float('inf')
    nearest_node_id = -1
    for node in nodes:
        dx = node["lon"] - lon
        dy = node["lat"] - lat
        dist_sq = dx**2 + dy**2
        if dist_sq < best_dist_sq:
            best_dist_sq = dist_sq
            nearest_node_id = node["id"]
    return nearest_node_id

def dijkstra(
    graph_data, source, target,
    mode="distance",
    forbidden_nodes=None,
    forbidden_road_types=None,
    removed_edges=None
):
    """Dijkstra implementation."""
    forbidden_nodes = forbidden_nodes or set()
    forbidden_road_types = forbidden_road_types or set()
    removed_edges = removed_edges or set()

    node_map = {n["id"]: n for n in graph_data["nodes"]}
    edge_map = {e["id"]: e for e in graph_data["edges"]}

    if source not in node_map or target not in node_map:
        return None, None

    adj = defaultdict(list)
    for edge_id, edge in edge_map.items():
        adj[edge["u"]].append(edge_id)
        if not edge.get("oneway", False):
            adj[edge["v"]].append(edge_id)

    dist = {nid: float('inf') for nid in node_map}
    dist[source] = 0
    parent = {}
    pq = [(0, source)]

    while pq:
        d, u = heappop(pq)

        if d > dist[u]:
            continue
        if u == target:
            path = [target]
            curr = target
            while curr in parent:
                curr = parent[curr]
                path.append(curr)
            return dist[target], list(reversed(path))

        if u in forbidden_nodes:
            continue

        for edge_id in adj[u]:
            if edge_id in removed_edges:
                continue
            
            edge = edge_map[edge_id]
            
            if u == edge["u"]:
                v = edge["v"]
            elif not edge.get("oneway", False) and u == edge["v"]:
                v = edge["u"]
            else:
                continue

            if v in forbidden_nodes or edge["road_type"] in forbidden_road_types:
                continue
            
            edge_cost = 0.0
            if mode == "distance":
                edge_cost = edge["length"]
            else:
                start_time_at_u = dist[u]
                time_to_traverse = 0.0
                distance_remaining = edge["length"]
                current_time = start_time_at_u

                if not edge.get("speed_profile") or len(edge["speed_profile"]) != 96:
                    time_to_traverse = float('inf')
                else:
                    time_to_traverse = 0.0
                    while distance_remaining > 1e-9:
                        time_slot_idx = int(current_time / 900) % 96
                        speed_mps = edge["speed_profile"][time_slot_idx]
                        
                        if speed_mps <= 0:
                            time_to_traverse = float('inf')
                            break

                        time_in_slot = 900.0 - (current_time % 900.0)
                        dist_in_slot = speed_mps * time_in_slot

                        if dist_in_slot >= distance_remaining:
                            time_to_traverse += distance_remaining / speed_mps
                            distance_remaining = 0
                        else:
                            time_to_traverse += time_in_slot
                            distance_remaining -= dist_in_slot
                            current_time += time_in_slot
                edge_cost = time_to_traverse

            new_dist = dist[u] + edge_cost
            if new_dist < dist[v]:
                dist[v] = new_dist
                parent[v] = u
                heappush(pq, (new_dist, v))

    return None, None

def find_knn(graph_data, query_lat, query_lon, poi_type, k, metric, removed_edges):
    """Find k nearest neighbors."""
    
    if metric == "euclidean":
        candidates = []
        for node in graph_data["nodes"]:
            if poi_type in node["pois"]:
                d_lat = node["lat"] - query_lat
                d_lon = node["lon"] - query_lon
                dist_sq = d_lat**2 + d_lon**2
                candidates.append((dist_sq, node["id"]))
        
        candidates.sort()
        return [nid for _, nid in candidates[:k]]

    elif metric == "shortest_path":
        source_node_id = find_nearest_node(graph_data["nodes"], query_lat, query_lon)
        if source_node_id == -1:
            return []

        dist = {n["id"]: float('inf') for n in graph_data["nodes"]}
        dist[source_node_id] = 0
        pq = [(0, source_node_id)]
        
        adj = defaultdict(list)
        edge_map = {e["id"]: e for e in graph_data["edges"]}
        for edge_id, edge in edge_map.items():
            adj[edge["u"]].append(edge_id)
            if not edge.get("oneway", False):
                adj[edge["v"]].append(edge_id)

        while pq:
            d, u = heappop(pq)
            if d > dist[u]:
                continue
            
            for edge_id in adj[u]:
                if edge_id in removed_edges:
                    continue
                edge = edge_map[edge_id]
                
                v = edge["v"] if u == edge["u"] else edge["u"]
                if u == edge["v"] and edge.get("oneway", False):
                    continue
                
                new_dist = d + edge["length"]
                if new_dist < dist[v]:
                    dist[v] = new_dist
                    heappush(pq, (new_dist, v))
        
        poi_nodes = []
        for node in graph_data["nodes"]:
            if poi_type in node["pois"] and dist[node["id"]] != float('inf'):
                poi_nodes.append((dist[node["id"]], node["id"]))
        
        poi_nodes.sort()
        return [nid for _, nid in poi_nodes[:k]]
    
    return []

print("🚀 Generating expected outputs with FIXED SEED...\n")

test_count = 0
for test_num in range(1, 51):
    graph_file = f"testcases/valid/testcase_{test_num:02d}_graph.json"
    queries_file = f"testcases/valid/testcase_{test_num:02d}_queries.json"
    output_file = f"testcases/valid/testcase_{test_num:02d}_expected.json"

    if not os.path.exists(graph_file) or not os.path.exists(queries_file):
        continue

    with open(graph_file) as f:
        graph_data = json.load(f)
    with open(queries_file) as f:
        queries_data = json.load(f)

    results = []
    current_edges = {e['id']: e.copy() for e in graph_data['edges']}
    removed_edges = set()

    for query in queries_data["events"]:
        qid = query["id"]
        qtype = query["type"]
        current_graph = {'nodes': graph_data['nodes'], 'edges': list(current_edges.values())}

        if qtype == "remove_edge":
            eid = query["edge_id"]
            if eid in current_edges and eid not in removed_edges:
                removed_edges.add(eid)
                results.append({"id": qid, "done": True})
            else:
                results.append({"id": qid, "done": False})

        elif qtype == "modify_edge":
            eid = query["edge_id"]
            patch = query.get("patch", {})
            if eid in current_edges and patch:
                if eid in removed_edges:
                    removed_edges.discard(eid)
                
                current_edges[eid].update(patch)
                results.append({"id": qid, "done": True})
            else:
                results.append({"id": qid, "done": False})

        elif qtype == "knn":
            nodes = find_knn(current_graph, query["query_point"]["lat"], query["query_point"]["lon"],
                             query["poi"], query["k"], query["metric"], removed_edges)
            results.append({"id": qid, "nodes": nodes})

        elif qtype == "shortest_path":
            source = query["source"]
            target = query["target"]
            mode = query["mode"]
            forbidden_nodes = set()
            forbidden_road_types = set()
            
            if "constraints" in query:
                cons = query["constraints"]
                if "forbidden_nodes" in cons:
                    forbidden_nodes = set(cons["forbidden_nodes"])
                if "forbidden_road_types" in cons:
                    forbidden_road_types = set(cons["forbidden_road_types"])
            
            cost, path = dijkstra(current_graph, source, target, mode, forbidden_nodes, forbidden_road_types, removed_edges)
            
            result = {"id": qid, "possible": path is not None}
            if path is not None:
                result["path"] = path
                result[mode == "distance" and "minimum_distance" or "minimum_time"] = cost
            results.append(result)

    output = {"meta": queries_data["meta"], "results": results}
    with open(output_file, "w") as f:
        json.dump(output, f, indent=2)

    test_count += 1
    print(f"✅ Test {test_num:02d}: Generated expected output")
    
    if test_num % 10 == 0:
        gc.collect()

print(f"\n🎯 Generated {test_count} expected outputs with FIXED SEED!")
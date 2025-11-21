#pragma once

#include "common.hpp"
#include "Graph.hpp"

inline double haversine_distance(const Node& a, const Node& b) {
    double lat1 = deg_to_rad(a.lat);
    double lon1 = deg_to_rad(a.lon);
    double lat2 = deg_to_rad(b.lat);
    double lon2 = deg_to_rad(b.lon);

    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;

    double h = std::pow(std::sin(dlat / 2), 2) +
               std::cos(lat1) * std::cos(lat2) *
               std::pow(std::sin(dlon / 2), 2);

    return 2 * EARTH_RADIUS * std::asin(std::sqrt(h));
}

inline double heuristic(const Node& a, const Node& b) {
    return haversine_distance(a, b);
}

inline int find_nearest_node(const Graph& graph, double lat, double lon) {
    int nearest = -1;
    double best_dist_sq = std::numeric_limits<double>::infinity();

    for (const auto& [id, node] : graph.nodes) {
        double dx = node.lon - lon;
        double dy = node.lat - lat;
        double d_sq = dx * dx + dy * dy;
        if (d_sq < best_dist_sq) {
            best_dist_sq = d_sq;
            nearest = id;
        }
    }
    return nearest;
}


inline std::pair<bool, json> shortest_path(
    Graph& graph,
    int source,
    int target,
    const std::string& mode,
    const std::unordered_set<int>& forbidden_nodes,
    const std::unordered_set<std::string>& forbidden_road_types
) {
    if (!graph.nodes.count(source) || !graph.nodes.count(target)) {
        return {false, {}};
    }

    struct State {
        int node;
        double cost;
        double est_total;
        bool operator>(const State& other) const { return est_total > other.est_total; }
    };

    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    std::unordered_map<int, double> g_cost;
    std::unordered_map<int, int> parent;
    
    for (auto const& [id, node] : graph.nodes) {
        g_cost[id] = std::numeric_limits<double>::infinity();
    }

    g_cost[source] = 0.0;
    
    double h_source = 0.0;
    if (mode == "distance") {
        h_source = heuristic(graph.nodes.at(source), graph.nodes.at(target));
    }
    pq.push({source, 0.0, h_source});

    while (!pq.empty()) {
        auto [u, cost_to_u, est_total] = pq.top();
        pq.pop();

        if (cost_to_u > g_cost.at(u)) {
            continue;
        }

        if (u == target) {
            std::vector<int> path;
            for (int curr = target; curr != source; curr = parent.at(curr)) {
                path.push_back(curr);
            }
            path.push_back(source);
            std::reverse(path.begin(), path.end());
            json result;
            result["path"] = path;
            result[mode == "distance" ? "minimum_distance" : "minimum_time"] = g_cost.at(target);
            return {true, result};
        }
        
        if (forbidden_nodes.count(u)) {
            continue;
        }

        auto it = graph.adjList.find(u);
        if (it == graph.adjList.end()) {
            continue;
        }

        for (auto const& edge : it->second) {
            if (graph.removedEdges.count(edge->id) || forbidden_road_types.count(edge->road_type)) {
                continue;
            }

            int v = -1;
            if (edge->u == u) { 
                v = edge->v;
            } else if (edge->v == u && !edge->oneway) { 
                v = edge->u;
            } else {
                continue;
            }
            
            if (!graph.nodes.count(v) || forbidden_nodes.count(v)) {
                continue;
            }

            double edge_cost;
            if (mode == "distance") {
                edge_cost = edge->length;
            } else { 
                double start_time_at_u = g_cost.at(u); 
                double time_to_traverse = 0.0;
                double distance_remaining = edge->length;
                double current_time_on_journey = start_time_at_u;
                
                if (edge->speed_profile.empty() || edge->speed_profile.size() != 96) {
                    edge_cost = std::numeric_limits<double>::infinity();
                } else {
                    while (distance_remaining > 1e-9) {
                        int slot_idx = static_cast<int>(current_time_on_journey / 900) % 96;
                        double speed = edge->speed_profile[slot_idx];
                        if (speed <= 0) { 
                            time_to_traverse = std::numeric_limits<double>::infinity(); 
                            break; 
                        }
                        double time_in_slot = 900.0 - fmod(current_time_on_journey, 900.0);
                        double dist_in_slot = speed * time_in_slot;
                        if (dist_in_slot >= distance_remaining) {
                            time_to_traverse += distance_remaining / speed;
                            distance_remaining = 0.0;
                        } else {
                            time_to_traverse += time_in_slot;
                            distance_remaining -= dist_in_slot;
                            current_time_on_journey += time_in_slot;
                        }
                    }
                    edge_cost = time_to_traverse;
                }
            }

            if (g_cost.at(u) + edge_cost < g_cost.at(v)) {
                g_cost[v] = g_cost.at(u) + edge_cost;
                parent[v] = u;
                
                double h = 0.0;
                if (mode == "distance") {
                    h = heuristic(graph.nodes.at(v), graph.nodes.at(target));
                }
                
                pq.push({v, g_cost.at(v), g_cost.at(v) + h});
            }
        }
    }
    return {false, {}};
}


inline std::vector<int> knn_euclidean(const Graph& graph, double lat, double lon, const std::string& poi, int k) {
    std::priority_queue<std::pair<double, int>> pq;
    for (auto const& [id, node] : graph.nodes) {
        if (std::find(node.pois.begin(), node.pois.end(), poi) != node.pois.end()) {
            double dx = node.lon - lon;
            double dy = node.lat - lat;
            pq.push({dx * dx + dy * dy, id});
            if (pq.size() > (size_t)k) {
                pq.pop();
            }
        }
    }
    std::vector<int> res;
    while(!pq.empty()) {
        res.push_back(pq.top().second);
        pq.pop();
    }
    std::reverse(res.begin(), res.end());
    return res;
}

inline std::vector<int> knn_shortest_path(const Graph& graph, int src_id, const std::string& poi, int k) {
    if (!graph.nodes.count(src_id)) return {};

    std::unordered_map<int, double> dist;
    for (auto const& [id, node] : graph.nodes) dist[id] = std::numeric_limits<double>::infinity();
    
    using PDI = std::pair<double, int>;
    std::priority_queue<PDI, std::vector<PDI>, std::greater<PDI>> pq;
    dist[src_id] = 0.0;
    pq.push({0.0, src_id});
    
    std::priority_queue<std::pair<double, int>> pois;
    double max_dist = std::numeric_limits<double>::infinity();

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist.at(u)) continue;
        if (!pois.empty() && d > max_dist) break;
        
        if (std::find(graph.nodes.at(u).pois.begin(), graph.nodes.at(u).pois.end(), poi) != graph.nodes.at(u).pois.end()) {
            pois.push({d, u});
            if (pois.size() > (size_t)k) {
                pois.pop();
            }
            if (pois.size() == (size_t)k) {
                max_dist = pois.top().first;
            }
        }
        
        auto it = graph.adjList.find(u);
        if (it != graph.adjList.end()) {
            for (const auto& edge : it->second) {
                if (graph.removedEdges.count(edge->id)) continue;
                
                int v = -1;
                if (edge->u == u) {
                    v = edge->v;
                } else if (edge->v == u && !edge->oneway) {
                    v = edge->u;
                } else {
                    continue;
                }

                if (dist.at(u) + edge->length < dist.at(v)) {
                    dist[v] = dist.at(u) + edge->length;
                    pq.push({dist.at(v), v});
                }
            }
        }
    }
    
    std::vector<int> res;
    while(!pois.empty()) {
        res.push_back(pois.top().second);
        pois.pop();
    }
    std::reverse(res.begin(), res.end());
    return res;
}
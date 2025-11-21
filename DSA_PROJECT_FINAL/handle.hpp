#pragma once

#include "common.hpp"
#include "pathfinding.hpp"

json process_query(const json& query, Graph& graph) {
    std::string type = query["type"];

    if (type == "remove_edge") {
        int edge_id = query["edge_id"];
        bool ok = graph.removeEdge(edge_id);
        return {{"id", query["id"]}, {"done", ok}};
    }

    else if (type == "modify_edge") {
        int edge_id = query["edge_id"];
        bool ok = graph.modifyEdge(edge_id, query["patch"]);
        return {{"id", query["id"]}, {"done", ok}};
    }

    else if (type == "shortest_path") {
        int source = query["source"];
        int target = query["target"];
        std::string mode = query["mode"];

        std::unordered_set<int> forbidden_nodes;
        std::unordered_set<std::string> forbidden_road_types;

        if (query.contains("constraints")) {
            auto cons = query["constraints"];
            if (cons.contains("forbidden_nodes"))
                for (auto& n : cons["forbidden_nodes"])
                    forbidden_nodes.insert(n.get<int>());
            if (cons.contains("forbidden_road_types"))
                for (auto& r : cons["forbidden_road_types"])
                    forbidden_road_types.insert(r.get<std::string>());
        }

        auto [found, result] =
            shortest_path(graph, source, target, mode, forbidden_nodes, forbidden_road_types);

        json out;
        out["id"] = query["id"];
        out["possible"] = found;
        if (found) out.update(result);
        return out;
    }
    else if (type == "knn") {
        int id = query["id"].get<int>();
        std::string poi = query["poi"];
        int k = query["k"];
        double lat = query["query_point"]["lat"];
        double lon = query["query_point"]["lon"];
        std::string metric = query["metric"];
        std::transform(metric.begin(), metric.end(), metric.begin(), ::tolower);

        json out;
        out["id"] = id;

        if (metric == "shortest_path") {
            int nearest_node = find_nearest_node(graph, lat, lon);
            if (nearest_node == -1)
                out["nodes"] = json::array();
            else
                out["nodes"] = knn_shortest_path(graph, nearest_node, poi, k);
        }
        else if (metric == "euclidean") {
            out["nodes"] = knn_euclidean(graph, lat, lon, poi, k);
        }
        else {
            out["error"] = "Invalid metric";
        }

        return out;
    }

    return {{"error", "unknown query type"}};
}

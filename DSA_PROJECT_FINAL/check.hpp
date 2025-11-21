#pragma once

#include "common.hpp"

bool check_graph(json& graphJson) {

    if (!graphJson.contains("meta") || !graphJson.contains("nodes") || !graphJson.contains("edges") || graphJson.size() != 3) {
        std::cerr << "graph.json must contain exactly three keys: 'meta', 'nodes', and 'edges'.\n";
        return false;
    }


    auto meta = graphJson["meta"];
    if (!meta.contains("id") || !meta.contains("nodes") || !meta.contains("description") || meta.size() != 3 || !meta.is_object()) {
        std::cerr << "Invalid or missing fields in 'meta' section of graph.json.\n";
        return false;
    }
    if (!meta["id"].is_string()) {
        std::cerr << "'meta.id' must be a string.\n";
        return false;
    }
    if (!meta["nodes"].is_number_integer()) {
        std::cerr << "'meta.nodes' must be an integer.\n";
        return false;
    }
    if (!meta["description"].is_string()) {
        std::cerr << "'meta.description' must be a string.\n";
        return false;
    }


    auto nodes = graphJson["nodes"];
    if (!nodes.is_array()) {
        std::cerr << "'nodes' must be an array.\n";
        return false;
    }
    for (auto& node : nodes) {
        if (!node.contains("id") || !node.contains("lat") || !node.contains("lon") || !node.contains("pois") ||
            node.size() != 4 || !node.is_object()) {
            std::cerr << "Each node must contain exactly four fields: 'id', 'lat', 'lon', and 'pois'.\n";
            return false;
        }
        if (!node["id"].is_number_integer()) {
            std::cerr << "Node 'id' must be an integer.\n";
            return false;
        }
        if (!node["lat"].is_number()) {
            std::cerr << "Node 'lat' must be a numeric value.\n";
            return false;
        }
        if (!node["lon"].is_number()) {
            std::cerr << "Node 'lon' must be a numeric value.\n";
            return false;
        }
        if (!node["pois"].is_array()) {
            std::cerr << "Node 'pois' must be an array of strings.\n";
            return false;
        }
        for (auto s : node["pois"]) {
            if (!s.is_string()) {
                std::cerr << "All values inside 'pois' must be strings.\n";
                return false;
            }
        }
    }


    auto edges = graphJson["edges"];
    if (!edges.is_array()) {
        std::cerr << "'edges' must be an array.\n";
        return false;
    }
    for (auto& edge : edges) {
        if (!edge.contains("id") || !edge.contains("u") || !edge.contains("v") || !edge.contains("length") ||
            !edge.contains("average_time") || !edge.contains("oneway") || !edge.contains("road_type") ||
            !edge.is_object()) {
            std::cerr << "Each edge must contain: 'id', 'u', 'v', 'length', 'average_time', 'oneway', and 'road_type'. Optional: 'speed_profile'.\n";
            return false;
        }
        if (!edge["id"].is_number_integer()) {
            std::cerr << "Edge 'id' must be an integer.\n";
            return false;
        }
        if (!edge["u"].is_number_integer() || !edge["v"].is_number_integer()) {
            std::cerr << "Edge 'u' and 'v' must be integers.\n";
            return false;
        }
        if (!edge["length"].is_number() || edge["length"].get<double>() <= 0) {
            std::cerr << "Edge 'length' must be a positive number.\n";
            return false;
        }
        if (!edge["average_time"].is_number() || edge["average_time"].get<double>() <= 0) {
            std::cerr << "Edge 'average_time' must be a positive number.\n";
            return false;
        }
        if (!edge["oneway"].is_boolean()) {
            std::cerr << "Edge 'oneway' must be a boolean.\n";
            return false;
        }
        if (!edge["road_type"].is_string()) {
            std::cerr << "Edge 'road_type' must be a string.\n";
            return false;
        }
        if (edge.contains("speed_profile")) {
            if (!edge["speed_profile"].is_array() || edge["speed_profile"].size() != 96) {
                std::cerr << "'speed_profile' must be an array of exactly 96 positive numeric values.\n";
                return false;
            }
            for (auto val : edge["speed_profile"]) {
                if (!val.is_number() || val.get<double>() <= 0) {
                    std::cerr << "All 'speed_profile' entries must be positive numbers.\n";
                    return false;
                }
            }
        }
    }
    return true;
}


bool check_queries(json& queriesJson) {

    if (!queriesJson.contains("meta") || !queriesJson.contains("events") || queriesJson.size() != 2) {
        std::cerr << "queries.json must contain exactly two keys: 'meta' and 'events'.\n";
        return false;
    }


    auto meta = queriesJson["meta"];
    if (!meta.contains("id") || !meta["id"].is_string() || meta.size() != 1 || !meta.is_object()) {
        std::cerr << "'meta' section must contain only a string field 'id'.\n";
        return false;
    }


    auto events = queriesJson["events"];
    if (!events.is_array()) {
        std::cerr << "'events' must be an array.\n";
        return false;
    }

    for (auto& event : events) {
        if (!event.contains("type") || !event["type"].is_string() || !event.is_object()) {
            std::cerr << "Each event must include a string field 'type'.\n";
            return false;
        }

        std::string type = event["type"];

        if (type == "remove_edge") {
            if (!event.contains("id") || !event["id"].is_number_integer()) {
                std::cerr << "'remove_edge' must contain integer field 'id'.\n";
                return false;
            }
            if (!event.contains("edge_id") || !event["edge_id"].is_number_integer()) {
                std::cerr << "'remove_edge' must contain integer field 'edge_id'.\n";
                return false;
            }
            if (event.size() != 3) {
                std::cerr << "'remove_edge' must contain exactly 3 fields: 'id', 'type', and 'edge_id'.\n";
                return false;
            }
        }


        else if (type == "modify_edge") {
            if (!event.contains("id") || !event["id"].is_number_integer()) {
                std::cerr << "'modify_edge' must contain integer field 'id'.\n";
                return false;
            }
            if (!event.contains("edge_id") || !event["edge_id"].is_number_integer()) {
                std::cerr << "'modify_edge' must contain an integer field 'edge_id'.\n";
                return false;
            }
            if (!event.contains("patch") || !event["patch"].is_object()) {
                std::cerr << "'modify_edge' must include a 'patch' object.\n";
                return false;
            }
            if (event.size() != 4) {
                std::cerr << "'modify_edge' must contain exactly 4 fields: 'id', 'type', 'edge_id', and 'patch'.\n";
                return false;
            }

            auto patch = event["patch"];
            for (auto it = patch.begin(); it != patch.end(); ++it) {
                std::string key = it.key();
                auto val = it.value();
                if (key == "length" && (!val.is_number() || val <= 0)) {
                    std::cerr << "'patch.length' must be a positive number.\n";
                    return false;
                } else if (key == "average_time" && (!val.is_number() || val <= 0)) {
                    std::cerr << "'patch.average_time' must be a positive number.\n";
                    return false;
                } else if (key == "oneway" && !val.is_boolean()) {
                    std::cerr << "'patch.oneway' must be a boolean.\n";
                    return false;
                } else if (key == "road_type" && !val.is_string()) {
                    std::cerr << "'patch.road_type' must be a string.\n";
                    return false;
                } else if (key == "speed_profile") {
                    if (!val.is_array() || val.size() != 96) {
                        std::cerr << "'patch.speed_profile' must contain exactly 96 positive numeric entries.\n";
                        return false;
                    }
                    for (auto v : val) {
                        if (!v.is_number() || v <= 0) {
                            std::cerr << "All 'patch.speed_profile' values must be positive numbers.\n";
                            return false;
                        }
                    }
                } else if (key != "length" && key != "average_time" && key != "oneway" && key != "road_type" && key != "speed_profile") {
                    std::cerr << "Invalid field in 'patch': " << key << "\n";
                    return false;
                }
            }
        }


        else if (type == "shortest_path") {
            if (!event.contains("id") || !event["id"].is_number_integer()) return false;
            if (!event.contains("source") || !event["source"].is_number_integer()) return false;
            if (!event.contains("target") || !event["target"].is_number_integer()) return false;
            if (!event.contains("mode") || !event["mode"].is_string()) return false;

            std::string mode = event["mode"];
            if (mode != "time" && mode != "distance") {
                std::cerr << "'mode' must be either 'time' or 'distance'.\n";
                return false;
            }

            if (event.contains("constraints") && event.size() != 6) {
                std::cerr << "'shortest_path' event has incorrect number of fields (expected 6 with constraints).\n";
                return false;
            }
            if (!event.contains("constraints") && event.size() != 5) {
                std::cerr << "'shortest_path' event has incorrect number of fields (expected 5 without constraints).\n";
                return false;
            }

            if (event.contains("constraints")) {
                auto c = event["constraints"];
                if (!c.is_object()) {
                    std::cerr << "'constraints' must be an object.\n";
                    return false;
                }
                if (c.contains("forbidden_nodes")) {
                    if (!c["forbidden_nodes"].is_array()) {
                        std::cerr << "'forbidden_nodes' must be an array.\n";
                        return false;
                    }
                    for (auto id : c["forbidden_nodes"])
                        if (!id.is_number_integer()) {
                            std::cerr << "All 'forbidden_nodes' values must be integers.\n";
                            return false;
                        }
                }
                if (c.contains("forbidden_road_types")) {
                    if (!c["forbidden_road_types"].is_array()) {
                        std::cerr << "'forbidden_road_types' must be an array.\n";
                        return false;
                    }
                    for (auto s : c["forbidden_road_types"])
                        if (!s.is_string()) {
                            std::cerr << "All 'forbidden_road_types' values must be strings.\n";
                            return false;
                        }
                }
            }
        }


        else if (type == "knn") {
            if (!event.contains("id") || !event["id"].is_number_integer()) return false;
            if (!event.contains("poi") || !event["poi"].is_string()) return false;
            if (!event.contains("query_point") || !event["query_point"].is_object()) return false;

            auto qp = event["query_point"];
            if (!qp.contains("lat") || !qp["lat"].is_number() ||
                !qp.contains("lon") || !qp["lon"].is_number() || qp.size() != 2) {
                std::cerr << "'query_point' must have numeric 'lat' and 'lon'.\n";
                return false;
            }

            if (!event.contains("k") || !event["k"].is_number_integer()) return false;
            if (!event.contains("metric") || !event["metric"].is_string()) return false;

            std::string metric = event["metric"];
            if (metric != "euclidean" && metric != "shortest_path") {
                std::cerr << "'metric' must be either 'euclidean' or 'shortest_path'.\n";
                return false;
            }

            if (event.size() != 6) {
                std::cerr << "'knn' event must contain exactly 6 fields: 'type', 'id', 'poi', 'query_point', 'k', and 'metric'.\n";
                return false;
            }
        }

        else {
            std::cerr << "Unknown query type: " << type << ".\n";
            return false;
        }
    }

    return true;
}

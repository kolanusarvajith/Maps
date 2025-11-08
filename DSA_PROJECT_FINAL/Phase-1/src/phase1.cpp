#include "common.hpp"
#include "Graph.hpp"
#include "check.hpp"
#include "handle.hpp"

int main(int argc, char* argv[]) {
    if (argc != 4 ||
    fs::path(argv[1]).extension() != ".json" ||
    fs::path(argv[2]).extension() != ".json" ||
    fs::path(argv[3]).extension() != ".json") {
        std::cerr << "Usage: " << argv[0] << " <graph.json> <queries.json> <output.json>" << std::endl;
        return 1;
    }

    std::ifstream graph_file(argv[1]);
    if (!graph_file.is_open()) {
        std::cerr << "Failed to open " << argv[1] << std::endl;
        return 1;
    }
    json graphJson;
    graph_file >> graphJson;

    if (!check_graph(graphJson))
        return 1;

    std::vector<Node> nodes;
    std::vector<Edge> edges;

    for (auto& node : graphJson["nodes"]) {
        Node n(
            node["id"],
            node["lat"],
            node["lon"],
            node["pois"].get<std::vector<std::string>>()
        );
        nodes.emplace_back(std::move(n));
    }

    for (auto& edge : graphJson["edges"]) {
        // Create speed_profile if not present
        std::vector<double> speed_profile;
        if (edge.contains("speed_profile")) {
            speed_profile = edge["speed_profile"].get<std::vector<double>>();
        } else {
            // Generate default speed profile from average_time
            double avg_time = edge["average_time"].get<double>();
            double edge_length = edge["length"].get<double>();
            double avg_speed = (avg_time > 0) ? (edge_length / avg_time) : 1.0;
            
            speed_profile = std::vector<double>(96, avg_speed);
        }

        Edge e(
            edge["id"],
            edge["u"],
            edge["v"],
            edge["length"],
            edge["average_time"],
            edge["oneway"],
            edge["road_type"],
            speed_profile,
            false
        );
        edges.emplace_back(std::move(e));
    }

    Graph graph(nodes, edges);

    std::ifstream queries_file(argv[2]);
    if (!queries_file.is_open()) {
        std::cerr << "Failed to open " << argv[2] << std::endl;
        return 1;
    }
    json queriesJson;
    queries_file >> queriesJson;

    if (!check_queries(queriesJson))
        return 1;

    if (!queriesJson.contains("events") || !queriesJson["events"].is_array()) {
        std::cerr << "Invalid queries.json: missing 'events' array\n";
        return 1;
    }

    std::ofstream output_file(argv[3]);
    if (!output_file.is_open()) {
        std::cerr << "Failed to open " << argv[3] << " for writing" << std::endl;
        return 1;
    }

    json output;
    output["meta"] = queriesJson["meta"];
    output["results"] = json::array();

    for (const auto& query : queriesJson["events"]) {
        auto start_time = std::chrono::high_resolution_clock::now();

        json result;
        try {
            result = process_query(query, graph);
        } catch (const std::exception& e) {
            result = {{"id", query.value("id", -1)}, {"error", e.what()}};
        } catch (...) {
            result = {{"id", query.value("id", -1)}, {"error", "unknown exception"}};
        }

        auto end_time = std::chrono::high_resolution_clock::now();
        result["processing_time"] =
            std::chrono::duration<double, std::milli>(end_time - start_time).count();

        output["results"].push_back(result);
    }

    output_file << output.dump(4);

    output_file.close();
    return 0;
}
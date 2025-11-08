#pragma once

#include "common.hpp"

struct Node{
    int id;
    double lat , lon;
    std::vector<std::string> pois;

    Node() : id(0), lat(0.0), lon(0.0), pois({}) {}

    Node(int id, double lat, double lon, const std::vector<std::string>& pois)
    : id(id), lat(lat), lon(lon), pois(pois) {}

};

struct Edge{
    int id , u , v;
    double length , average_time;
    bool oneway;
    std::string road_type;
    std::vector<double> speed_profile;
    bool reverse;

    bool operator==(const Edge& other) const{
        return id == other.id && reverse == other.reverse ;
    }

    Edge Reverse() const {
        Edge rev = *this;
        std::swap(rev.u, rev.v);
        rev.reverse = !rev.reverse;
        rev.id = id + 100000; 
        return rev;
    }

    Edge() : id(0), u(0), v(0), length(0.0), average_time(0.0),
            oneway(false), road_type(""), speed_profile({}), reverse(false) {}

    Edge(int id,
         int u,
         int v,
         double length,
         double average_time,
         bool oneway,
         const std::string& road_type,
         const std::vector<double>& speed_profile,
         bool reverse = false)
        : id(id),
          u(u),
          v(v),
          length(length),
          average_time(average_time),
          oneway(oneway),
          road_type(road_type),
          speed_profile(speed_profile),
          reverse(reverse) {}
};

struct EdgeHash{
    size_t operator()(const Edge& e) const{
        return (std::hash<int>()(e.id)) ^ (std::hash<bool>()(e.reverse) << 1);
    }
};

class Graph{
public:
    std::unordered_map<int , Node>nodes;
    std::unordered_map<int , Edge> edges;
    std::unordered_set<Edge , EdgeHash> edgeList;
    std::unordered_map<int, std::unordered_set<const Edge*>> adjList;
    std::unordered_set<int> removedEdges;

    void clear(){
        adjList.clear();
        edgeList.clear();
        edges.clear();
        nodes.clear();
    }

    const std::unordered_set<const Edge*>& getAdj(int nodeId) const {
        static const std::unordered_set<const Edge*> empty;
        auto it = adjList.find(nodeId);
        return (it != adjList.end()) ? it->second : empty;
    }

    Graph(std::vector<Node>& nodesVec , std::vector<Edge>& edgesVec){
        clear();

        nodes.reserve(nodesVec.size());
        edges.reserve(edgesVec.size() * 2 + 10);
        edgeList.reserve(edgesVec.size() * 2 + 10);
        adjList.reserve(nodesVec.size() + 10);

        for(Node& node : nodesVec){
            this->nodes[node.id] = node;
        }

        for (Edge& edge : edgesVec) {
            this->edges[edge.id] = edge;
            edgeList.insert(edge);
            adjList[edge.u].insert(&edges[edge.id]);

            if (!edge.oneway) {
                Edge rev = edge.Reverse();
                edges[rev.id] = rev;
                edgeList.insert(rev);
                adjList[rev.u].insert(&edges[rev.id]);
            }
        }
    }

    void addNode(const Node& node){
        nodes[node.id] = node;
    }

    void addEdge(const Edge& e) {
        if (edges.count(e.id)) return;

        edges[e.id] = e;
        edgeList.insert(e);
        adjList[e.u].insert(&edges[e.id]);

        if (!e.oneway) {
            Edge rev = e.Reverse();
            edges[rev.id] = rev;
            edgeList.insert(rev);
            adjList[rev.u].insert(&edges[rev.id]);
        }
    }

    bool removeEdge(int edge_id) {
        if (!edges.count(edge_id) || removedEdges.count(edge_id)) {
            return false;
        }

        removedEdges.insert(edge_id);
        int rev_id = edge_id + 100000;
        if (edges.count(rev_id)) {
            removedEdges.insert(rev_id);
        }
        return true;
    }

    bool modifyEdge(int id, const json& patch) {
        if (!edges.count(id)) return false;
        if (patch.empty()) return false;

        removedEdges.erase(id);
        int rev_id = id + 100000;
        removedEdges.erase(rev_id);

        Edge& forward_edge = edges.at(id);
        bool was_oneway = forward_edge.oneway;
        bool will_be_oneway = was_oneway;

        if (patch.contains("oneway")) {
            will_be_oneway = patch["oneway"].get<bool>();
        }

        if (was_oneway && !will_be_oneway) {
            if (!edges.count(rev_id)) {
                Edge rev = forward_edge.Reverse();
                edges[rev.id] = rev;
                edgeList.insert(rev);
                adjList[rev.u].insert(&edges[rev.id]);
            } else {
                removedEdges.erase(rev_id);
            }
        } else if (!was_oneway && will_be_oneway) {
            if (edges.count(rev_id)) {
                removedEdges.insert(rev_id);
            }
        }
        
        if (patch.contains("length")) {
            double val = patch["length"].get<double>();
            forward_edge.length = val;
        }
        if (patch.contains("average_time")) {
            double val = patch["average_time"].get<double>();
            forward_edge.average_time = val;
        }
        if (patch.contains("road_type")) {
            std::string val = patch["road_type"].get<std::string>();
            forward_edge.road_type = val;
        }
        if (patch.contains("speed_profile")) {
            std::vector<double> val = patch["speed_profile"].get<std::vector<double>>();
            forward_edge.speed_profile = val;
        }
        if (patch.contains("oneway")) {
            bool val = patch["oneway"].get<bool>();
            forward_edge.oneway = val;
        }

        if (!will_be_oneway && edges.count(rev_id) && !removedEdges.count(rev_id)) {
            Edge& reverse_edge = edges.at(rev_id);
            if (patch.contains("length")) {
                double val = patch["length"].get<double>();
                reverse_edge.length = val;
            }
            if (patch.contains("average_time")) {
                double val = patch["average_time"].get<double>();
                reverse_edge.average_time = val;
            }
            if (patch.contains("road_type")) {
                std::string val = patch["road_type"].get<std::string>();
                reverse_edge.road_type = val;
            }
            if (patch.contains("speed_profile")) {
                std::vector<double> val = patch["speed_profile"].get<std::vector<double>>();
                reverse_edge.speed_profile = val;
            }
            if (patch.contains("oneway")) {
                bool val = patch["oneway"].get<bool>();
                reverse_edge.oneway = val;
            }
        }

        return true;
    }
};

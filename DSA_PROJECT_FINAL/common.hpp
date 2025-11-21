#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <filesystem>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <deque>
#include <set>
#include <map>
#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <string>
#include <stdexcept>

#include <nlohmann/json.hpp>

using json = nlohmann::json;
namespace fs = std::filesystem;

constexpr double EARTH_RADIUS = 6371000.0;
constexpr double PI = 3.14159265358979323846;

const std::vector<std::string> VALID_ROAD_TYPES = {
    "primary", "secondary", "tertiary", "local", "expressway"
};

const std::vector<std::string> VALID_POI_TYPES = {
    "restaurant", "hospital", "hotel", "atm", "pharmacy", "petrol station"
};

const std::vector<std::string> VALID_QUERY_TYPES = {
    "remove_edge", "modify_edge", "shortest_path", "knn"
};

const std::vector<std::string> VALID_MODES = {
    "distance", "time"
};

const std::vector<std::string> VALID_METRICS = {
    "euclidean", "shortest_path"
};

inline double deg_to_rad(double deg) {
    return deg * PI / 180.0;
}
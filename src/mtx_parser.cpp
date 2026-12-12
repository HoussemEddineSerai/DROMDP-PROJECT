#include "dromdp/mtx_parser.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <vector>

namespace dromdp {

Graph parse_mtx(const std::string& filepath) {
    std::ifstream in(filepath);
    if (!in.is_open()) {
        throw std::runtime_error("Cannot open MTX file: " + filepath);
    }

    std::string line;
    bool found_header = false;
    while (std::getline(in, line)) {
        // Trim leading whitespace
        auto first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            continue;
        }
        if (line[first] == '%') {
            continue;
        }
        found_header = true;
        break;
    }

    if (!found_header) {
        throw std::runtime_error("Malformed MTX file (missing dimensions): " + filepath);
    }

    std::istringstream dims_stream(line);
    std::vector<int> dims;
    int val = 0;
    while (dims_stream >> val) {
        dims.push_back(val);
    }

    int n = 0;
    int expected_entries = 0;
    if (dims.size() >= 3) {
        // Matrix Market format: rows cols nnz
        n = dims[0];
        expected_entries = dims[2];
    } else if (dims.size() == 2) {
        // Fallback: n m
        n = dims[0];
        expected_entries = dims[1];
    } else {
        throw std::runtime_error("Malformed MTX dimension line in: " + filepath);
    }

    if (n < 0 || expected_entries < 0) {
        throw std::runtime_error("Negative dimensions in MTX file: " + filepath);
    }

    std::vector<std::pair<int, int>> edges;
    edges.reserve(static_cast<std::size_t>(expected_entries));

    int read_entries = 0;
    while (read_entries < expected_entries && std::getline(in, line)) {
        auto first = line.find_first_not_of(" \t\r\n");
        if (first == std::string::npos || line[first] == '%') {
            continue;
        }
        std::istringstream edge_stream(line);
        int u1 = 0;
        int v1 = 0;
        if (!(edge_stream >> u1 >> v1)) {
            throw std::runtime_error("Malformed MTX edge line in: " + filepath);
        }
        // Convert 1-based Matrix Market indices to 0-based.
        edges.emplace_back(u1 - 1, v1 - 1);
        ++read_entries;
    }

    if (read_entries != expected_entries) {
        throw std::runtime_error("Unexpected EOF while reading MTX edges in: " + filepath);
    }

    return Graph(n, edges);
}

}  // namespace dromdp

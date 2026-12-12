#include "dromdp/graph.hpp"

#include <algorithm>
#include <stdexcept>
#include <unordered_set>

namespace dromdp {

namespace {
struct PairHash {
    std::size_t operator()(const std::pair<int, int>& p) const noexcept {
        return (static_cast<std::size_t>(p.first) << 32) ^ static_cast<std::size_t>(p.second);
    }
};
}  // namespace

Graph::Graph(int n) : n_(n), adj_(n) {
    if (n < 0) {
        throw std::invalid_argument("Number of vertices must be non-negative");
    }
}

Graph::Graph(int n, const std::vector<std::pair<int, int>>& edges) : Graph(n) {
    std::unordered_set<std::pair<int, int>, PairHash> seen;
    seen.reserve(edges.size());

    for (const auto& [u, v] : edges) {
        if (u < 0 || u >= n_ || v < 0 || v >= n_) {
            throw std::out_of_range("Edge endpoint out of range");
        }
        if (u == v) {
            continue;  // Ignore self-loops.
        }
        auto edge = std::minmax(u, v);
        if (seen.insert(edge).second) {
            adj_[edge.first].push_back(edge.second);
            adj_[edge.second].push_back(edge.first);
            ++m_;
        }
    }

    int max_deg = 0;
    for (auto& neighbors : adj_) {
        std::sort(neighbors.begin(), neighbors.end());
        max_deg = std::max(max_deg, static_cast<int>(neighbors.size()));
    }

    degree_buckets_.resize(static_cast<std::size_t>(max_deg + 1));
    for (int u = 0; u < n_; ++u) {
        degree_buckets_[adj_[u].size()].push_back(u);
    }

    for (int d = 0; d <= max_deg; ++d) {
        if (!degree_buckets_[d].empty()) {
            degrees_asc_.push_back(d);
        }
    }
    degrees_desc_.assign(degrees_asc_.rbegin(), degrees_asc_.rend());
}

const std::vector<int>& Graph::neighbors(int u) const {
    if (u < 0 || u >= n_) {
        throw std::out_of_range("Vertex index out of range");
    }
    return adj_[u];
}

int Graph::degree(int u) const {
    return static_cast<int>(neighbors(u).size());
}

bool Graph::is_isolated(int u) const {
    return degree(u) == 0;
}

std::vector<int> Graph::isolated_vertices() const {
    if (degree_buckets_.empty()) {
        return {};
    }
    return degree_buckets_[0];
}

const std::vector<int>& Graph::vertices_with_degree(int deg) const {
    static const std::vector<int> kEmpty;
    if (deg < 0 || static_cast<std::size_t>(deg) >= degree_buckets_.size()) {
        return kEmpty;
    }
    return degree_buckets_[deg];
}

}  // namespace dromdp

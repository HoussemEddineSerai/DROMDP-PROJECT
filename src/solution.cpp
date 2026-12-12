#include "dromdp/solution.hpp"

#include <numeric>
#include <stdexcept>

namespace dromdp {

int objective(const std::vector<int>& labels) {
    return std::accumulate(labels.begin(), labels.end(), 0);
}

bool is_vertex_feasible(const Graph& g, const std::vector<int>& labels, int v) {
    if (v < 0 || v >= g.num_vertices()) {
        throw std::out_of_range("Vertex index out of range");
    }
    if (static_cast<int>(labels.size()) != g.num_vertices()) {
        return false;
    }

    const int fv = labels[v];
    if (fv < kMinLabel || fv > kMaxLabel) {
        return false;
    }

    // Rule for label >= 2 (also covers isolated vertices when f(v) >= 2).
    if (fv >= 2) {
        return true;
    }

    // Rule for label == 1: at least one neighbor u with f(u) >= 2.
    if (fv == 1) {
        for (int u : g.neighbors(v)) {
            if (labels[u] >= 2) {
                return true;
            }
        }
        return false;
    }

    // Rule for label == 0: at least one neighbor with f(u) == 3,
    // OR at least two neighbors with f(u) >= 2.
    int count_ge_2 = 0;
    for (int u : g.neighbors(v)) {
        if (labels[u] == 3) {
            return true;
        }
        if (labels[u] >= 2) {
            ++count_ge_2;
            if (count_ge_2 >= 2) {
                return true;
            }
        }
    }
    return false;
}

bool is_feasible(const Graph& g, const std::vector<int>& labels) {
    if (static_cast<int>(labels.size()) != g.num_vertices()) {
        return false;
    }
    for (int v = 0; v < g.num_vertices(); ++v) {
        if (!is_vertex_feasible(g, labels, v)) {
            return false;
        }
    }
    return true;
}

bool is_neighborhood_feasible(const Graph& g, const std::vector<int>& labels, int v) {
    if (!is_vertex_feasible(g, labels, v)) {
        return false;
    }
    for (int u : g.neighbors(v)) {
        if (!is_vertex_feasible(g, labels, u)) {
            return false;
        }
    }
    return true;
}

std::vector<int> initialize_labels(const Graph& g, int init_value) {
    std::vector<int> labels(g.num_vertices(), init_value);
    for (int v : g.isolated_vertices()) {
        labels[v] = kIsolatedLabel;
    }
    return labels;
}

void select_best_value(const Graph& g, std::vector<int>& labels, int v) {
    if (g.is_isolated(v)) {
        labels[v] = kIsolatedLabel;
        return;
    }
    const int original = labels[v];
    for (int val = kMinLabel; val <= kMaxLabel; ++val) {
        labels[v] = val;
        if (is_neighborhood_feasible(g, labels, v)) {
            return;
        }
    }
    labels[v] = original;
}

void reduce_neighbors_value(const Graph& g, std::vector<int>& labels, int v) {
    for (int u : g.neighbors(v)) {
        select_best_value(g, labels, u);
    }
}

}  // namespace dromdp

#include "dromdp/local_search.hpp"
#include "dromdp/solution.hpp"

#include <algorithm>

namespace dromdp {

namespace {

int local_neighborhood_sum(const Graph& g, const std::vector<int>& labels, int v) {
    int sum = labels[v];
    for (int u : g.neighbors(v)) {
        sum += labels[u];
    }
    return sum;
}

bool check_improve_ls2(const Graph& g, std::vector<int>& labels, std::mt19937& rng) {
    std::vector<int> saved_neighbors;
    for (int deg : g.degrees_descending()) {
        std::vector<int> nodes = g.vertices_with_degree(deg);
        std::shuffle(nodes.begin(), nodes.end(), rng);

        for (int v : nodes) {
            if (g.is_isolated(v)) {
                continue;
            }
            const int prev_val = labels[v];
            const int before_sum = local_neighborhood_sum(g, labels, v);

            const auto& nbrs = g.neighbors(v);
            saved_neighbors.resize(nbrs.size());
            for (std::size_t i = 0; i < nbrs.size(); ++i) {
                saved_neighbors[i] = labels[nbrs[i]];
            }

            for (int val = kMaxLabel; val > prev_val; --val) {
                labels[v] = val;
                reduce_neighbors_value(g, labels, v);
                const int after_sum = local_neighborhood_sum(g, labels, v);
                if (after_sum < before_sum) {
                    return true;
                }
                labels[v] = prev_val;
                for (std::size_t i = 0; i < nbrs.size(); ++i) {
                    labels[nbrs[i]] = saved_neighbors[i];
                }
            }
        }
    }
    return false;
}

}  // namespace

void local_search_2(const Graph& g, std::vector<int>& labels, std::mt19937& rng) {
    while (check_improve_ls2(g, labels, rng)) {
    }
}

}  // namespace dromdp

#include "dromdp/constructive.hpp"

#include <algorithm>

namespace dromdp {

// Greedy Destructive (greedy-destructive / greedy_destructive, denoted Gd)
// constructive heuristic: starts from feasible upper-bound labels and greedily
// strips excess weight in ascending degree order.
std::vector<int> greedy_destructive(const Graph& g, std::mt19937& rng, int initial_value) {
    std::vector<int> labels = initialize_labels(g, initial_value);
    for (int deg : g.degrees_ascending()) {
        std::vector<int> nodes = g.vertices_with_degree(deg);
        std::shuffle(nodes.begin(), nodes.end(), rng);
        for (int v : nodes) {
            select_best_value(g, labels, v);
        }
    }
    return labels;
}

}  // namespace dromdp

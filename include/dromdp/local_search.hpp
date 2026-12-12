#pragma once

#include "dromdp/graph.hpp"
#include <random>
#include <vector>

namespace dromdp {

/**
 * @brief Local Search 2 (LS2) from Section 3.3 / LocalSearch2.java.
 *
 * First-improvement local search traversing vertices in descending degree order
 * (shuffled per degree). For each vertex v, tries increasing f(v) from 3 down
 * to f(v)+1, greedily reducing its neighbors N(v), and accepts the first move
 * where f'(v) + sum_{u in N(v)} f'(u) < f(v) + sum_{u in N(v)} f(u).
 */
void local_search_2(const Graph& g, std::vector<int>& labels, std::mt19937& rng);

}  // namespace dromdp

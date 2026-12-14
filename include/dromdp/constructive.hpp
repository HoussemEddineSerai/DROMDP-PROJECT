#pragma once

#include "dromdp/graph.hpp"
#include "dromdp/solution.hpp"
#include <random>
#include <vector>

namespace dromdp {

/**
 * @brief Greedy Destructive (greedy-destructive / greedy_destructive, denoted Gd)
 *        constructive heuristic.
 *
 * Initializes isolated vertices to 2 and all other vertices to initial_value (3),
 * then traverses vertices in ascending order of degree (shuffled per degree)
 * and greedily lowers each label to its smallest feasible value.
 */
std::vector<int> greedy_destructive(const Graph& g, std::mt19937& rng,
                                    int initial_value = kMaxLabel);

}  // namespace dromdp

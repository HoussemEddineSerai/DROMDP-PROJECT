#pragma once

#include "dromdp/graph.hpp"
#include <vector>

namespace dromdp {

inline constexpr int kMinLabel = 0;
inline constexpr int kMaxLabel = 3;
inline constexpr int kIsolatedLabel = 2;

/**
 * @brief Compute the Double Roman Domination objective: sum_{v in V} f(v).
 */
int objective(const std::vector<int>& labels);

/**
 * @brief Check whether vertex v satisfies the DROMDP feasibility condition.
 *
 * Rules:
 * - Labels must be in {0, 1, 2, 3}.
 * - If f(v) >= 2: always feasible (including isolated vertices with f(v) >= 2).
 * - If f(v) == 1: at least one neighbor u has f(u) >= 2.
 * - If f(v) == 0: at least one neighbor u has f(u) == 3, OR at least two
 *   distinct neighbors u1, u2 have f(u1) >= 2 and f(u2) >= 2.
 */
bool is_vertex_feasible(const Graph& g, const std::vector<int>& labels, int v);

/**
 * @brief Check whether a full labeling S is feasible for graph g.
 */
bool is_feasible(const Graph& g, const std::vector<int>& labels);

/**
 * @brief Check whether vertex v and all its neighbors N(v) are feasible.
 */
bool is_neighborhood_feasible(const Graph& g, const std::vector<int>& labels, int v);

/**
 * @brief Initialize a labeling: isolated vertices get 2, others get init_value.
 */
std::vector<int> initialize_labels(const Graph& g, int init_value = kMaxLabel);

/**
 * @brief Greedily assign the smallest label in {0, 1, 2, 3} to v that keeps
 *        v and all its neighbors feasible. Isolated vertices stay at 2.
 */
void select_best_value(const Graph& g, std::vector<int>& labels, int v);

/**
 * @brief Call select_best_value on every neighbor u in N(v).
 */
void reduce_neighbors_value(const Graph& g, std::vector<int>& labels, int v);

}  // namespace dromdp

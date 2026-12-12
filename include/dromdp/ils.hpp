#pragma once

#include "dromdp/graph.hpp"
#include <cstdint>
#include <random>
#include <vector>

namespace dromdp {

struct IlsConfig {
    double beta = 0.1251;
    int delta = 80;
};

struct IlsRunResult {
    std::vector<int> best_labels;
    int best_of = 0;
    bool feasible = false;
    double elapsed_seconds = 0.0;
    int iterations = 0;
};

/**
 * @brief Perturbation P2: selects ceil(beta * n) random vertices and increases
 *        each non-3, non-isolated vertex's label strictly into {cur + 1 .. 3}.
 *        Feasibility is preserved by construction.
 */
void perturb_p2(const Graph& g, std::vector<int>& labels, double beta, std::mt19937& rng);

/**
 * @brief Post-processing clean(): traverses vertices in ascending degree order
 *        and greedily lowers each label while keeping full feasibility.
 */
void clean_solution(const Graph& g, std::vector<int>& labels, std::mt19937& rng);

/**
 * @brief Run a single execution of ILS (Gd + LS2 + P2 + LS2 + clean).
 */
IlsRunResult run_ils(const Graph& g, const IlsConfig& cfg, std::mt19937& rng);

/**
 * @brief Run multiple independent executions of ILS (e.g., 1, 10, or 20).
 */
std::vector<IlsRunResult> run_ils_multi(const Graph& g, const IlsConfig& cfg, int num_runs,
                                        std::uint32_t base_seed = 2304);

}  // namespace dromdp

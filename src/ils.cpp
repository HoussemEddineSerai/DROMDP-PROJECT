#include "dromdp/ils.hpp"
#include "dromdp/constructive.hpp"
#include "dromdp/local_search.hpp"
#include "dromdp/solution.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <numeric>

namespace dromdp {

void perturb_p2(const Graph& g, std::vector<int>& labels, double beta, std::mt19937& rng) {
    const int n = g.num_vertices();
    if (n == 0) {
        return;
    }

    std::vector<int> candidates(n);
    std::iota(candidates.begin(), candidates.end(), 0);
    std::shuffle(candidates.begin(), candidates.end(), rng);

    const int limit = std::min(n, static_cast<int>(std::ceil(static_cast<double>(n) * beta)));
    for (int i = 0; i < limit; ++i) {
        const int v = candidates[i];
        if (g.is_isolated(v)) {
            continue;
        }
        const int cur = labels[v];
        if (cur < kMaxLabel) {
            std::uniform_int_distribution<int> dist(cur + 1, kMaxLabel);
            labels[v] = dist(rng);
        }
    }
}

void clean_solution(const Graph& g, std::vector<int>& labels, std::mt19937& rng) {
    for (int deg : g.degrees_ascending()) {
        std::vector<int> nodes = g.vertices_with_degree(deg);
        std::shuffle(nodes.begin(), nodes.end(), rng);
        for (int v : nodes) {
            select_best_value(g, labels, v);
        }
    }
}

IlsRunResult run_ils(const Graph& g, const IlsConfig& cfg, std::mt19937& rng) {
    const auto start = std::chrono::steady_clock::now();

    std::vector<int> best_labels = greedy_destructive(g, rng, kMaxLabel);
    local_search_2(g, best_labels, rng);
    int best_of = objective(best_labels);

    int iters_without_improve = 0;
    int total_iters = 0;
    while (iters_without_improve < cfg.delta) {
        ++total_iters;
        std::vector<int> local_labels = best_labels;
        perturb_p2(g, local_labels, cfg.beta, rng);
        local_search_2(g, local_labels, rng);
        clean_solution(g, local_labels, rng);

        const int local_of = objective(local_labels);
        if (local_of < best_of) {
            best_labels = std::move(local_labels);
            best_of = local_of;
            iters_without_improve = 0;
        } else {
            ++iters_without_improve;
        }
    }

    const auto end = std::chrono::steady_clock::now();
    const double elapsed = std::chrono::duration<double>(end - start).count();

    IlsRunResult res;
    res.best_of = best_of;
    res.feasible = is_feasible(g, best_labels);
    res.best_labels = std::move(best_labels);
    res.elapsed_seconds = elapsed;
    res.iterations = total_iters;
    return res;
}

std::vector<IlsRunResult> run_ils_multi(const Graph& g, const IlsConfig& cfg, int num_runs,
                                        std::uint32_t base_seed) {
    std::vector<IlsRunResult> results;
    results.reserve(static_cast<std::size_t>(num_runs));
    std::mt19937 rng(base_seed);
    for (int i = 0; i < num_runs; ++i) {
        results.push_back(run_ils(g, cfg, rng));
    }
    return results;
}

}  // namespace dromdp

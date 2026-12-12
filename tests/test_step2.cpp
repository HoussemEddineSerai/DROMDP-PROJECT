#include "dromdp/constructive.hpp"
#include "dromdp/graph.hpp"
#include "dromdp/ils.hpp"
#include "dromdp/local_search.hpp"
#include "dromdp/mtx_parser.hpp"
#include "dromdp/solution.hpp"

#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace {

int g_failures = 0;

void check(bool cond, const std::string& msg) {
    if (!cond) {
        std::cerr << "[FAIL] " << msg << "\n";
        ++g_failures;
    } else {
        std::cout << "[PASS] " << msg << "\n";
    }
}

void test_four_node_ils() {
    // 4-node star graph K_{1,3}: optimal DRDF has objective 3 ({3,0,0,0}).
    dromdp::Graph g(4, {{0, 1}, {0, 2}, {0, 3}});
    std::mt19937 rng(2304);

    // Start from suboptimal feasible S2={2,1,1,1} (OF=5); LS2 should reach OF=3.
    std::vector<int> s2 = {2, 1, 1, 1};
    dromdp::local_search_2(g, s2, rng);
    check(dromdp::is_feasible(g, s2), "4-node LS2 preserves feasibility");
    check(dromdp::objective(s2) == 3, "4-node LS2 improves S2 (5 -> 3)");

    // Full ILS on 4-node graph with isolated vertex added (5 nodes total).
    dromdp::Graph g_iso(5, {{0, 1}, {0, 2}, {0, 3}});
    dromdp::IlsConfig cfg;
    const auto res = dromdp::run_ils(g_iso, cfg, rng);
    check(res.feasible, "4-node + isolated ILS result is feasible");
    check(res.best_labels[4] == 2, "Isolated vertex stays at label 2 after ILS");
    check(res.best_of == 5, "4-node + isolated optimal OF == 5 (3 + 2)");
}

void test_bcspwr01_step2(const std::string& mtx_path) {
    const dromdp::Graph g = dromdp::parse_mtx(mtx_path);
    std::mt19937 rng(2304);

    // 1. Constructive (Gd)
    std::vector<int> sol = dromdp::greedy_destructive(g, rng);
    const int gd_of = dromdp::objective(sol);
    check(dromdp::is_feasible(g, sol), "bcspwr01.mtx Gd solution is feasible");
    check(gd_of < 78, "bcspwr01.mtx Gd improves over all-2 baseline (78)");

    // 2. Local Search (LS2)
    dromdp::local_search_2(g, sol, rng);
    const int ls_of = dromdp::objective(sol);
    check(dromdp::is_feasible(g, sol), "bcspwr01.mtx LS2 solution is feasible");
    check(ls_of <= gd_of, "bcspwr01.mtx LS2 does not worsen Gd objective");

    // 3. Perturbation P2 preserves feasibility
    std::vector<int> perturbed = sol;
    dromdp::perturb_p2(g, perturbed, 0.1251, rng);
    check(dromdp::is_feasible(g, perturbed), "bcspwr01.mtx P2 preserves feasibility");

    // 4. Clean post-processing preserves feasibility and does not worsen OF
    const int p_of = dromdp::objective(perturbed);
    dromdp::clean_solution(g, perturbed, rng);
    check(dromdp::is_feasible(g, perturbed), "bcspwr01.mtx clean() preserves feasibility");
    check(dromdp::objective(perturbed) <= p_of, "bcspwr01.mtx clean() does not worsen OF");

    // 5. Full ILS multi-run (10 runs) matches reference OF = 36
    dromdp::IlsConfig cfg;
    const auto runs = dromdp::run_ils_multi(g, cfg, 10, 2304);
    check(static_cast<int>(runs.size()) == 10, "run_ils_multi(10) returns 10 results");
    int best_of = 1e9;
    bool all_ok = true;
    for (const auto& r : runs) {
        all_ok = all_ok && r.feasible;
        if (r.best_of < best_of) {
            best_of = r.best_of;
        }
    }
    check(all_ok, "All 10 ILS runs on bcspwr01.mtx are feasible");
    check(best_of == 36, "bcspwr01.mtx ILS reaches reference OF == 36");
}

}  // namespace

int main(int argc, char* argv[]) {
    test_four_node_ils();

    const std::string mtx_path =
        (argc >= 2) ? argv[1] : "../DROMDP/code/instances/HB/bcspwr01.mtx";
    test_bcspwr01_step2(mtx_path);

    if (g_failures > 0) {
        std::cerr << "\nTotal failures: " << g_failures << "\n";
        return EXIT_FAILURE;
    }
    std::cout << "\nAll Step 2 unit tests passed!\n";
    return EXIT_SUCCESS;
}

#include "dromdp/graph.hpp"
#include "dromdp/mtx_parser.hpp"
#include "dromdp/solution.hpp"

#include <cstdlib>
#include <iostream>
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

void test_four_node_example() {
    // 4-node star graph K_{1,3}: center 0 connected to leaves 1, 2, 3.
    dromdp::Graph g(4, {{0, 1}, {0, 2}, {0, 3}});
    check(g.num_vertices() == 4, "4-node graph has n=4");
    check(g.num_edges() == 3, "4-node graph has m=3");

    // S1: infeasible (center=2, leaves=0 -> leaves only have one neighbor of label 2).
    std::vector<int> s1 = {2, 0, 0, 0};
    check(!dromdp::is_feasible(g, s1), "S1={2,0,0,0} is infeasible");
    check(dromdp::is_vertex_feasible(g, s1, 0), "S1 vertex 0 is locally feasible");
    check(!dromdp::is_vertex_feasible(g, s1, 1), "S1 vertex 1 is locally infeasible");

    // S2: feasible with sum 5 (center=2, leaves=1).
    std::vector<int> s2 = {2, 1, 1, 1};
    check(dromdp::is_feasible(g, s2), "S2={2,1,1,1} is feasible");
    check(dromdp::objective(s2) == 5, "S2 objective == 5");

    // S3: optimal with sum 3 (center=3, leaves=0).
    std::vector<int> s3 = {3, 0, 0, 0};
    check(dromdp::is_feasible(g, s3), "S3={3,0,0,0} is feasible");
    check(dromdp::objective(s3) == 3, "S3 objective == 3");
}

void test_isolated_and_dedup() {
    // Vertex 2 is isolated; duplicate edges and self-loops should be ignored.
    dromdp::Graph g(3, {{0, 1}, {1, 0}, {0, 0}, {1, 1}});
    check(g.num_edges() == 1, "Deduplication and self-loop removal leave m=1");
    check(g.is_isolated(2), "Vertex 2 is isolated (degree 0)");
    check(g.isolated_vertices() == std::vector<int>{2}, "isolated_vertices() returns {2}");

    // Isolated node requires label >= 2.
    check(!dromdp::is_feasible(g, {3, 0, 0}), "Isolated node with label 0 is infeasible");
    check(!dromdp::is_feasible(g, {3, 0, 1}), "Isolated node with label 1 is infeasible");
    check(dromdp::is_feasible(g, {3, 0, 2}), "Isolated node with label 2 is feasible");
    check(dromdp::objective({3, 0, 2}) == 5, "Objective with isolated node label 2 == 5");
}

void test_bcspwr01_smoke(const std::string& mtx_path) {
    const dromdp::Graph g = dromdp::parse_mtx(mtx_path);
    check(g.num_vertices() == 39, "bcspwr01.mtx has n=39 vertices");
    check(g.num_edges() > 0 && g.num_edges() < 85, "bcspwr01.mtx self-loops removed (m < 85)");
    check(g.isolated_vertices().empty(), "bcspwr01.mtx has no isolated vertices");

    std::vector<int> all_two(g.num_vertices(), 2);
    check(dromdp::is_feasible(g, all_two), "bcspwr01.mtx all-2 labeling is feasible");
    check(dromdp::objective(all_two) == 78, "bcspwr01.mtx all-2 objective == 78");

    std::vector<int> all_zero(g.num_vertices(), 0);
    check(!dromdp::is_feasible(g, all_zero), "bcspwr01.mtx all-0 labeling is infeasible");
}

void test_clean_txt_roundtrip(const std::string& mtx_path) {
    const dromdp::Graph g_orig = dromdp::parse_mtx(mtx_path);
    const std::string tmp_txt = "/tmp/dromdp_bcspwr01_clean_roundtrip.txt";
    dromdp::save_clean_graph_txt(g_orig, tmp_txt);
    const dromdp::Graph g_loaded = dromdp::load_clean_graph_txt(tmp_txt);

    check(g_orig.num_vertices() == g_loaded.num_vertices(),
          "Round-trip clean .txt preserves vertex count n");
    check(g_orig.num_edges() == g_loaded.num_edges(),
          "Round-trip clean .txt preserves edge count m");

    bool adj_equal = (g_orig.num_vertices() == g_loaded.num_vertices());
    if (adj_equal) {
        for (int u = 0; u < g_orig.num_vertices(); ++u) {
            if (g_orig.neighbors(u) != g_loaded.neighbors(u)) {
                adj_equal = false;
                break;
            }
        }
    }
    check(adj_equal, "Round-trip clean .txt preserves exact adjacency lists");
}

}  // namespace

int main(int argc, char* argv[]) {
    test_four_node_example();
    test_isolated_and_dedup();

    const std::string mtx_path =
        (argc >= 2) ? argv[1] : "../DROMDP/code/instances/HB/bcspwr01.mtx";
    test_bcspwr01_smoke(mtx_path);
    test_clean_txt_roundtrip(mtx_path);

    if (g_failures > 0) {
        std::cerr << "\nTotal failures: " << g_failures << "\n";
        return EXIT_FAILURE;
    }
    std::cout << "\nAll Step 1 unit tests passed!\n";
    return EXIT_SUCCESS;
}

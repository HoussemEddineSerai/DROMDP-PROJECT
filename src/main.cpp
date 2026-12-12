#include "dromdp/ils.hpp"
#include "dromdp/mtx_parser.hpp"
#include "dromdp/solution.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {

void print_usage(const char* prog) {
    std::cerr << "Usage: " << prog << " <instance.mtx> [--runs 1|10|20] [--beta 0.1251] [--delta 80] [--seed 2304]\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    std::string filepath = argv[1];
    int num_runs = 1;
    dromdp::IlsConfig cfg;
    std::uint32_t seed = 2304;

    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--runs" && i + 1 < argc) {
            num_runs = std::stoi(argv[++i]);
        } else if (arg == "--beta" && i + 1 < argc) {
            cfg.beta = std::stod(argv[++i]);
        } else if (arg == "--delta" && i + 1 < argc) {
            cfg.delta = std::stoi(argv[++i]);
        } else if (arg == "--seed" && i + 1 < argc) {
            seed = static_cast<std::uint32_t>(std::stoul(argv[++i]));
        } else {
            print_usage(argv[0]);
            return 1;
        }
    }

    try {
        const auto g = dromdp::parse_mtx(filepath);
        const auto results = dromdp::run_ils_multi(g, cfg, num_runs, seed);

        int best_of = std::numeric_limits<int>::max();
        double sum_of = 0.0;
        double sum_time = 0.0;
        bool all_feasible = true;

        std::cout << "Instance: " << filepath
                  << " (n=" << g.num_vertices()
                  << ", m=" << g.num_edges()
                  << ", isolated=" << g.isolated_vertices().size() << ")\n";
        std::cout << "Config: beta=" << cfg.beta
                  << ", delta=" << cfg.delta
                  << ", runs=" << num_runs
                  << ", seed=" << seed << "\n";

        std::cout << std::fixed << std::setprecision(4);
        for (int i = 0; i < num_runs; ++i) {
            const auto& r = results[i];
            best_of = std::min(best_of, r.best_of);
            sum_of += r.best_of;
            sum_time += r.elapsed_seconds;
            all_feasible = all_feasible && r.feasible;
            std::cout << "  Run " << (i + 1)
                      << ": OF=" << r.best_of
                      << ", feasible=" << (r.feasible ? "true" : "false")
                      << ", time=" << r.elapsed_seconds << "s"
                      << ", iters=" << r.iterations << "\n";
        }

        std::cout << "Summary: best_OF=" << best_of
                  << ", avg_OF=" << (sum_of / num_runs)
                  << ", all_feasible=" << (all_feasible ? "true" : "false")
                  << ", avg_time=" << (sum_time / num_runs) << "s"
                  << ", total_time=" << sum_time << "s\n";
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}

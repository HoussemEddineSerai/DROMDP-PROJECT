#include "dromdp/constructive.hpp"
#include "dromdp/ils.hpp"
#include "dromdp/local_search.hpp"
#include "dromdp/mtx_parser.hpp"
#include "dromdp/solution.hpp"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <vector>

namespace {

void print_usage(const char* prog) {
    std::cerr << "Usage: " << prog
              << " <instance.mtx|instance.txt> [--runs 1|10|20] [--beta 0.1251] [--delta 80]"
              << " [--seed 2304] [--show-greedy] [--export-txt <output.txt>] [--help]\n"
              << "Options:\n"
              << "  --show-greedy        Print Greedy Destructive (greedy-destructive / greedy_destructive, Gd)\n"
              << "                       objective, LS2 delta, and overall ILS improvement.\n"
              << "  --export-txt <path>  Export cleaned 0-based simple graph to <path>.\n"
              << "  --help, -h           Show this help message.\n";
}

bool has_txt_extension(const std::string& path) {
    if (path.size() < 4) {
        return false;
    }
    std::string ext = path.substr(path.size() - 4);
    for (char& c : ext) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return ext == ".txt";
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    if (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h") {
        print_usage(argv[0]);
        return 0;
    }

    std::string filepath = argv[1];
    int num_runs = 1;
    dromdp::IlsConfig cfg;
    std::uint32_t seed = 2304;
    bool show_greedy = false;
    std::string export_txt_path;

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
        } else if (arg == "--show-greedy") {
            show_greedy = true;
        } else if (arg == "--export-txt" && i + 1 < argc) {
            export_txt_path = argv[++i];
        } else if (arg == "--help" || arg == "-h") {
            print_usage(argv[0]);
            return 0;
        } else {
            print_usage(argv[0]);
            return 1;
        }
    }

    try {
        const auto g = has_txt_extension(filepath)
                           ? dromdp::load_clean_graph_txt(filepath)
                           : dromdp::parse_mtx(filepath);

        if (!export_txt_path.empty()) {
            dromdp::save_clean_graph_txt(g, export_txt_path);
            std::cout << "Exported clean graph to: " << export_txt_path << "\n";
        }

        std::cout << "Instance: " << filepath
                  << " (n=" << g.num_vertices()
                  << ", m=" << g.num_edges()
                  << ", isolated=" << g.isolated_vertices().size() << ")\n";
        std::cout << "Config: beta=" << cfg.beta
                  << ", delta=" << cfg.delta
                  << ", runs=" << num_runs
                  << ", seed=" << seed << "\n";

        std::cout << std::fixed << std::setprecision(4);

        int gd_of = 0;
        if (show_greedy) {
            std::mt19937 gd_rng(seed);
            const auto t0 = std::chrono::steady_clock::now();
            auto gd_labels = dromdp::greedy_destructive(g, gd_rng, dromdp::kMaxLabel);
            const auto t1 = std::chrono::steady_clock::now();
            const double gd_time = std::chrono::duration<double>(t1 - t0).count();
            gd_of = dromdp::objective(gd_labels);
            const bool gd_feasible = dromdp::is_feasible(g, gd_labels);

            const auto t2 = std::chrono::steady_clock::now();
            dromdp::local_search_2(g, gd_labels, gd_rng);
            const auto t3 = std::chrono::steady_clock::now();
            const double ls2_time = std::chrono::duration<double>(t3 - t2).count();
            const int ls2_of = dromdp::objective(gd_labels);

            std::cout << "Greedy (Gd): OF=" << gd_of
                      << ", feasible=" << (gd_feasible ? "true" : "false")
                      << ", time=" << gd_time << "s\n";
            std::cout << "LS2 (after Gd): OF=" << ls2_of
                      << ", time=" << ls2_time << "s"
                      << ", delta_from_Gd=" << (gd_of - ls2_of) << "\n";
        }

        const auto results = dromdp::run_ils_multi(g, cfg, num_runs, seed);

        int best_of = std::numeric_limits<int>::max();
        double sum_of = 0.0;
        double sum_time = 0.0;
        bool all_feasible = true;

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

        if (show_greedy) {
            std::cout << "Improvement: Gd -> best_ILS = " << gd_of << " -> " << best_of
                      << " (delta=" << (gd_of - best_of) << ")\n";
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

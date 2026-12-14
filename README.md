# DROMDP Iterated Local Search (C++17)

**Repository:** <https://github.com/HoussemEddineSerai/DROMDP-PROJECT>  
**Authors:** Houssem Eddine Serai & Amrane Khaled Amar  
**Supervisor:** Prof. Salim Bouamama (Université Ferhat Abbas Sétif 1)

A clean, modular **C++17** implementation of the Iterated Local Search (ILS) metaheuristic for the **Double Roman Domination Problem (DROMDP)**, based on the reference paper and repository:
- **Reference Paper:** Alejandra Casado, Jesús Sánchez-Oro, and Oscar Cordón, *"Double Roman Domination Problem: An iterated local search approach"*, *Engineering Applications of Artificial Intelligence*, Vol. 176, 2026, 114775.
- **Reference Repository:** <https://github.com/AlejandraCasado/DROMDP>

---

## 1. Mathematical Formulation (DROMDP)

Given an undirected simple graph $G = (V, E)$, find a Double Roman Dominating Function $f: V \to \{0, 1, 2, 3\}$ minimizing the total weight:
$$\min \sum_{v \in V} f(v)$$

subject to per-vertex feasibility for every $v \in V$:
- **$f(v) \ge 2$:** Always feasible (self-protected; isolated vertices with $\deg(v) = 0$ are fixed to `2`).
- **$f(v) = 1$:** At least one neighbor $u \in N(v)$ has $f(u) \ge 2$.
- **$f(v) = 0$:** Either at least one neighbor $u \in N(v)$ has $f(u) = 3$, **or** at least two distinct neighbors $u_1, u_2 \in N(v)$ have $f(u_1) \ge 2$ and $f(u_2) \ge 2$.

---

## 2. Project Structure

```text
DROMDP_ILS_Project/
├── .gitignore
├── CMakeLists.txt              # C++17 Release/O2 build + CTest targets
├── data/clean_txt/             # Clean compressed 0-based .txt graphs (bcspwr01..03, ash85, bcsstk01, can_144)
├── include/dromdp/
│   ├── graph.hpp               # Undirected graph & precomputed degree buckets
│   ├── mtx_parser.hpp          # .mtx parser + save_clean_graph_txt / load_clean_graph_txt
│   ├── solution.hpp            # Objective, feasibility checks, and greedy vertex reducers
│   ├── constructive.hpp        # Greedy Destructive (greedy-destructive / greedy_destructive, denoted Gd)
│   ├── local_search.hpp        # First-improvement Local Search 2 (LS2)
│   └── ils.hpp                 # Perturbation (P2), clean(), and multi-run ILS
├── src/                        # C++17 implementations & CLI (main.cpp)
├── tests/
│   ├── test_step1.cpp          # 4-node K_{1,3}, isolated/dedup, bcspwr01.mtx, clean .txt round-trip
│   └── test_step2.cpp          # Gd, LS2, P2, clean(), and 10-run ILS on bcspwr01
├── scripts/
│   ├── demo.sh                 # One-command Release build + CTest + live demo
│   ├── benchmark_hb.py         # Automated HB benchmark vs. experiments.xlsx
│   ├── generate_report_pdf.py  # Google Docs-style summary PDF generator
│   └── generate_walkthrough_pdf.py # Detailed code & architecture walkthrough PDF generator
├── results/                    # Exported hb_comparison.csv & hb_summary.md
└── docs/                       # PRESENTATION_GUIDE.md, TECHNICAL_REPORT.md, and PDFs
```

---

## 3. Graph Parsing, Clean `.txt` Format & Algorithmic Pipeline

### `mtx_parser` & Clean Compressed `.txt` Format
- **`parse_mtx(filepath)`:** Reads Matrix Market `coordinate pattern symmetric` `.mtx` files, skips `%` comments, converts **1-based** indices to **0-based**, ignores self-loops (`u == v`), and deduplicates undirected edges.
- **`save_clean_graph_txt(g, out_filepath)` & `load_clean_graph_txt(txt_filepath)`:** Serializes and loads a minimal, comment-free, 0-based simple undirected graph:
  - Line 1: `n m`
  - Next `m` lines: `u v` (sorted ascending with `u < v`, single space separator, no duplicates, no self-loops).
- `dromdp_cli` automatically detects `.txt` vs. `.mtx` inputs by file extension.

### Greedy Destructive (`greedy-destructive` / `greedy_destructive`, denoted `Gd`) Walkthrough
1. `initialize_labels(g, 3)` sets isolated vertices ($\deg = 0$) to `2` and all other vertices to `3`.
2. Traverses `g.degrees_ascending()` (shuffling vertices within each degree bucket).
3. Calls `select_best_value(g, labels, v)`, which tests `0, 1, 2, 3` in order and keeps the smallest label preserving feasibility for `v` and all $u \in N(v)$.

### ILS Pipeline & C++17 Optimizations
- **`LS2` (`local_search_2`):** First-improvement search in **descending** degree order using $O(\deg(v))$ local-sum evaluation ($f'(v) + \sum_{u \in N(v)} f'(u) < f(v) + \sum_{u \in N(v)} f(u)$) and neighbor-only rollback (`saved_neighbors`).
- **`P2` (`perturb_p2`, $\beta = 0.1251$):** Increases $\lceil \beta \cdot n \rceil$ random non-isolated vertices strictly into `{cur + 1 .. 3}`, preserving feasibility by construction.
- **`clean_solution` & Stopping ($\delta = 80$):** Runs `clean_solution` after `LS2` in each iteration and stops after `80` consecutive non-improving iterations.

---

## 4. Build, Test, and CLI Usage

### Build in Release Mode & Run Unit Tests
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

### Run CLI on `.mtx` or Clean `.txt` (with `--show-greedy` & `--export-txt`)
```bash
# Run on .mtx, inspect Gd -> LS2 -> ILS progression, and export clean .txt
./build/dromdp_cli ../DROMDP/code/instances/HB/bcspwr01.mtx --runs 20 --show-greedy --export-txt data/clean_txt/bcspwr01.txt

# Run directly on clean .txt
./build/dromdp_cli data/clean_txt/bcspwr01.txt --runs 20 --show-greedy
```

### Run Live Demo & Automated HB Benchmark
```bash
./scripts/demo.sh
python3 scripts/benchmark_hb.py --quick --runs 20
python3 scripts/benchmark_hb.py --full --runs 1
```

---

## 5. Representative HB Benchmark Results (20 Runs, `beta = 0.1251`, `delta = 80`)

| Instance | $n$ | $m$ | C++ Best OF | Ref Best OF (`experiments.xlsx`) | C++ Avg OF | Ref Avg OF | Avg Time (s) | Feasible |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :---: |
| `bcspwr01.mtx` | 39 | 46 | **36** | 36 | 36.0500 | 36.0000 | 0.0070 | `true` |
| `bcspwr02.mtx` | 49 | 59 | **42** | 42 | 42.0000 | 42.0000 | 0.0078 | `true` |
| `bcspwr03.mtx` | 118 | 179 | **91** | 91 | 91.0000 | 91.1000 | 0.0651 | `true` |
| `ash85.mtx` | 85 | 219 | **45** | 44 | 45.2000 | 45.1000 | 0.0745 | `true` |
| `bcsstk01.mtx` | 48 | 176 | **18** | 18 | 18.6500 | 18.0000 | 0.0540 | `true` |
| `can_144.mtx` | 144 | 576 | **36** | 36 | 36.0000 | 36.0000 | 0.0836 | `true` |

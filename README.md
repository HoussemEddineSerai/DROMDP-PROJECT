# DROMDP Iterated Local Search (C++17)

**Repository:** <https://github.com/HoussemEddineSerai/DROMDP-PROJECT>  
**Authors:** Houssem Eddine Serai & Amrane Khaled Amar

A clean, modular **C++17** implementation of the Iterated Local Search (ILS) metaheuristic for the **Double Roman Domination Problem (DROMDP)**, based on the reference paper and repository:
- **Reference Paper:** Alejandra Casado, Jesús Sánchez-Oro, and Oscar Cordón, *"Double Roman Domination Problem: An iterated local search approach"*, *Engineering Applications of Artificial Intelligence*, Vol. 176, 2026, 114775.
- **Reference Repository:** <https://github.com/AlejandraCasado/DROMDP>

---

## 1. Problem Definition (DROMDP)

Given an undirected graph $G = (V, E)$, find a Double Roman Dominating Function $f: V \to \{0, 1, 2, 3\}$ minimizing the total weight:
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
├── include/dromdp/
│   ├── graph.hpp               # Undirected graph & precomputed degree buckets
│   ├── mtx_parser.hpp          # Matrix Market (.mtx) coordinate pattern symmetric parser
│   ├── solution.hpp            # Objective, feasibility checks, and greedy vertex reducers
│   ├── constructive.hpp        # Greedy Destructive (Gd)
│   ├── local_search.hpp        # First-improvement Local Search 2 (LS2)
│   └── ils.hpp                 # Perturbation (P2), clean(), and multi-run ILS
├── src/                        # C++17 implementations & CLI (main.cpp)
├── tests/
│   ├── test_step1.cpp          # 4-node Figs. 1-2, isolated vertices, deduplication, bcspwr01
│   └── test_step2.cpp          # Gd, LS2, P2, clean(), and 10-run ILS on bcspwr01
├── scripts/
│   ├── demo.sh                 # One-command Release build + CTest + live demo
│   └── benchmark_hb.py         # Automated HB benchmark vs. experiments.xlsx
├── results/
│   ├── hb_comparison.csv       # Exported CSV benchmark comparison
│   └── hb_summary.md           # Exported Markdown benchmark summary
├── docs/
│   ├── PRESENTATION_GUIDE.md   # Bilingual (EN/AR) oral defense guide (Houssem & Khaled)
│   └── TECHNICAL_REPORT.md     # Bilingual (EN/AR) full technical report
└── README.md
```

---

## 3. C++17 Architecture & Key Optimizations

- **Precomputed Degree Buckets:** `Graph` precomputes `degrees_ascending()`, `degrees_descending()`, and `degree_buckets_` at load time, avoiding repeated sorting during `Gd`, `LS2`, and `clean()`.
- **Local-Sum Evaluation in `LS2` ($O(\deg(v))$):** Since `LS2` only modifies $v$ and its neighbors $N(v)$, improvement is checked via:
  $$f'(v) + \sum_{u \in N(v)} f'(u) < f(v) + \sum_{u \in N(v)} f(u)$$
  instead of recomputing the full $O(n)$ objective on every candidate move.
- **Neighbor-Only Rollback:** Rejected moves in `LS2` restore only $v$ and $N(v)$ in $O(\deg(v))$ rather than copying the entire $n$-element solution vector.
- **Feasibility-Preserving Perturbation (`P2`):** Perturbs $\lceil \beta \cdot n \rceil$ ($\beta = 0.1251$) vertices strictly upward into $\{f(v) + 1 \dots 3\}$, preserving feasibility by construction before `LS2` + `clean()` re-optimize.

---

## 4. Build, Test, and Benchmark Usage

### Build in Release Mode & Run Unit Tests
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

### Benchmark Instances Location
The `.mtx` instances (Harwell-Boeing `HB` and `BigInstances`) and `experiments.xlsx` are expected from the cloned reference repository at `../DROMDP/code/instances/HB` (e.g., `~/Desktop/DEOMDP_ARTICLE/DROMDP/code/instances/HB`).

### Run One-Command Live Demo
```bash
./scripts/demo.sh
```

### Run CLI on Any `.mtx` Instance
```bash
./build/dromdp_cli ../DROMDP/code/instances/HB/bcspwr01.mtx --runs 20 --beta 0.1251 --delta 80 --seed 2304
```

### Run Automated HB Benchmark vs. `experiments.xlsx`
```bash
# Quick representative suite (6 instances, 20 runs each)
python3 scripts/benchmark_hb.py --quick --runs 20

# Full Harwell-Boeing suite (all 117 instances)
python3 scripts/benchmark_hb.py --full --runs 20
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

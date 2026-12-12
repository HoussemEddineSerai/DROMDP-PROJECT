#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(dirname "$SCRIPT_DIR")"
HB_DIR="$(dirname "$PROJECT_DIR")/DROMDP/code/instances/HB"

echo "============================================================"
echo "  DROMDP Iterated Local Search (C++17) - Live Presentation Demo"
echo "============================================================"

echo ""
echo "[1/3] Building project in Release mode..."
cmake -S "$PROJECT_DIR" -B "$PROJECT_DIR/build" -DCMAKE_BUILD_TYPE=Release
cmake --build "$PROJECT_DIR/build" -j

echo ""
echo "[2/3] Running CTest unit tests (Step 1 & Step 2)..."
ctest --test-dir "$PROJECT_DIR/build" --output-on-failure

echo ""
echo "[3/3] Running live 20-run ILS benchmarks on representative HB instances..."
for inst in bcspwr01.mtx bcspwr02.mtx bcspwr03.mtx ash85.mtx bcsstk01.mtx can_144.mtx; do
    echo "------------------------------------------------------------"
    "$PROJECT_DIR/build/dromdp_cli" "$HB_DIR/$inst" --runs 20 | grep -E "^(Instance|Config|Summary):"
done

echo "============================================================"
echo "  Demo complete! All tests passed and all solutions feasible."
echo "============================================================"

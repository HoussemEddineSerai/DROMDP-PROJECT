#!/usr/bin/env python3
"""
Automated benchmark runner for DROMDP_ILS_Project against DROMDP/code/instances/HB/*.mtx
and reference 20-run results in DROMDP/code/experiments/experiments.xlsx (execs Table 7).
"""

import argparse
import csv
import glob
import os
import re
import subprocess
import sys
import xml.etree.ElementTree as ET
import zipfile

QUICK_INSTANCES = [
    "bcspwr01.mtx",
    "bcspwr02.mtx",
    "bcspwr03.mtx",
    "ash85.mtx",
    "bcsstk01.mtx",
    "can_144.mtx",
]


def load_reference_xlsx(xlsx_path: str) -> dict:
    """Parse 'execs Table 7' (sheet10.xml) from experiments.xlsx without external deps."""
    ns = "{http://schemas.openxmlformats.org/spreadsheetml/2006/main}"
    ref = {}
    with zipfile.ZipFile(xlsx_path) as z:
        ss = []
        if "xl/sharedStrings.xml" in z.namelist():
            root = ET.fromstring(z.read("xl/sharedStrings.xml"))
            for si in root:
                ss.append("".join(t.text or "" for t in si.iter() if t.tag.endswith("}t")))

        # Locate sheet10.xml (execs Table 7)
        root = ET.fromstring(z.read("xl/worksheets/sheet10.xml"))
        rows = []
        for row in root.iter(f"{ns}row"):
            vals = []
            for c in row:
                t = c.attrib.get("t")
                v = c.find(f"{ns}v")
                if v is not None and v.text is not None:
                    vals.append(ss[int(v.text)] if t == "s" else v.text)
            if vals:
                rows.append(vals)

    if not rows:
        return ref

    for row in rows[1:]:
        name = row[0].strip()
        ofs = []
        times = []
        # Columns: Instance, OF1, Time1, OF2, Time2, ..., OF20, Time20
        for idx in range(1, len(row) - 1, 2):
            try:
                ofs.append(int(float(row[idx])))
                times.append(float(row[idx + 1]))
            except (ValueError, IndexError):
                pass
        if ofs:
            ref[name] = {
                "ref_best_of": min(ofs),
                "ref_avg_of": sum(ofs) / len(ofs),
                "ref_avg_time": sum(times) / len(times) if times else 0.0,
            }
    return ref


def run_cli(cli_path: str, mtx_path: str, runs: int, beta: float, delta: int, seed: int) -> dict:
    cmd = [
        cli_path,
        mtx_path,
        "--runs", str(runs),
        "--beta", str(beta),
        "--delta", str(delta),
        "--seed", str(seed),
    ]
    proc = subprocess.run(cmd, capture_output=True, text=True, check=True)
    out = proc.stdout

    m_inst = re.search(r"\(n=(\d+),\s*m=(\d+),\s*isolated=(\d+)\)", out)
    m_sum = re.search(
        r"Summary:\s*best_OF=(\d+),\s*avg_OF=([\d.]+),\s*all_feasible=(true|false),\s*avg_time=([\d.]+)s,\s*total_time=([\d.]+)s",
        out,
    )
    if not m_inst or not m_sum:
        raise RuntimeError(f"Failed to parse dromdp_cli output for {mtx_path}:\n{out}")

    return {
        "n": int(m_inst.group(1)),
        "m": int(m_inst.group(2)),
        "isolated": int(m_inst.group(3)),
        "cpp_best_of": int(m_sum.group(1)),
        "cpp_avg_of": float(m_sum.group(2)),
        "all_feasible": m_sum.group(3) == "true",
        "cpp_avg_time": float(m_sum.group(4)),
        "cpp_total_time": float(m_sum.group(5)),
    }


def main() -> int:
    parser = argparse.ArgumentParser(description="Benchmark DROMDP C++ ILS on HB instances.")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--quick", action="store_true", help="Run on 6 representative HB instances.")
    mode.add_argument("--full", action="store_true", help="Run on all 117 HB instances.")
    parser.add_argument("--runs", type=int, default=20, help="Number of independent ILS runs (default: 20).")
    parser.add_argument("--beta", type=float, default=0.1251, help="Perturbation factor beta.")
    parser.add_argument("--delta", type=int, default=80, help="Stopping criterion delta.")
    parser.add_argument("--seed", type=int, default=2304, help="Base PRNG seed.")
    args = parser.parse_args()

    if not args.quick and not args.full:
        args.quick = True

    project_dir = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    workspace_dir = os.path.dirname(project_dir)
    cli_path = os.path.join(project_dir, "build", "dromdp_cli")
    hb_dir = os.path.join(workspace_dir, "DROMDP", "code", "instances", "HB")
    xlsx_path = os.path.join(workspace_dir, "DROMDP", "code", "experiments", "experiments.xlsx")
    results_dir = os.path.join(project_dir, "results")
    os.makedirs(results_dir, exist_ok=True)

    if not os.path.isfile(cli_path):
        print(f"Error: {cli_path} not found. Build the project first.", file=sys.stderr)
        return 1

    ref_data = load_reference_xlsx(xlsx_path)

    if args.full:
        mtx_files = sorted(glob.glob(os.path.join(hb_dir, "*.mtx")))
    else:
        mtx_files = [os.path.join(hb_dir, name) for name in QUICK_INSTANCES]

    rows = []
    infeasible_count = 0
    matched_or_beat = 0

    for idx, mtx_path in enumerate(mtx_files, start=1):
        name = os.path.basename(mtx_path)
        res = run_cli(cli_path, mtx_path, args.runs, args.beta, args.delta, args.seed)
        if not res["all_feasible"]:
            infeasible_count += 1

        ref = ref_data.get(name, {})
        ref_best = ref.get("ref_best_of")
        ref_avg = ref.get("ref_avg_of")
        diff_best = (res["cpp_best_of"] - ref_best) if ref_best is not None else None
        if diff_best is not None and diff_best <= 0:
            matched_or_beat += 1

        row = {
            "instance": name,
            "n": res["n"],
            "m": res["m"],
            "isolated": res["isolated"],
            "cpp_best_of": res["cpp_best_of"],
            "cpp_avg_of": f"{res['cpp_avg_of']:.4f}",
            "ref_best_of": ref_best if ref_best is not None else "",
            "ref_avg_of": f"{ref_avg:.4f}" if ref_avg is not None else "",
            "diff_best": diff_best if diff_best is not None else "",
            "cpp_avg_time_s": f"{res['cpp_avg_time']:.4f}",
            "all_feasible": str(res["all_feasible"]).lower(),
        }
        rows.append(row)
        print(
            f"[{idx}/{len(mtx_files)}] {name:16s} n={res['n']:4d} m={res['m']:5d} "
            f"C++_best={res['cpp_best_of']:4d} Ref_best={str(ref_best):4s} "
            f"C++_avg={res['cpp_avg_of']:7.2f} time={res['cpp_avg_time']:.4f}s feasible={res['all_feasible']}"
        )

    csv_path = os.path.join(results_dir, "hb_comparison.csv")
    with open(csv_path, "w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
        writer.writeheader()
        writer.writerows(rows)

    md_path = os.path.join(results_dir, "hb_summary.md")
    with open(md_path, "w") as f:
        f.write("# Harwell-Boeing (HB) Benchmark Summary\n\n")
        f.write(f"- **Mode:** {'Full (117 instances)' if args.full else 'Quick (6 representative instances)'}\n")
        f.write(f"- **Config:** `runs={args.runs}`, `beta={args.beta}`, `delta={args.delta}`, `seed={args.seed}`\n")
        f.write(f"- **Feasibility:** {len(rows) - infeasible_count}/{len(rows)} instances 100% feasible\n")
        f.write(f"- **Matched or Beat Reference Best OF:** {matched_or_beat}/{len(rows)}\n\n")
        f.write("| Instance | $n$ | $m$ | C++ Best OF | Ref Best OF | Diff | C++ Avg OF | Ref Avg OF | Avg Time (s) | Feasible |\n")
        f.write("| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :---: |\n")
        for r in rows:
            f.write(
                f"| `{r['instance']}` | {r['n']} | {r['m']} | {r['cpp_best_of']} | "
                f"{r['ref_best_of']} | {r['diff_best']} | {r['cpp_avg_of']} | "
                f"{r['ref_avg_of']} | {r['cpp_avg_time_s']} | `{r['all_feasible']}` |\n"
            )

    print(f"\nSaved CSV: {csv_path}")
    print(f"Saved Summary: {md_path}")
    return 1 if infeasible_count > 0 else 0


if __name__ == "__main__":
    sys.exit(main())

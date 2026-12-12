#!/usr/bin/env python3
"""
Generate a clean, multi-page Google Docs-style Code Walkthrough & Architecture PDF
for DROMDP_ILS_Project using ONLY verbatim code and verified symbols.
"""

import os
from reportlab.lib import colors
from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import ParagraphStyle, getSampleStyleSheet
from reportlab.lib.units import inch
from reportlab.pdfgen import canvas
from reportlab.platypus import (
    HRFlowable,
    Paragraph,
    Preformatted,
    SimpleDocTemplate,
    Spacer,
    Table,
    TableStyle,
)

C_TEXT = colors.HexColor("#202124")
C_MUTED = colors.HexColor("#5F6368")
C_BLUE = colors.HexColor("#1A73E8")
C_BLUE_BG = colors.HexColor("#E8F0FE")
C_GRAY_BG = colors.HexColor("#F8F9FA")
C_HDR_BG = colors.HexColor("#F1F3F4")
C_BORDER = colors.HexColor("#DADCE0")


class NumberedCanvas(canvas.Canvas):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self._saved_page_states = []

    def showPage(self):
        self._saved_page_states.append(dict(self.__dict__))
        self._startPage()

    def save(self):
        total_pages = len(self._saved_page_states)
        for state in self._saved_page_states:
            self.__dict__.update(state)
            self._draw_footer(total_pages)
            super().showPage()
        super().save()

    def _draw_footer(self, total_pages: int):
        width, _ = A4
        self.saveState()
        self.setStrokeColor(C_BORDER)
        self.setLineWidth(0.5)
        self.line(0.8 * inch, 0.62 * inch, width - 0.8 * inch, 0.62 * inch)
        self.setFont("Helvetica", 8.5)
        self.setFillColor(C_MUTED)
        self.drawString(
            0.8 * inch,
            0.46 * inch,
            "DROMDP_ILS_Project — Code & Architecture Walkthrough  |  Serai & Amar",
        )
        self.drawRightString(
            width - 0.8 * inch,
            0.46 * inch,
            f"Page {self._pageNumber} of {total_pages}",
        )
        self.restoreState()


def build_styles():
    base = getSampleStyleSheet()
    return {
        "title": ParagraphStyle(
            "Title", parent=base["Normal"], fontName="Helvetica-Bold", fontSize=20, leading=25, textColor=C_TEXT, spaceAfter=4
        ),
        "subtitle": ParagraphStyle(
            "Sub", parent=base["Normal"], fontName="Helvetica", fontSize=10, leading=14, textColor=C_MUTED, spaceAfter=12
        ),
        "h1": ParagraphStyle(
            "H1", parent=base["Normal"], fontName="Helvetica-Bold", fontSize=13.5, leading=18, textColor=C_BLUE, spaceBefore=12, spaceAfter=5
        ),
        "h2": ParagraphStyle(
            "H2", parent=base["Normal"], fontName="Helvetica-Bold", fontSize=11, leading=15, textColor=C_TEXT, spaceBefore=9, spaceAfter=4
        ),
        "body": ParagraphStyle(
            "Body", parent=base["Normal"], fontName="Helvetica", fontSize=9.8, leading=14, textColor=C_TEXT, spaceAfter=5
        ),
        "bullet": ParagraphStyle(
            "Bullet", parent=base["Normal"], fontName="Helvetica", fontSize=9.6, leading=13.5, textColor=C_TEXT, leftIndent=14, firstLineIndent=-10, spaceAfter=3
        ),
        "code": ParagraphStyle(
            "Code", parent=base["Normal"], fontName="Courier", fontSize=7.8, leading=10.5, textColor=C_TEXT
        ),
    }


def bullets(items, s):
    return [Paragraph(f"•&nbsp;&nbsp;{it}", s["bullet"]) for it in items]


def code_box(text: str, s, width):
    pre = Preformatted(text.strip("\n"), s["code"])
    t = Table([[pre]], colWidths=[width])
    t.setStyle(
        TableStyle(
            [
                ("BACKGROUND", (0, 0), (-1, -1), C_GRAY_BG),
                ("BOX", (0, 0), (-1, -1), 0.5, C_BORDER),
                ("LEFTPADDING", (0, 0), (-1, -1), 8),
                ("RIGHTPADDING", (0, 0), (-1, -1), 8),
                ("TOPPADDING", (0, 0), (-1, -1), 6),
                ("BOTTOMPADDING", (0, 0), (-1, -1), 6),
            ]
        )
    )
    return t


def styled_table(data, widths, aligns=None):
    t = Table(data, colWidths=widths, repeatRows=1)
    cmds = [
        ("BACKGROUND", (0, 0), (-1, 0), C_HDR_BG),
        ("FONTNAME", (0, 0), (-1, 0), "Helvetica-Bold"),
        ("FONTNAME", (0, 1), (-1, -1), "Helvetica"),
        ("FONTSIZE", (0, 0), (-1, -1), 8.2),
        ("LEADING", (0, 0), (-1, -1), 11.2),
        ("TEXTCOLOR", (0, 0), (-1, -1), C_TEXT),
        ("GRID", (0, 0), (-1, -1), 0.5, C_BORDER),
        ("LEFTPADDING", (0, 0), (-1, -1), 5),
        ("RIGHTPADDING", (0, 0), (-1, -1), 5),
        ("TOPPADDING", (0, 0), (-1, -1), 4),
        ("BOTTOMPADDING", (0, 0), (-1, -1), 4),
        ("VALIGN", (0, 0), (-1, -1), "TOP"),
    ]
    if aligns:
        for i, a in enumerate(aligns):
            cmds.append(("ALIGN", (i, 0), (i, -1), a))
    t.setStyle(TableStyle(cmds))
    return t


def generate_pdf(output_path: str):
    page_w, _ = A4
    margin = 0.8 * inch
    w = page_w - 2 * margin

    doc = SimpleDocTemplate(
        output_path,
        pagesize=A4,
        leftMargin=margin,
        rightMargin=margin,
        topMargin=0.75 * inch,
        bottomMargin=0.8 * inch,
        title="DROMDP_ILS_Project - Code & Architecture Walkthrough",
        author="Houssem Eddine Serai & Amrane Khaled Amar",
    )
    s = build_styles()
    story = []

    # Title Header
    story.append(Paragraph("DROMDP_ILS_Project: Code &amp; Architecture Walkthrough", s["title"]))
    story.append(
        Paragraph(
            "<b>Authors:</b> Houssem Eddine Serai &amp; Amrane Khaled Amar &nbsp;|&nbsp; "
            "<b>Standard:</b> C++17 (CMake) &nbsp;|&nbsp; "
            "<b>Repo:</b> github.com/HoussemEddineSerai/DROMDP-PROJECT",
            s["subtitle"],
        )
    )
    story.append(HRFlowable(width="100%", thickness=0.75, color=C_BORDER, spaceAfter=8))

    # 1. Hierarchy & Execution Flow
    story.append(Paragraph("1. Project Hierarchy &amp; End-to-End Execution Flow", s["h1"]))
    story.append(
        Paragraph(
            "The project separates graph representation, Matrix Market parsing, feasibility checking, "
            "metaheuristic operators, unit tests, and automation scripts under <b>DROMDP_ILS_Project/</b>:",
            s["body"],
        )
    )
    story.append(
        code_box(
            """DROMDP_ILS_Project/
├── CMakeLists.txt                     # Builds dromdp_core, dromdp_cli, test_step1, test_step2 (-O2)
├── include/dromdp/
│   ├── graph.hpp                      # Graph class + degree_buckets_, degrees_asc_, degrees_desc_
│   ├── mtx_parser.hpp                 # parse_mtx(filepath) declaration
│   ├── solution.hpp                   # kMinLabel=0, kMaxLabel=3, kIsolatedLabel=2, feasibility & reducers
│   ├── constructive.hpp               # greedy_destructive() (Gd)
│   ├── local_search.hpp               # local_search_2() (LS2)
│   └── ils.hpp                        # IlsConfig, IlsRunResult, perturb_p2, clean_solution, run_ils, run_ils_multi
├── src/
│   ├── graph.cpp, mtx_parser.cpp, solution.cpp, constructive.cpp, local_search.cpp, ils.cpp
│   └── main.cpp                       # CLI: --runs 1|10|20 --beta 0.1251 --delta 80 --seed 2304
├── tests/
│   ├── test_step1.cpp                 # 4-node K_{1,3} (S1, S2, S3), isolated/dedup, bcspwr01.mtx smoke
│   └── test_step2.cpp                 # LS2 on 4-node, Gd/LS2/P2/clean/10-run ILS on bcspwr01.mtx
├── scripts/
│   ├── demo.sh                        # Release build + ctest + 20-run live demo on 6 HB instances
│   ├── benchmark_hb.py                # --quick / --full HB runner vs. experiments.xlsx (execs Table 7)
│   └── generate_report_pdf.py         # Google Docs-style summary PDF generator
└── docs/                              # PRESENTATION_GUIDE.md, TECHNICAL_REPORT.md, PDFs""",
            s,
            w,
        )
    )
    story.append(Spacer(1, 6))
    story.append(Paragraph("End-to-End Call Hierarchy", s["h2"]))
    story.append(
        code_box(
            """main.cpp (CLI flags: --runs, --beta, --delta, --seed)
  └─> parse_mtx(filepath)  ──>  Graph(n, edges)  [1-based -> 0-based, u!=v, dedup, degree buckets]
        └─> run_ils_multi(g, cfg, num_runs, seed)
              └─> run_ils(g, cfg, rng)
                    ├─> greedy_destructive(g, rng, 3)         [Gd: ascending degree]
                    ├─> local_search_2(g, best_labels, rng)   [LS2: descending degree, O(deg(v)) sum]
                    └─> while (iters_without_improve < 80)
                          ├─> perturb_p2(g, local_labels, 0.1251, rng)
                          ├─> local_search_2(g, local_labels, rng)
                          └─> clean_solution(g, local_labels, rng)
                    └─> is_feasible(g, best_labels)           [Independent full-graph verification]""",
            s,
            w,
        )
    )

    # 2. Module 1: Graph & MTX Parser
    story.append(Paragraph("2. Module 1: Graph &amp; Matrix Market Parser (graph.cpp, mtx_parser.cpp)", s["h1"]))
    story.append(
        Paragraph(
            "<b>parse_mtx(filepath)</b> in <i>src/mtx_parser.cpp</i> opens the <i>.mtx</i> file, skips blank lines and "
            "<i>%</i> comment lines, reads <i>rows cols nnz</i> (or <i>n m</i> fallback), converts 1-based Matrix Market "
            "indices to 0-based (<i>u1 - 1, v1 - 1</i>), and passes the edge list to <i>Graph(n, edges)</i>:",
            s["body"],
        )
    )
    story.append(
        code_box(
            """// src/mtx_parser.cpp (lines 65-85)
while (read_entries < expected_entries && std::getline(in, line)) {
    auto first = line.find_first_not_of(" \\t\\r\\n");
    if (first == std::string::npos || line[first] == '%') continue;
    std::istringstream edge_stream(line);
    int u1 = 0, v1 = 0;
    if (!(edge_stream >> u1 >> v1))
        throw std::runtime_error("Malformed MTX edge line in: " + filepath);
    edges.emplace_back(u1 - 1, v1 - 1);  // 1-based -> 0-based
    ++read_entries;
}
return Graph(n, edges);""",
            s,
            w,
        )
    )
    story.append(Spacer(1, 5))
    story.append(
        Paragraph(
            "In <i>src/graph.cpp</i>, <b>Graph::Graph(int n, const std::vector&lt;std::pair&lt;int, int&gt;&gt;&amp; edges)</b> "
            "validates bounds, filters self-loops (<i>u == v</i>), deduplicates undirected edges via "
            "<i>std::minmax(u, v)</i> and <i>PairHash</i>, sorts adjacency lists, and precomputes <i>degree_buckets_</i>, "
            "<i>degrees_asc_</i>, and <i>degrees_desc_</i>:",
            s["body"],
        )
    )
    story.append(
        code_box(
            """// src/graph.cpp (lines 27-58)
for (const auto& [u, v] : edges) {
    if (u < 0 || u >= n_ || v < 0 || v >= n_) throw std::out_of_range("Edge endpoint out of range");
    if (u == v) continue;  // Ignore self-loops.
    auto edge = std::minmax(u, v);
    if (seen.insert(edge).second) {
        adj_[edge.first].push_back(edge.second);
        adj_[edge.second].push_back(edge.first);
        ++m_;
    }
}
int max_deg = 0;
for (auto& neighbors : adj_) {
    std::sort(neighbors.begin(), neighbors.end());
    max_deg = std::max(max_deg, static_cast<int>(neighbors.size()));
}
degree_buckets_.resize(static_cast<std::size_t>(max_deg + 1));
for (int u = 0; u < n_; ++u) degree_buckets_[adj_[u].size()].push_back(u);
for (int d = 0; d <= max_deg; ++d)
    if (!degree_buckets_[d].empty()) degrees_asc_.push_back(d);
degrees_desc_.assign(degrees_asc_.rbegin(), degrees_asc_.rend());""",
            s,
            w,
        )
    )

    # 3. Module 2: Solution & Feasibility
    story.append(Paragraph("3. Module 2: Objective, Feasibility &amp; Reducers (solution.cpp)", s["h1"]))
    story.append(
        Paragraph(
            "<i>include/dromdp/solution.hpp</i> defines <i>kMinLabel = 0</i>, <i>kMaxLabel = 3</i>, and "
            "<i>kIsolatedLabel = 2</i>. <b>is_vertex_feasible(g, labels, v)</b> enforces the exact DROMDP rules, "
            "<b>is_neighborhood_feasible(g, labels, v)</b> checks <i>v</i> and all <i>u ∈ N(v)</i>, and "
            "<b>select_best_value(g, labels, v)</b> finds the smallest feasible label:",
            s["body"],
        )
    )
    story.append(
        code_box(
            """// src/solution.cpp (lines 12-55 & 89-102)
bool is_vertex_feasible(const Graph& g, const std::vector<int>& labels, int v) {
    const int fv = labels[v];
    if (fv < kMinLabel || fv > kMaxLabel) return false;
    if (fv >= 2) return true;  // Covers isolated vertices when f(v) >= 2.
    if (fv == 1) {
        for (int u : g.neighbors(v))
            if (labels[u] >= 2) return true;
        return false;
    }
    int count_ge_2 = 0;        // fv == 0: one 3-neighbor OR two (>=2)-neighbors
    for (int u : g.neighbors(v)) {
        if (labels[u] == 3) return true;
        if (labels[u] >= 2 && ++count_ge_2 >= 2) return true;
    }
    return false;
}

void select_best_value(const Graph& g, std::vector<int>& labels, int v) {
    if (g.is_isolated(v)) { labels[v] = kIsolatedLabel; return; }
    const int original = labels[v];
    for (int val = kMinLabel; val <= kMaxLabel; ++val) {
        labels[v] = val;
        if (is_neighborhood_feasible(g, labels, v)) return;
    }
    labels[v] = original;
}""",
            s,
            w,
        )
    )

    # 4. Module 3: Constructive (Gd)
    story.append(Paragraph("4. Module 3: Greedy Destructive Constructive (constructive.cpp)", s["h1"]))
    story.append(
        Paragraph(
            "<b>greedy_destructive(g, rng, initial_value)</b> sets isolated vertices to <i>2</i> and non-isolated vertices "
            "to <i>3</i> via <i>initialize_labels</i>, then iterates over <i>g.degrees_ascending()</i>, shuffles each degree "
            "bucket, and calls <i>select_best_value(g, labels, v)</i>:",
            s["body"],
        )
    )
    story.append(
        code_box(
            """// src/constructive.cpp (lines 7-17)
std::vector<int> greedy_destructive(const Graph& g, std::mt19937& rng, int initial_value) {
    std::vector<int> labels = initialize_labels(g, initial_value);
    for (int deg : g.degrees_ascending()) {
        std::vector<int> nodes = g.vertices_with_degree(deg);
        std::shuffle(nodes.begin(), nodes.end(), rng);
        for (int v : nodes) {
            select_best_value(g, labels, v);
        }
    }
    return labels;
}""",
            s,
            w,
        )
    )

    # 5. Module 4: Local Search 2 (LS2)
    story.append(Paragraph("5. Module 4: Local Search 2 — O(deg(v)) First-Improvement (local_search.cpp)", s["h1"]))
    story.append(
        Paragraph(
            "<b>local_search_2</b> repeats <b>check_improve_ls2</b> until no improving move exists. Instead of cloning the "
            "full <i>n</i>-element vector and recomputing the full objective on every move, it computes "
            "<b>local_neighborhood_sum(g, labels, v)</b> in <i>O(deg(v))</i>, saves only <i>N(v)</i> in "
            "<i>saved_neighbors</i>, tests <i>val = 3</i> down to <i>prev_val + 1</i> with <i>reduce_neighbors_value</i>, "
            "and rolls back only <i>v</i> and <i>N(v)</i> if <i>after_sum &gt;= before_sum</i>:",
            s["body"],
        )
    )
    story.append(
        code_box(
            """// src/local_search.cpp (lines 10-52)
int local_neighborhood_sum(const Graph& g, const std::vector<int>& labels, int v) {
    int sum = labels[v];
    for (int u : g.neighbors(v)) sum += labels[u];
    return sum;
}

bool check_improve_ls2(const Graph& g, std::vector<int>& labels, std::mt19937& rng) {
    std::vector<int> saved_neighbors;
    for (int deg : g.degrees_descending()) {
        std::vector<int> nodes = g.vertices_with_degree(deg);
        std::shuffle(nodes.begin(), nodes.end(), rng);
        for (int v : nodes) {
            if (g.is_isolated(v)) continue;
            const int prev_val = labels[v];
            const int before_sum = local_neighborhood_sum(g, labels, v);
            const auto& nbrs = g.neighbors(v);
            saved_neighbors.resize(nbrs.size());
            for (std::size_t i = 0; i < nbrs.size(); ++i) saved_neighbors[i] = labels[nbrs[i]];

            for (int val = kMaxLabel; val > prev_val; --val) {
                labels[v] = val;
                reduce_neighbors_value(g, labels, v);
                if (local_neighborhood_sum(g, labels, v) < before_sum) return true;
                labels[v] = prev_val;
                for (std::size_t i = 0; i < nbrs.size(); ++i) labels[nbrs[i]] = saved_neighbors[i];
            }
        }
    }
    return false;
}""",
            s,
            w,
        )
    )

    # 6. Module 5: Perturbation P2, clean_solution, run_ils
    story.append(Paragraph("6. Module 5: Perturbation (P2), clean_solution &amp; ILS Loop (ils.cpp)", s["h1"]))
    story.append(
        Paragraph(
            "<b>perturb_p2</b> shuffles all <i>n</i> vertices and picks <i>limit = min(n, ceil(n * beta))</i> with "
            "<i>beta = 0.1251</i>. For each non-isolated vertex with <i>cur &lt; 3</i>, it draws a uniform random label "
            "in <i>[cur + 1, 3]</i>. Increasing labels never violates DROMDP constraints, so feasibility is preserved by "
            "construction. <b>run_ils</b> then runs <i>local_search_2</i> and <i>clean_solution</i> until "
            "<i>iters_without_improve &gt;= cfg.delta</i> (<i>delta = 80</i>):",
            s["body"],
        )
    )
    story.append(
        code_box(
            """// src/ils.cpp (lines 13-71)
void perturb_p2(const Graph& g, std::vector<int>& labels, double beta, std::mt19937& rng) {
    const int n = g.num_vertices();
    if (n == 0) return;
    std::vector<int> candidates(n);
    std::iota(candidates.begin(), candidates.end(), 0);
    std::shuffle(candidates.begin(), candidates.end(), rng);
    const int limit = std::min(n, static_cast<int>(std::ceil(static_cast<double>(n) * beta)));
    for (int i = 0; i < limit; ++i) {
        const int v = candidates[i];
        if (g.is_isolated(v)) continue;
        const int cur = labels[v];
        if (cur < kMaxLabel) {
            std::uniform_int_distribution<int> dist(cur + 1, kMaxLabel);
            labels[v] = dist(rng);
        }
    }
}

// Inside run_ils():
std::vector<int> best_labels = greedy_destructive(g, rng, kMaxLabel);
local_search_2(g, best_labels, rng);
int best_of = objective(best_labels);
int iters_without_improve = 0;
while (iters_without_improve < cfg.delta) {
    std::vector<int> local_labels = best_labels;
    perturb_p2(g, local_labels, cfg.beta, rng);
    local_search_2(g, local_labels, rng);
    clean_solution(g, local_labels, rng);
    const int local_of = objective(local_labels);
    if (local_of < best_of) {
        best_labels = std::move(local_labels);
        best_of = local_of;
        iters_without_improve = 0;
    } else { ++iters_without_improve; }
}""",
            s,
            w,
        )
    )

    # 7. Module 6: Tests & Scripts
    story.append(Paragraph("7. Module 6: Unit Tests &amp; Automation Scripts", s["h1"]))
    story.extend(
        bullets(
            [
                "<b>tests/test_step1.cpp:</b> Verifies the 4-node star <i>K<sub>1,3</sub></i> (<i>S1={2,0,0,0}</i> infeasible, "
                "<i>S2={2,1,1,1}</i> feasible OF=5, <i>S3={3,0,0,0}</i> optimal OF=3), edge deduplication + self-loop "
                "removal + isolated vertex label 2, and <i>bcspwr01.mtx</i> (<i>n=39, m=46</i>, all-2 OF=78).",
                "<b>tests/test_step2.cpp:</b> Verifies <i>local_search_2</i> improving <i>S2</i> (5 &rarr; 3), 4-node + "
                "isolated vertex optimal OF=5, and <i>Gd</i>, <i>LS2</i>, <i>P2</i>, <i>clean_solution</i>, and "
                "<i>run_ils_multi(..., 10, 2304)</i> reaching reference <i>OF=36</i> on <i>bcspwr01.mtx</i>.",
                "<b>scripts/demo.sh:</b> Builds Release mode, runs <i>ctest --output-on-failure</i>, and executes 20-run "
                "benchmarks on 6 representative HB instances.",
                "<b>scripts/benchmark_hb.py:</b> Supports <i>--quick</i> (6 instances) and <i>--full</i> (all 117 HB "
                "instances), parses <i>experiments.xlsx</i> (<i>sheet10.xml</i> / <i>execs Table 7</i>), asserts "
                "100% feasibility, and writes <i>results/hb_comparison.csv</i> and <i>results/hb_summary.md</i>.",
            ],
            s,
        )
    )

    # 8. Oral Defense Cheat-Sheet
    story.append(Paragraph("8. Oral Defense Cheat-Sheet (Function, Location, Complexity &amp; Role)", s["h1"]))
    cheat_data = [
        ["Function / Symbol", "File", "Complexity", "Algorithmic Role"],
        ["parse_mtx", "src/mtx_parser.cpp", "O(nnz + n + m)", "Reads .mtx, 1-based -> 0-based, builds Graph"],
        ["Graph::Graph", "src/graph.cpp", "O(m log d_max + n)", "Deduplicates edges, removes u==v, builds degree buckets"],
        ["is_vertex_feasible", "src/solution.cpp", "O(deg(v))", "Checks {0, 1, 2, 3} DROMDP domination at vertex v"],
        ["is_feasible", "src/solution.cpp", "O(n + m)", "Verifies full-graph DROMDP feasibility"],
        ["select_best_value", "src/solution.cpp", "O(deg(v)^2)", "Assigns smallest feasible label in {0..3}; isolated=2"],
        ["greedy_destructive", "src/constructive.cpp", "O(n + m * d_avg)", "Gd constructive: init 3 (iso 2), reduce ascending deg"],
        ["check_improve_ls2", "src/local_search.cpp", "O(deg(v)^2) / node", "First-improvement LS2, O(deg(v)) sum & rollback"],
        ["perturb_p2", "src/ils.cpp", "O(n)", "P2: bumps ceil(0.1251*n) nodes into {cur+1..3}"],
        ["clean_solution", "src/ils.cpp", "O(n + m * d_avg)", "Post-processing: greedy reduction in ascending deg"],
        ["run_ils", "src/ils.cpp", "O(iters * LS2)", "Main ILS loop stopping after delta=80 non-improving"],
        ["run_ils_multi", "src/ils.cpp", "O(runs * run_ils)", "Runs 1, 10, or 20 independent ILS executions"],
    ]
    story.append(
        styled_table(
            cheat_data,
            [1.35 * inch, 1.35 * inch, 1.2 * inch, w - 3.9 * inch],
            ["LEFT", "LEFT", "LEFT", "LEFT"],
        )
    )

    doc.build(story, canvasmaker=NumberedCanvas)
    print(f"Generated PDF: {output_path}")


if __name__ == "__main__":
    script_dir = os.path.dirname(os.path.abspath(__file__))
    project_dir = os.path.dirname(script_dir)
    out_pdf = os.path.join(project_dir, "docs", "CODE_ARCHITECTURE_WALKTHROUGH.pdf")
    generate_pdf(out_pdf)

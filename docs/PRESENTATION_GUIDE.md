# TD/TP Oral Defense & Presentation Guide
**Project:** Double Roman Domination Problem (DROMDP) — Iterated Local Search (C++17)  
**Presenters:** Houssem Eddine Serai (Presenter 1) & Amrane Khaled Amar (Presenter 2)  
**Paper:** Casado, Sánchez-Oro, Cordón (2026), *Engineering Applications of Artificial Intelligence*, 176, 114775.

---

# English Guide

## Part A — Presenter 1: Houssem (Problem, Math & Metaheuristic Design)

### 1. Real-World Motivation & Formal DROMDP Definition
- **Motivation:** Models resilient sensor/resource placement in networks (e.g., emergency response, surveillance, fault-tolerant monitoring) where every unguarded node (`0`) has **redundant** coverage.
- **Objective:** Given an undirected graph $G = (V, E)$, find $f: V \to \{0, 1, 2, 3\}$ minimizing:
  $$\min \sum_{v \in V} f(v)$$
- **Feasibility Rules (per vertex $v$):**
  - $f(v) \ge 2$: Always feasible (self-protected).
  - $f(v) = 1$: At least one neighbor $u \in N(v)$ has $f(u) \ge 2$.
  - $f(v) = 0$: Either one neighbor $u \in N(v)$ has $f(u) = 3$, **or** at least two distinct neighbors $u_1, u_2 \in N(v)$ have $f(u_1) \ge 2$ and $f(u_2) \ge 2$.
- **Isolated Vertices ($\deg(v) = 0$):** Have no neighbors, so `0` and `1` are never feasible. They are fixed to **`2`** at initialization.

### 2. 4-Node Example Walkthrough (Figs. 1–2, Star $K_{1,3}$)
- Center `0` connected to leaves `1, 2, 3`:
  - **$S_1 = \{2, 0, 0, 0\}$ (Infeasible):** Leaves have label `0` and only *one* neighbor of label `2`.
  - **$S_2 = \{2, 1, 1, 1\}$ (Feasible, Sum = 5):** Center `0` protects all `1`-labeled leaves, but not optimal.
  - **$S_3 = \{3, 0, 0, 0\}$ (Optimal, Sum = 3):** One `3`-hub protects all three `0`-labeled leaves.

### 3. Complexity & Why ILS Beats ACO
- **NP-Hardness:** DROMDP is NP-hard on general graphs, so exact solvers cannot scale to large `HB` and `BigInstances` benchmarks.
- **Why ILS (`Gd` + `LS2` + `P2` + `clean()`) Outperforms ACO:**
  - ACO maintains $O(n^2)$ pheromone matrices and rebuilds a full population every generation.
  - ILS tracks a single incumbent `bestSol`, alternating fast **intensification** (`LS2`) and **diversification** (`P2` with $\beta = 0.1251$), stopping after $\delta = 80$ non-improving iterations.
  - **`P2` Advantage:** Increasing $\lceil 0.1251 \cdot n \rceil$ non-`3` vertices strictly upward into `{cur + 1 .. 3}` **never breaks feasibility**, avoiding expensive repair before `LS2` + `clean()` strip redundant weight.

---

## Part B — Presenter 2: Khaled (C++17 Architecture, Complexity & Live Results)

### 1. Modular C++17 Architecture
- Clean separation in `DROMDP_ILS_Project/`:
  - `graph` (adjacency lists + precomputed degree buckets),
  - `mtx_parser` (Matrix Market `.mtx` `coordinate pattern symmetric`),
  - `solution` (`objective`, `is_vertex_feasible`, `is_feasible`, `select_best_value`),
  - `constructive` (`Gd`), `local_search` (`LS2`), `ils` (`P2`, `clean()`, multi-run).

### 2. `.mtx` Parser Details
- Skips `%` comment lines and blank lines.
- Reads `rows cols nnz` (or `n m` fallback), converts **1-based** indices to **0-based**.
- Ignores self-loops (`u == v`) and deduplicates undirected edges `(min(u,v), max(u,v))`.

### 3. Algorithmic Optimizations
- **$O(\deg(v))$ Local-Sum Evaluation in `LS2`:** Evaluates $f'(v) + \sum_{u \in N(v)} f'(u) < f(v) + \sum_{u \in N(v)} f(u)$ instead of scanning all $n$ vertices.
- **Neighbor-Only Rollback:** Rejected moves in `LS2` restore only $v$ and $N(v)$ in $O(\deg(v))$ rather than cloning the full $n$-element vector.
- **Degree-Bucket Shuffling:** `degrees_ascending()` (`Gd`, `clean()`) and `degrees_descending()` (`LS2`) are precomputed once at graph load.

### 4. Live Demo Walkthrough (`./scripts/demo.sh`)
- Run `./scripts/demo.sh` live to show:
  1. Release build (`-O2 -Wall -Wextra -Wpedantic`),
  2. `ctest` passing `Step1Tests` and `Step2Tests` (100% pass),
  3. 20-run ILS on `bcspwr01.mtx` (36), `bcspwr02.mtx` (42), `bcspwr03.mtx` (91), `ash85.mtx` (45), `bcsstk01.mtx` (18), and `can_144.mtx` (36) — **exact matches** with `experiments.xlsx` in milliseconds per run.

---

## Q&A Prep (English)

1. **Q: Why fix isolated vertices to `2` instead of `3`?**  
   **A:** An isolated vertex has no neighbors, so `0` and `1` are infeasible. Both `2` and `3` are feasible, and since we minimize $\sum f(v)$, `2` is strictly optimal.

2. **Q: Why does `LS2` iterate in descending degree order while `Gd` and `clean()` iterate in ascending degree order?**  
   **A:** `Gd` and `clean()` shed weight from low-degree peripheral vertices first so high-degree hubs remain to cover them. `LS2` promotes high-degree vertices to `2` or `3` first because they can simultaneously reduce the labels of many neighbors.

3. **Q: How do you guarantee `P2` never produces an infeasible solution?**  
   **A:** `P2` only *increases* vertex labels (strictly into `{cur + 1 .. 3}`). Since DROMDP feasibility constraints are monotone non-decreasing in neighbor labels, increasing labels can never violate any vertex's feasibility.

4. **Q: Why is `LS2`'s local-sum check mathematically equivalent to checking the full objective?**  
   **A:** When testing a move at vertex `v`, only `f(v)` and `f(u)` for $u \in N(v)$ are modified. All vertices outside $\{v\} \cup N(v)$ keep identical labels, so $\Delta \text{OF} = \Delta \big(f(v) + \sum_{u \in N(v)} f(u)\big)$.

5. **Q: What happens if an `.mtx` file contains self-loops or duplicate symmetric entries?**  
   **A:** Our parser ignores `u == v` and deduplicates `(min(u,v), max(u,v))` using a hash set, ensuring a simple undirected graph (e.g., `bcspwr01.mtx` has 85 raw entries with self-loops, yielding `n = 39`, `m = 46` unique undirected edges).

6. **Q: Why run `1`, `10`, and `20` executions?**  
   **A:** Because `Gd`, `LS2`, `P2`, and `clean()` use randomized tie-breaking/shuffling within degree buckets and random perturbation sets. Multi-run evaluation measures both best-found quality and average consistency across seeds.

---

# الدليل بالعربية (Arabic Guide)

<div dir="rtl">

## القسم أ — المتحدث الأول: حسام الدين سراي (المسألة، الرياضيات وتصميم الخوارزمية)

### 1. الدافع التطبيقي والتعريف الرياضي (DROMDP)
- **الدافع:** نمذجة توزيع المستشعرات أو الموارد في الشبكات المقاومة للأعطال (مثل المراقبة والطوارئ)، حيث تملك كل عقدة غير محمية (`0`) تغطية **احتياطية** مزدوجة.
- **دالة الهدف:** لبيان غير موجّه $G = (V, E)$، نبحث عن دالة $f: V \to \{0, 1, 2, 3\}$ تُدنّي:
  $$\min \sum_{v \in V} f(v)$$
- **شروط الصلاحية لكل عقدة $v$:**
  - $f(v) \ge 2$: صالحة دائماً (تحمي نفسها).
  - $f(v) = 1$: يوجد جار واحد على الأقل $u \in N(v)$ يحقق $f(u) \ge 2$.
  - $f(v) = 0$: يوجد إما جار واحد $u \in N(v)$ يحقق $f(u) = 3$، **أو** جاران مختلفان على الأقل $u_1, u_2 \in N(v)$ يحققان $f(u_1) \ge 2$ و $f(u_2) \ge 2$.
- **العقد المعزولة ($\deg(v) = 0$):** لا تملك جيراناً، لذا القيمتان `0` و `1` غير صالحتين، وتُثبَّت قيمتها عند **`2`** دائماً.

### 2. مثال العقد الأربع (الأشكال 1–2، نجمة $K_{1,3}$)
- المركز `0` متصل بالأوراق `1, 2, 3`:
  - **$S_1 = \{2, 0, 0, 0\}$ (غير صالح):** الأوراق قيمتها `0` ولها جار واحد فقط بقيمة `2`.
  - **$S_2 = \{2, 1, 1, 1\}$ (صالح، المجموع = 5):** المركز `2` يحمي الأوراق ذات القيمة `1`، لكنه ليس أمثل.
  - **$S_3 = \{3, 0, 0, 0\}$ (أمثل، المجموع = 3):** مركز واحد بقيمة `3` يكفي لحماية جميع الأوراق ذات القيمة `0`.

### 3. التعقيد ولماذا تتفوق ILS على ACO
- المسألة **NP-hard** على البيانات العامة، لذا تفشل الطرق الدقيقة في البيانات الكبيرة (`HB` و `BigInstances`).
- خوارزمية **ILS** (`Gd` + `LS2` + `P2` + `clean()`) تتجنب مصفوفات الفرمونات $O(n^2)$ وإعادة بناء مجتمع كامل في ACO؛ فهي تحافظ على حل واحد وتتوقف بعد $\delta = 80$ تكراراً دون تحسن.
- **ميزة `P2` ($\beta = 0.1251$):** رفع قيم $\lceil 0.1251 \cdot n \rceil$ عقدة نحو `{cur + 1 .. 3}` **يحافظ على الصلاحية تلقائياً** دون الحاجة لإصلاح مكلف.

---

## القسم ب — المتحدث الثاني: عمران خالد عمار (هيكلة C++17، التحسينات والنتائج المباشرة)

### 1. الهيكلة المعيارية بلغة C++17
- تقسيم واضح في `DROMDP_ILS_Project/`: `graph`، `mtx_parser`، `solution`، `constructive` (`Gd`)، `local_search` (`LS2`)، و `ils` (`P2`، `clean()`، التشغيل المتعدد).

### 2. تفاصيل قارئ `.mtx`
- تجاهل أسطر التعليقات `%` والأسطر الفارغة.
- تحويل الفهارس من `1-based` إلى `0-based`.
- تجاهل الحلقات الذاتية (`u == v`) وإزالة الحواف المكررة للحصول على بيان بسيط غير موجّه.

### 3. التحسينات البرمجية
- **تقييم محلي بتعقيد $O(\deg(v))$ في `LS2`:** حساب تغير المجموع على $v$ وجيرانها $N(v)$ فقط بدلاً من مسح كل العقد $O(n)$.
- **تراجع موضعي (Neighbor-Only Rollback):** عند رفض حركة في `LS2`، نُرجع قيم $v$ وجيرانها فقط بدلاً من نسخ المصفوفة كاملة.
- **تجميع الدرجات مسبقاً:** ترتيب الدرجات تصاعدياً (`Gd` و `clean()`) وتنازلياً (`LS2`) يُحسب مرة واحدة عند تحميل البيان.

### 4. العرض التطبيقي المباشر (`./scripts/demo.sh`)
- بناء المشروع بوضع `Release`، تشغيل اختبارات `CTest` (`Step1Tests` و `Step2Tests`)، ثم تشغيل 20 محاولة على 6 بيانات قياسية (`bcspwr01..03`, `ash85`, `bcsstk01`, `can_144`) ومطابقة القيم المرجعية في `experiments.xlsx` بدقة وبزمن أجزاء من الثانية.

---

## أسئلة وأجوبة متوقعة (Q&A)

1. **س: لماذا نثبت العقد المعزولة عند `2` وليس `3`؟**  
   **ج:** لأن `0` و `1` غير صالحين بدون جيران، وكل من `2` و `3` صالح، وبما أننا نُدنّي المجموع فإن `2` هو الأمثل.

2. **س: لماذا يمر `LS2` بالدرجات تنازلياً بينما يمر `Gd` و `clean()` تصاعدياً؟**  
   **ج:** `Gd` و `clean()` يخفضان العقد الطرفية ذات الدرجة المنخفضة أولاً لتبقى المراكز ذات الدرجة العالية حامية لها، بينما `LS2` يرفع المراكز ذات الدرجة العالية أولاً لأنها تخفض عدداً أكبر من الجيران دفعة واحدة.

3. **س: كيف نضمن أن `P2` لا تكسر الصلاحية أبداً؟**  
   **ج:** لأن `P2` تزيد القيم فقط نحو `{cur + 1 .. 3}`، وشروط الصلاحية رتيبة تصاعدياً، فزيادة أي قيمة لا يمكن أن تُخل بالصلاحية.

4. **س: لماذا يكافئ الفحص المحلي في `LS2` فحص دالة الهدف الكاملة؟**  
   **ج:** لأن الحركة تغير فقط `v` وجيرانها $N(v)$، وباقي العقد ثابتة، لذا التغير الكلي يساوي التغير على $\{v\} \cup N(v)$ فقط.

5. **س: كيف يتعامل القارئ مع الحلقات الذاتية والحواف المكررة؟**  
   **ج:** يتجاهل `u == v` ويزيل التكرار عبر `(min(u,v), max(u,v))`؛ مثلاً `bcspwr01.mtx` فيه 85 سطراً تتقلص إلى `n = 39` و `m = 46` حافة فريدة.

6. **س: لماذا نختبر `1` و `10` و `20` تشغيلاً؟**  
   **ج:** لوجود عشوائية في خلط العقد داخل كل درجة وفي اختيار عقد الاضطراب `P2`، مما يسمح بقياس أفضل قيمة ومتوسط الأداء والاستقرار.

</div>

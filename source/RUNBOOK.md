# LeetCode Hard Runbook — Greedy · DP · Tree · Graph

**Audience:** SDE-2/3, backend-heavy (Spring Boot, distributed systems, payments, AWS).
**Philosophy:** Pattern-first. Each problem is reduced to *the one insight* that unlocks it, the *state* you carry, and the *exchange / substructure* argument that makes it correct. No full code — you solve, then we cross-question.
**Ordering rule:** Within each category, problems 1–10 each teach a *distinct* pattern. Problems 11–20 reinforce, combine, or deepen.

---

## How to use this runbook

1. **Read the "Patterns" section of a category first.** Internalize the taxonomy and recognition signals.
2. **Glance at the "Decision tree" / "Constraint table"** for that category — those are your reflexes during interviews.
3. **Tackle problems in the listed order.** For each: read essence → core insight → state/return → pitfall, *then* attempt without code from the runbook.
4. **After solving, log your gist** in `pattern_gists.md` — the running memory file we update together.
5. **Cross-cutting patterns (Appendix A)** are the highest-leverage section once you've worked through ~30+ problems. They show how the *same idea* (monotonic structure, bitmask state, exchange argument) recurs across categories.

---

## Table of Contents

- [Part 1 — Greedy Hard (20 problems, 11 patterns)](#part-1--greedy-hard)
- [Part 2 — DP Hard (20 problems, 14 patterns, incl. bitmask & digit DP)](#part-2--dp-hard)
- [Part 3 — Tree Hard (20 problems, 7 recursion archetypes)](#part-3--tree-hard)
- [Part 4 — Graph Hard (20 problems, 12 patterns)](#part-4--graph-hard)
- [Appendix A — Cross-Cutting Patterns](#appendix-a--cross-cutting-patterns)
- [Appendix B — Backend-Relevance Map](#appendix-b--backend-relevance-map)
- [Appendix C — Constraint-to-Algorithm Cheatsheet (Universal)](#appendix-c--constraint-to-algorithm-cheatsheet-universal)
- [Appendix D — How to read the gist file](#appendix-d--how-to-read-the-gist-file)

---

# Part 1 — Greedy Hard

## 1.1 Common Greedy Patterns

| Tag | Pattern | Recognition Signal | Problems |
|---|---|---|---|
| **G-REGRET** | Regret heap / lazy revocation | "Take everything; undo worst on violation" | 871, 630, 502, 1675, 1383 |
| **G-SORT-HEAP** | Sort by key, heap on secondary | Two competing attributes; "at most k" | 502, 1383, 1851, 1606, 1834, 1675 |
| **G-COVER** | Interval coverage / Jump-Game | "Cover [0..n]" via reach-array; min taps/jumps | 1326 |
| **G-SWEEP** | Sweep line + offline queries | Sort intervals AND queries; lazy heap eviction | 1851, 218, 1606 |
| **G-2PASS** | Two-pass directional (L→R + R→L) | Bilateral neighbor constraints | 135 |
| **G-EXCHANGE** | Exchange argument / custom sort key | Pairwise swap proof determines key | 1665, 354, 757 |
| **G-BS-FEASIBILITY** | Binary-search the answer + greedy check | "Max k feasible"; monotone feasibility | 2071, 1235 (DP variant) |
| **G-STACK** | Lex / stack-based greedy | "Lex smallest"; remove k chars | 1717, 936 |
| **G-TREE** | Postorder bottom-up tree greedy | Tree + min-placement coverage | 968 |
| **G-HUFFMAN** | Merge smallest first | "Min total cost to combine pairwise" | (1167 medium) — backbone of 871 |
| **G-CYCLE** | Union-Find cycle decomposition | "Min swaps to group/sort"; permutations | 765 |

### Heap vs. Sort vs. Binary-Search — decision rules

- **Max-heap (regret heap):** when you need to retroactively undo the worst past decision (871, 630, 1675).
- **Sort + single-pass:** when an exchange argument fixes the optimal order upfront (1665, 135, 1326).
- **Binary-search-the-answer:** when the answer is a count/threshold and feasibility is much cheaper than optimization (2071, 1235).
- **Sorted set (TreeSet/SortedList) over a heap:** when you need O(log n) deletion of *arbitrary* elements or `lower_bound`/`ceiling` queries (1606).

## 1.2 Top 20 — Greedy Hard

> Format per problem: **LC# — Title** · URL · *Essence* · **Insight** · Tag · O(time)/O(space) · **Why greedy works** · **Pitfall** · **Backend analog**

### #1 — LC 871 · Minimum Number of Refueling Stops [G-REGRET]
[link](https://leetcode.com/problems/minimum-number-of-refueling-stops/) · *Min stops to reach target along a refuel-station route.* · **Insight:** Don't decide at each station; sweep all reachable stations into a max-heap. When fuel runs out, retroactively pull the largest available fuel — count one stop. · **O(n log n)/O(n)** · **Why:** Exchange — any optimal solution can be transformed into greedy max-fuel pulls without increasing stop count. · **Pitfall:** Pre-emptively stopping at a "good" station — minimization is over count, not sum. · **Backend:** Token-bucket replenishment; battery-hop routing.

### #2 — LC 630 · Course Schedule III [G-REGRET, EDF]
[link](https://leetcode.com/problems/course-schedule-iii/) · *Max courses doable one-at-a-time given (duration, deadline).* · **Insight:** Earliest Deadline First sort. Take every course; if running time > current deadline, evict the longest course taken so far (max-heap). · **O(n log n)/O(n)** · **Why:** Swapping a longer past course for a current shorter one keeps count, frees time. · **Pitfall:** Sorting by duration not deadline. · **Backend:** Real-time CPU EDF scheduling; SLA-bounded job queues.

### #3 — LC 502 · IPO [G-SORT-HEAP, dual heap]
[link](https://leetcode.com/problems/ipo/) · *Pick ≤ k projects to maximize capital under capital-requirement gates.* · **Insight:** Two heaps — min-heap by capital requirement (gate), max-heap by profit (selection). Each round: drain affordable projects into max-heap, pop max profit. · **O((n+k) log n)/O(n)** · **Why:** Profit is pure gain; max profit from currently-affordable is dominated only by future affordability — and capital monotonically grows. · **Pitfall:** O(nk) re-scan instead of dual-heap. · **Backend:** Phased CapEx-constrained service rollout.

### #4 — LC 1383 · Maximum Performance of a Team [G-SORT-HEAP]
[link](https://leetcode.com/problems/maximum-performance-of-a-team/) · *Pick ≤ k engineers to maximize Σspeed × min(efficiency).* · **Insight:** Sort engineers by efficiency **descending**; sweep — current engineer is the team's min-efficiency anchor. Maintain a min-heap over speeds, evict slowest when size > k. Track best speed-sum × current-efficiency at each step. · **O(n log n)/O(k)** · **Why:** All previously processed engineers have efficiency ≥ current → current is a valid "min" for any team containing it. · **Pitfall:** Computing performance after evicting — must score before eviction. · **Backend:** Worker pool sizing where the slowest node bottlenecks throughput.

### #5 — LC 1326 · Minimum Number of Taps [G-COVER]
[link](https://leetcode.com/problems/minimum-number-of-taps-to-open-to-water-a-garden/) · *Cover [0,n] with minimum taps each covering [i−r, i+r].* · **Insight:** Build `reach[l]` = farthest right covered by any tap starting at l. Then Jump-Game II: `curMax` = farthest reach so far; commit a tap (count++) when position hits the previous boundary. · **O(n)/O(n)** · **Why:** At each forced commit, picking max-reach is locally optimal — any shorter reach will need extra taps later. · **Pitfall:** Forgetting to return −1 when `curMax ≤ position` (gap). · **Backend:** CDN cache / sensor placement on a 1D range.

### #6 — LC 1851 · Min Interval to Include Each Query [G-SWEEP, G-SORT-HEAP]
[link](https://leetcode.com/problems/minimum-interval-to-include-each-query/) · *For each query, smallest interval containing it.* · **Insight:** Sort intervals by start, queries by value. Sweep queries; add intervals as their left ≤ query into a min-heap by size; lazily evict intervals where right < query. Heap top = answer. · **O((n+q) log n)/O(n+q)** · **Why:** Sorted queries make stale intervals safely discardable forever. · **Pitfall:** Forgetting to track query original index for output. · **Backend:** Time-windowed metric lookup ("which active SLAs cover this timestamp, tightest first?").

### #7 — LC 135 · Candy [G-2PASS, G-EXCHANGE]
[link](https://leetcode.com/problems/candy/) · *Min total candies; higher rating ⇒ more than each neighbor.* · **Insight:** Two passes. Left→right: enforce left-neighbor constraint. Right→left: take element-wise max with right-neighbor constraint. · **O(n)/O(n)** · **Why:** The two directional constraints don't interfere — a max can never break a satisfied min. · **Pitfall:** One-pass greedy fails at valleys. · **Backend:** Tiered reward / commission structure where rank deltas must hold both directions.

### #8 — LC 1235 · Maximum Profit in Job Scheduling [G-BS-FEASIBILITY] (DP+greedy hybrid)
[link](https://leetcode.com/problems/maximum-profit-in-job-scheduling/) · *Pick non-overlapping jobs to max profit.* · **Insight:** Sort by end time. `dp[i] = max(dp[i−1], profit[i] + dp[j])` where j = last job ending ≤ start[i] (binary search). · **O(n log n)/O(n)** · **Why:** Sort-by-end-time + bisect = canonical weighted-interval-scheduling template. · **Pitfall:** Sorting by start time. · **Backend:** Single-resource job slot allocation; payment-processor scheduling.

### #9 — LC 1665 · Min Initial Energy [G-EXCHANGE]
[link](https://leetcode.com/problems/minimum-initial-energy-to-finish-tasks/) · *Each task = (cost, min_required); find min initial energy to complete all in some order.* · **Insight:** Sort ascending by `(cost − min_required)`. Process; top up to min when below. **Exchange proof:** for any adjacent A,B, A-before-B better iff `cost_A − min_A < cost_B − min_B`. · **O(n log n)/O(1)** · **Why:** Tight pairwise swap argument generalizes to global optimum by transitivity. · **Pitfall:** Sorting by min_required descending — ignores the gap. · **Backend:** Sequential payment pipeline pre-funding (credit-float min-balance).

### #10 — LC 2071 · Maximum Number of Tasks You Can Assign [G-BS-FEASIBILITY]
[link](https://leetcode.com/problems/maximum-number-of-tasks-you-can-assign/) · *Assign tasks to workers; some workers can be "boosted" with limited pills.* · **Insight:** Binary search on answer k. Feasibility for k: take k strongest workers + k easiest tasks; sweep workers weakest→strongest with a deque of pill-feasible tasks. Without pill: take easiest. With pill: take **hardest pill-feasible** task (preserves pill headroom). · **O(n log² n)/O(n)** · **Why:** Monotone feasibility; the inner greedy minimizes pill waste. · **Pitfall:** Using a pill on the easiest task. · **Backend:** Worker-task assignment with limited boost resources (overtime, helper procs).

### #11 — LC 1834 · Single-Threaded CPU [G-SORT-HEAP]
[link](https://leetcode.com/problems/single-threaded-cpu/) · *Simulate SJF on a single-threaded CPU.* · **Insight:** Sort by enqueue time. When CPU idle and no tasks ready, jump time to next enqueue. Drain ready tasks into a min-heap on (processing_time, original_index); pop & run. · **O(n log n)/O(n)** · **Why:** SJF minimizes mean wait time on single resource. · **Pitfall:** Iterating per time-unit when CPU is idle. · **Backend:** Spring Boot async task executor with SJF policy; batch-job consumers.

### #12 — LC 1606 · Find Servers That Handled Most Requests [G-SORT-HEAP, G-SWEEP]
[link](https://leetcode.com/problems/find-servers-that-handled-most-number-of-requests/) · *k servers, round-robin from `i % k` with wrap; find busiest.* · **Insight:** Min-heap of (end_time, server) for busy; sorted set of free servers. For each request: drain done into free set, `ceiling(i % k)` else `first()`. · **O(n log k)/O(k)** · **Why:** `lower_bound` on a sorted set is the only way to do round-robin-with-wrap in O(log k). · **Pitfall:** Forgetting wrap-around. · **Backend:** HAProxy / Spring Cloud LoadBalancer round-robin simulation.

### #13 — LC 1675 · Minimize Deviation in Array [G-REGRET, G-SORT-HEAP]
[link](https://leetcode.com/problems/minimize-deviation-in-array/) · *Halve evens / double odds; minimize max−min.* · **Insight:** Double all odds first (only direction left is down). Then max-heap; repeatedly pop max, halve, push back; track min separately; record deviation each step. Stop when max is odd. · **O(n log n · log V)/O(n)** · **Why:** All operations now monotonically decrease values; reducing the max can only reduce deviation. · **Pitfall:** Not pre-doubling odds — bidirectional ops break invariant. · **Backend:** Adaptive rate-limiter rebalancing.

### #14 — LC 757 · Set Intersection Size At Least Two [G-EXCHANGE]
[link](https://leetcode.com/problems/set-intersection-size-at-least-two/) · *Smallest set S s.t. every interval contains ≥ 2 of S.* · **Insight:** Sort by end ascending, ties by start **descending** (wider first). Track last two picks. For each interval: if both inside → skip; if neither → add (end−1, end); if only e inside → add end. **Always rightmost.** · **O(n log n)/O(1)** · **Why:** Rightmost picks maximize reuse with later (higher-end) intervals. · **Pitfall:** Sorting by end only or picking leftmost. · **Backend:** Min-replica placement so every query range hits ≥ 2 replicas.

### #15 — LC 968 · Binary Tree Cameras [G-TREE]
[link](https://leetcode.com/problems/binary-tree-cameras/) · *Min cameras; each covers self + parent + children.* · **Insight:** Postorder DFS, 3 states per node — UNCOVERED, COVERED (no camera), HAS_CAMERA. If any child is UNCOVERED ⇒ place camera here. If any child has camera ⇒ this node is COVERED. Else UNCOVERED. · **O(n)/O(h)** · **Why:** Defer camera placement upward — covers the most nodes per camera (parent of leaves dominates leaf placement). · **Pitfall:** Top-down or placing on leaves. · **Backend:** Min-monitoring-probe placement on a service dependency graph.

### #16 — LC 1717 · Maximum Score Removing Substrings [G-STACK]
[link](https://leetcode.com/problems/maximum-score-from-removing-substrings/) · *Score x for "ab", y for "ba"; max total.* · **Insight:** WLOG x ≥ y (swap labels). One pass: counter-based "stack" — count `a`s; on each `b` with count > 0, score += x. Second pass on the leftover for the lower-value pair. · **O(n)/O(1)** · **Why:** Pair removals delete one a + one b each; total pair count is order-invariant, so prioritize higher-value pair. · **Pitfall:** Real stack (O(n) space) instead of counters. · **Backend:** Prioritized event-pair compression in log pipelines.

### #17 — LC 354 · Russian Doll Envelopes [G-EXCHANGE + LIS]
[link](https://leetcode.com/problems/russian-doll-envelopes/) · *Max nested envelopes (strict 2D dominance).* · **Insight:** Sort by width asc, **height desc** for ties. Then LIS on heights via patience sort (binary search). · **O(n log n)/O(n)** · **Why:** Desc-height tie-break ensures two equal-width envelopes never both land in the LIS. · **Pitfall:** Asc-height tie-break. · **Backend:** Version-compatibility chains (strict 2D subsumption).

### #18 — LC 765 · Couples Holding Hands [G-CYCLE]
[link](https://leetcode.com/problems/couples-holding-hands/) · *Min swaps to seat n couples adjacent.* · **Insight:** Treat seat-pairs as edges between couple-IDs. Use Union-Find. Answer = n − (number of components). A k-couple cycle needs k−1 swaps. · **O(n·α(n))/O(n)** · **Why:** Cycle decomposition theorem for permutations. · **Pitfall:** Off-by-one on couple indexing (`couple = person // 2`). · **Backend:** Min-data-reshuffling for shard rebalancing / consistent-hash migration.

### #19 — LC 936 · Stamping the Sequence [G-STACK, reverse BFS]
[link](https://leetcode.com/problems/stamping-the-sequence/) · *Find a stamp-placement sequence producing target from `???…?`.* · **Insight:** Work backwards. A position can be "unstamped" (set to ?) when its non-? chars all match the stamp. BFS over windows by tracking mismatch counts; reverse the result. · **O((T−S)·S)/O(T)** · **Why:** Wildcards are idempotent ⇒ unstamp order among ready windows is irrelevant; topological structure on windows. · **Pitfall:** Forgetting to reverse output. · **Backend:** Log-template reconstruction (which templates fired in what order).

### #20 — LC 218 · The Skyline Problem [G-SWEEP, G-SORT-HEAP]
[link](https://leetcode.com/problems/the-skyline-problem/) · *Key points of the silhouette of overlapping rectangles.* · **Insight:** Events: (left, −h) start, (right, +h) end. Sort by x; tie-break: starts before ends, taller starts first, shorter ends first. Max-heap (or sorted multiset) of active heights; emit a key point when current max changes. · **O(n log n)/O(n)** · **Why:** Skyline at x = max of active heights. · **Pitfall:** Tie-breaking same-x events; using a list (O(n) removal) instead of multiset/heap-with-lazy-delete. · **Backend:** Peak concurrent connections / capacity-planning rollups.

---

# Part 2 — DP Hard

## 2.1 Common DP Patterns

| Tag | Pattern | Recognition Signal | Problems |
|---|---|---|---|
| **DP-STR2D** | 2D string DP (LCS / edit / regex) | Two strings + transform/match | 72, 10, 44, 115 |
| **DP-INTERVAL** | Interval DP (think "last operation") | Cost over `[l..r]` ranges; `O(n³)`; n ≤ 500 | 312, 664, 132 |
| **DP-INTERVAL-3D** | 3D interval DP (extra "tail" dim) | Same color/element extends beyond range | 546 |
| **DP-BITMASK** | Bitmask DP (subset / TSP / assignment) | n ≤ 20; "visit/assign all" | 943, 691, 698, 847, 1595 |
| **DP-DIGIT** | Digit DP (pos × tight × extra state) | "Count integers 0..N with digit prop"; N up to 10¹⁸ | 600, 233, 902 |
| **DP-STATE-MACHINE** | State machine DP | "At most k transactions"; cooldown; attendance | 123, 188, 552 |
| **DP-KNAPSACK** | Knapsack — 0/1 / unbounded / multi-D | Items + capacity; cap-at-threshold trick | 879, 698, 410 |
| **DP-MONOQUEUE** | Linear DP + monotonic queue / prefix sum | O(n²) → O(n) by sliding window | 629 |
| **DP-BSEARCH** | DP + binary search (sorted intervals / LIS) | Non-overlapping; LIS variants | 1235, 354 |
| **DP-DAG** | DP on DAG / topological DP | Reachability + counting | 403, 1857 |
| **DP-COUNTING** | Combinatorial counting DP (mod 1e9+7) | "Count arrangements / playlists" | 920, 552, 629 |
| **DP-HASH** | DP + hashmap (irregular state space) | Sparse positions / arbitrary diff as key | 403, 446 |
| **DP-PALIN** | Palindrome 2-phase (precompute + 1D) | Min cuts; palindrome checks inside outer DP | 132 |
| **DP-MATEXP** | Matrix exponentiation (linear-recurrence DP) | Same DP, n up to 10⁹ | 552 (variant) |

### Pattern recognition cheatsheet

| Clue in problem statement | First pattern to try |
|---|---|
| Two strings + transform/match | **DP-STR2D** |
| "Burst/remove/merge over range" | **DP-INTERVAL** |
| n ≤ 20 + "visit/assign all" | **DP-BITMASK** |
| "Count integers in [0..N] with digit property" | **DP-DIGIT** |
| "At most k transactions" / "cooldown" / "attendance" | **DP-STATE-MACHINE** |
| Items with dual constraints (weight + profit threshold) | **DP-KNAPSACK** (multi-D) |
| Non-overlapping intervals + max profit | **DP-BSEARCH** |
| n ≤ 100, O(n³) feasible | **DP-INTERVAL** |
| n ≤ 10⁵, "transition over a window" | **DP-MONOQUEUE** |
| Sparse positions + (k−1, k, k+1) jumps | **DP-HASH** |
| "Count permutations / arrangements" mod P | **DP-COUNTING** |
| Same recurrence with n up to 10⁹ | **DP-MATEXP** |

## 2.2 Constraint → DP archetype

```
n ≤ 15–20      ⇒ Bitmask DP (2^n states; possibly × n for "last")
n ≤ 100        ⇒ Interval DP O(n³) feasible
n ≤ 500        ⇒ 2D string DP, multi-dim knapsack
n ≤ 1000       ⇒ O(n²) DP
n ≤ 10⁴        ⇒ O(n log n) — patience-sort LIS, DP+bsearch
n ≤ 10⁵        ⇒ O(n) or O(n log n) — monotonic queue / segment tree / CHT
digits ≤ 18    ⇒ Digit DP — pos × tight × extra
n ≤ 10⁹        ⇒ Matrix exponentiation on the recurrence
```

## 2.3 Top 20 — DP Hard

> Format: **LC# — Title** [tag] · *Essence* · **State `dp[..]` =** · **Transition** · O(time)/O(space) (+ space-opt) · **Why this state** · **Wrong state** · `link`

### #1 — LC 312 · Burst Balloons [DP-INTERVAL]
*Burst all balloons; `coins += left × cur × right`; max total.* · **`dp[i][j]`** = max coins bursting balloons strictly between i and j. Augment with virtual 1s at both ends. · **Transition:** for each k in (i,j) bursting **last**: `dp[i][j] = max over k of dp[i][k] + dp[k][j] + arr[i]*arr[k]*arr[j]`. · **O(n³)/O(n²)** · **Why:** When k is *last* in (i,j), its neighbors are still arr[i] and arr[j] — clean independence. · **Wrong state:** "first to burst" or `[i,j]` inclusive with fixed neighbors — neighbors shift as bursts happen. · [link](https://leetcode.com/problems/burst-balloons/)

### #2 — LC 72 · Edit Distance [DP-STR2D]
*Min insert/delete/replace to convert word1 → word2.* · **`dp[i][j]`** = min ops on word1[0..i−1] → word2[0..j−1]. · **Transition:** match → `dp[i−1][j−1]`; else `1 + min(replace, delete, insert)`. · **O(mn)/O(mn) → O(min(m,n))** rolling row + scalar prev-diagonal · **Why:** Prefix-prefix is the canonical String-DP form; bottom-up gives clean rolling. · **Wrong state:** Suffix-suffix (works memoized but rolling becomes awkward). · [link](https://leetcode.com/problems/edit-distance/)

### #3 — LC 943 · Find the Shortest Superstring [DP-BITMASK]
*Shortest string containing all n ≤ 12 words as substrings.* · **`dp[mask][i]`** = max overlap using exactly words in mask, ending at word i. · **Transition:** for j ∉ mask: `dp[mask|(1<<j)][j] = max(dp[mask][i] + overlap[i][j])`. Track parent for reconstruction. · **O(2ⁿ·n²)/O(2ⁿ·n)** · **Why:** TSP analog — minimizing total length = maximizing overlap; "last word" is essential. · **Wrong state:** `dp[mask]` without last word (overlap with next depends on it). · [link](https://leetcode.com/problems/find-the-shortest-superstring/)

### #4 — LC 600 · Non-negative Ints w/o Consecutive Ones [DP-DIGIT]
*Count integers in [0,n] whose binary has no two adjacent 1s.* · **`dfs(pos, prev_bit, tight)`** with memo on `(pos, prev_bit)` *only when not tight*. · **Transition:** at each bit, try 0 and (if not tight or bit ≤ n's bit) 1. Skip if `prev_bit == 1 && cur == 1`. · **O(D)/O(D)** for D ≤ 32 · **Why:** Tight states are unique to N; non-tight are universal across same-bit-length. · **Wrong state:** Omitting `prev_bit` from memo key. · [link](https://leetcode.com/problems/non-negative-integers-without-consecutive-ones/)

### #5 — LC 546 · Remove Boxes [DP-INTERVAL-3D]
*Remove same-color groups; score = k² for k boxes at once. Max total.* · **`dp[l][r][k]`** = max points from boxes[l..r] with k extra same-colored boxes attached *to the right of r*. The k dimension is the trick — defers merging until the right neighbor's color block is resolved. · **Transition:** (a) remove boxes[r] now: `dp[l][r−1][0] + (k+1)²`; (b) merge with some p ∈ [l, r−1] where `boxes[p] == boxes[r]`: `dp[l][p][k+1] + dp[p+1][r−1][0]`. · **O(n⁴)/O(n³)** · **Why:** The deferred-merge dimension makes optimal substructure hold across non-contiguous same-color blocks. · **Wrong state:** `dp[l][r]` without k (same range has different optima for different external attachments). · [link](https://leetcode.com/problems/remove-boxes/)

### #6 — LC 123 · Best Time to Buy/Sell Stock III [DP-STATE-MACHINE]
*At most 2 transactions.* · 4 rolling scalars: `f1, f2, f3, f4` = best after 1st buy / 1st sell / 2nd buy / 2nd sell. · **Transition (each day, reverse-dependency order):** `f4 = max(f4, f3 + p)`; `f3 = max(f3, f2 − p)`; `f2 = max(f2, f1 + p)`; `f1 = max(f1, −p)`. Init `f1 = f3 = −∞`, `f2 = f4 = 0`. · **O(n)/O(1)** · **Why:** State machine collapses to a small DAG; each variable depends only on upstream. · **Wrong state:** `dp[i][k]` without "holding" flag — buy/sell have opposite signs. · [link](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iii/)

### #7 — LC 879 · Profitable Schemes [DP-KNAPSACK, multi-D, counting]
*Count subsets of crimes using ≤ n members earning ≥ minProfit.* · **`dp[i][j][p]`** = #schemes with first i crimes, ≤ j members, exactly p profit. **Cap profit at minProfit** so the dim is bounded. · **Transition:** skip + take (if j ≥ g[i]); `p' = max(0, p − profit[i])` — clamps the cap. · **O(crimes·n·minProfit)/O(n·minProfit)** · **Why:** Two independent constraints (members, profit-≥-threshold) need their own dim; clamping is what makes "≥ minProfit" tractable. · **Wrong state:** "Exactly p profit" — wrong question (we want ≥). · [link](https://leetcode.com/problems/profitable-schemes/)

### #8 — LC 354 · Russian Doll Envelopes [DP-BSEARCH]
*Max nested envelopes (strict 2D dominance).* · Sort width asc, height **desc** for ties → LIS on heights via `bisect_left` on tails array. · **O(n log n)/O(n)** · **Why:** Desc-height tie-break excludes equal-width pairs from any IS. · **Wrong state:** Asc-height tie-break. · [link](https://leetcode.com/problems/russian-doll-envelopes/) [also Greedy #17]

### #9 — LC 1235 · Maximum Profit Job Scheduling [DP-BSEARCH]
*Non-overlapping jobs maxing profit.* · Sort by end time. **`dp[i+1] = max(dp[i], profit[i] + dp[j])`** where j = last job ending ≤ start[i] (binary search). · **O(n log n)/O(n)** · **Why:** End-time sort guarantees `dp[j]` is finalized before `dp[i+1]`. · **Wrong state:** `dp[time]` (needs coordinate compression; ugly). · [link](https://leetcode.com/problems/maximum-profit-in-job-scheduling/) [also Greedy #8]

### #10 — LC 188 · Stock IV [DP-STATE-MACHINE]
*At most k transactions.* · **`dp[day][k_left][hold]`**. If k ≥ n/2 → unlimited variant (sum positive deltas). Else rolling `buy[k], sell[k]` arrays per day. · **O(nk)/O(k)** · **Why:** Holding distinguishes economically distinct positions at same (day, k_left). · **Wrong state:** No holding flag. · [link](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iv/)

### #11 — LC 10 · Regular Expression Matching [DP-STR2D]
*Match s against pattern with `.` and `*`.* · **`dp[i][j]`** = whether s[0..i−1] matches p[0..j−1]. · **Transition:** char/`.` match → `dp[i−1][j−1]`; `*` → zero occurrences `dp[i][j−2]` OR one-or-more (if char matches) `dp[i−1][j]`. Init: `dp[0][j] = dp[0][j−2]` if p[j−1] = `*`. · **O(mn)/O(mn) → O(n)** rolling · **Why:** `*` cleanly splits into "skip the x*" vs "consume one s char and stay on x*". · **Wrong state:** Suffix-suffix (works but base case awkward). · [link](https://leetcode.com/problems/regular-expression-matching/)

### #12 — LC 664 · Strange Printer [DP-INTERVAL, DP-PALIN-style]
*Min print runs for s; printer prints contiguous same-char runs over any range.* · **`dp[i][j]`** = min turns for s[i..j]. · **Transition:** if `s[i] == s[j]`: `dp[i][j] = dp[i][j−1]` (j rides on i's run). Else min over k of `dp[i][k] + dp[k+1][j]`. · **O(n³)/O(n²)** · **Why:** Matching endpoints "ride" because the printer can extend the leftmost run all the way to j and overprint middle later. · **Wrong state:** Skipping the `s[i]==s[j]` shortcut (correct but unnecessarily slow). · [link](https://leetcode.com/problems/strange-printer/)

### #13 — LC 691 · Stickers to Spell Word [DP-BITMASK, unbounded]
*Min stickers (reusable) to spell target (len ≤ 15).* · **`dp[mask]`** = min stickers to cover target bits in mask. · **Transition:** for each sticker, find leftmost uncovered position per char to compute `now`; `dp[now] = min(dp[now], dp[mask] + 1)`. · **O(stickers·L·2ᵀ)/O(2ᵀ)** · **Why:** Bits = positions (not chars) — handles duplicate target letters. · **Wrong state:** Bits = distinct chars (fails on "thehat"). · [link](https://leetcode.com/problems/stickers-to-spell-word/)

### #14 — LC 552 · Student Attendance Record II [DP-STATE-MACHINE, DP-COUNTING]
*Count length-n records with ≤ 1 'A' and no 3 consecutive 'L's.* · **`dp[day][a∈{0,1}][l∈{0,1,2}]`** — only 6 states/day. · **Transition:** P→l=0; L→l+1 (if <2); A→a=1, l=0 (if a=0). · **O(n)/O(1)** rolling 2×3 · **Why:** Constraint-relevant history only — "how many A so far" + "current L streak". · **Wrong state:** Drop the L-streak dimension. · For astronomical n: matrix exponentiation O(log n). · [link](https://leetcode.com/problems/student-attendance-record-ii/)

### #15 — LC 629 · K Inverse Pairs Array [DP-MONOQUEUE / prefix sum]
*Count permutations of [1..n] with exactly k inversions.* · **`dp[i][j]`** = perms of [1..i] with j inversions. Inserting i at position p from right adds p inversions ⇒ `dp[i][j] = sum(dp[i−1][j−t], t = 0..min(j, i−1))`. **Sliding window:** `dp[i][j] = dp[i][j−1] + dp[i−1][j] − dp[i−1][j−i]`. · **O(nk)/O(k)** rolling · **Why:** "Insert largest at position p adds p inversions" is the fundamental counting argument. · **Wrong state:** "At most j inversions" — needs differencing at the end. · [link](https://leetcode.com/problems/k-inverse-pairs-array/)

### #16 — LC 87 · Scramble String [DP-INTERVAL-3D, string]
*Can s2 be produced from s1 by recursive split-and-swap?* · **`dp[i][j][len]`** = match of s1[i..i+len−1] vs s2[j..j+len−1]. · **Transition:** for each split h: no-swap `dp[i][j][h] && dp[i+h][j+h][len−h]` OR swap `dp[i][j+len−h][h] && dp[i+h][j][len−h]`. · **O(n⁴)/O(n³)** · **Why:** Split + optional swap is the only recursion; smaller-len subproblems resolve first. · **Wrong state:** Substrings as hashmap keys (correct but O(n⁵)). · [link](https://leetcode.com/problems/scramble-string/)

### #17 — LC 920 · Number of Music Playlists [DP-COUNTING]
*Count length-`goal` playlists of n songs, each ≥ once, replay only after k other distinct songs.* · **`dp[i][j]`** = playlists of length i using j distinct songs. · **Transition:** new song: `+= dp[i−1][j−1] · (n − j + 1)`; replay (j > k): `+= dp[i−1][j] · (j − k)`. · **O(goal·n)/O(n)** rolling · **Why:** Two independent dimensions cleanly factor "how long" vs "how varied". · **Wrong state:** `dp[i]` without distinct-count dim — can't compute the (j−k) replay multiplier. · [link](https://leetcode.com/problems/number-of-music-playlists/)

### #18 — LC 233 · Number of Digit One [DP-DIGIT, accumulating]
*Total occurrences of `1` across all integers 0..n.* · **`dfs(pos, ones_so_far, tight)`** returns total count of 1s contributed; base case returns `ones_so_far`. · **Transition:** at each pos, try digit d in [0..max_d if tight else 9]; recurse with `ones_so_far + (d==1)`. · **O(D²)/O(D²)** · **Why:** Counting-1s variant of digit DP — return value at base is cumulative, not 1. · **Wrong state:** Closed-form place-value math (correct but doesn't generalize). · [link](https://leetcode.com/problems/number-of-digit-one/)

### #19 — LC 403 · Frog Jump [DP-DAG, DP-HASH]
*Sparse stones; if last jump was k, next ∈ {k−1, k, k+1}, all > 0.* · **`memo[(stone_idx, last_jump)]`** = reachable? Use HashMap from stone position to index. · **Transition:** try jumps k−1, k, k+1; if `pos + jump` is a stone, recurse. · **O(n²)/O(n²)** · **Why:** Same stone reached with different last_jump has totally different futures. · **Wrong state:** `dp[pos]` without `last_jump`. · [link](https://leetcode.com/problems/frog-jump/)

### #20 — LC 446 · Arithmetic Slices II [DP-HASH]
*Count arithmetic subsequences of length ≥ 3.* · **`dp[i] : Map<diff, count>`** of subsequences of length ≥ 2 ending at i with that diff. · **Transition:** for each pair (j, i): `d = nums[i] − nums[j]`; **answer += dp[j][d]** (these become length ≥ 3 by appending nums[i]); **dp[i][d] += dp[j][d] + 1** (extend chains + seed new 2-length pair). · **O(n²)/O(n²)** · **Why:** The +1 seeds 2-element pairs that don't yet count; they get promoted when a third element extends them. · **Wrong state:** Counting length-2 sequences in answer. · [link](https://leetcode.com/problems/arithmetic-slices-ii-subsequence/)

### Honorable mentions (bonus)
**132** Palindrome Partitioning II [DP-PALIN], **44** Wildcard Matching [DP-STR2D], **698** Partition K Subsets [DP-BITMASK], **410** Split Array Largest Sum [DP-BSEARCH], **847** Shortest Path Visiting All Nodes [DP-BITMASK + BFS] (also Graph #6).

### Space optimization reference

| Pattern | Full | Optimized | Technique |
|---|---|---|---|
| 1D linear DP | O(n) | O(1) | Two scalars |
| 2D string DP | O(mn) | O(min(m,n)) | Rolling row + scalar prev-diag |
| 0/1 knapsack | O(nW) | O(W) | Reverse iteration on capacity |
| Multi-dim knapsack | O(I·n·P) | O(n·P) | Roll over items |
| Stock state-machine | O(nk·2) | O(k) | Roll over days |
| Interval DP | O(n²) | — | Cannot reduce |
| Bitmask DP | O(2ⁿ·n) | — | Cannot reduce |
| Digit DP | O(D·states) | — | Memo only on non-tight |

---

# Part 3 — Tree Hard

## 3.1 The two questions to ask before any tree problem

1. **What does `dfs(node)` return?** (bottom-up info: scalar / tuple / list / histogram)
2. **What extra args does `dfs(node, ...)` carry down?** (top-down state: depth / running sum / max-seen-so-far)

These two axes give 4 archetypes; most Hard problems live in 1 or 2.

## 3.2 Recursion archetypes

| Tag | Archetype | When | Examples |
|---|---|---|---|
| **T-BOTTOM** | Pure bottom-up, return tuple | Answer needs both children resolved first | 124, 337, 968, 1373, 1339, 1530 |
| **T-TOP** | Pure top-down, pass accumulator | Answer depends on ancestors / depth | 1372, 987, 2458 (pass 2) |
| **T-REROOT** | Tree DP / rerooting (in-out, two passes) | Answer changes per root choice on unrooted tree | 834, 2458 |
| **T-MIXED** | Top-down + bottom-up combined | Need both ancestor state AND subtree aggregates | 968, 2458 |
| **T-MORRIS** | Morris traversal (O(1) space, in-order) | O(1) space asked; BST in-order property | 99 |
| **T-EULER** | Euler tour + segment tree / BIT | Subtree-as-range query / inversion-count flavor | 315, 1649, 493 |
| **T-LIFT** | Binary lifting (LCA / k-th ancestor) | Many queries on static tree | 1483 |

### The 543 → 124 → 834 progression (canonical)
| Problem | What you return | What you compute internally | Direction |
|---|---|---|---|
| 543 Diameter (medium) | `max_depth` | `left_depth + right_depth` updates global max | Bottom-up |
| **124 Max Path Sum** | best single arm `max(0, val + max(L, R))` | `val + L + R` updates global max | Bottom-up |
| **834 Sum of Distances** | (pass 1) subtree size | rerooting formula in pass 2 | Both |

**Rerooting formula:** `dist[child] = dist[parent] − size[child] + (n − size[child])`.

## 3.3 Constraint table

| n | Implication |
|---|---|
| ≤ 10³ | O(n²) DFS fine; brute LCA OK |
| ≤ 10⁴ | O(n log n) preferred |
| ≤ 10⁵ | Avoid O(n²); BIT/seg tree for inversions; iterative or Morris if skewed |
| ≤ 10⁶ | Mandatory iterative or Morris (recursion blows stack) |
| h = O(n) (skewed) | Recursion stack = n; prefer iterative |
| Many queries on static tree | Euler-tour-to-array → segment tree / BIT |
| n ≤ 5×10⁴, ancestor queries | Binary lifting O(n log n) prep, O(log n) query |

## 3.4 Top 20 — Tree Hard

> Format: **LC# — Title** [tag] · *Essence* · **Return signature** · **Insight** · **Direction & why** · **Pitfall** · `link`

### #1 — LC 124 · Binary Tree Maximum Path Sum [T-BOTTOM]
*Max path sum (any start/end, can bend once at any node).* · `dfs(node) -> int (best arm, ≥ 0)` with side-effect `global_max`. · **Insight:** Return single arm to parent (a path can bend once); locally test `val + L + R` for the bend at this node. · **Bottom-up** because the bend must be evaluated *after* both children. · **Pitfall:** missing `max(0, ...)` clamp; init `global_max = −∞` (handles all-negative). · [link](https://leetcode.com/problems/binary-tree-maximum-path-sum/)

### #2 — LC 834 · Sum of Distances in Tree ⭐ [T-REROOT]
*For each node, sum of distances to all others (unrooted tree).* · Pass 1: `subtree_size[v]`, `dist_sum[0]`. Pass 2: `dist_sum[child] = dist_sum[parent] − size[child] + (n − size[child])`. · **Insight:** Rerooting collapses naïve O(n²) BFS to O(n). · **Pass 1 bottom-up, pass 2 top-down.** · **Pitfall:** thinking O(n²) is fine for n = 3·10⁴. · [link](https://leetcode.com/problems/sum-of-distances-in-tree/)

### #3 — LC 297 · Serialize and Deserialize Binary Tree
*Lossless string ↔ tree.* · Pre-order DFS with `#` for null + delimiter. Deserialize with shared iterator. · **Insight:** Pre-order uniquely reconstructs when nulls are explicit. · **Pitfall:** multi-digit/negative values without delimiters; re-splitting at each level instead of an iterator. · [link](https://leetcode.com/problems/serialize-and-deserialize-binary-tree/)

### #4 — LC 968 · Binary Tree Cameras [T-BOTTOM, state machine]
*Min cameras s.t. every node is monitored.* · `dfs(node) -> {NOT_COVERED, COVERED, HAS_CAMERA}` (or 3-tuple of costs). · **Insight:** Defer cameras upward — leaf gets covered by its parent (parents dominate leaves in coverage count). · **Pitfall:** Root special case (no parent ⇒ if returns NOT_COVERED, add one). · [link](https://leetcode.com/problems/binary-tree-cameras/) [also Greedy #15]

### #5 — LC 337 · House Robber III [T-BOTTOM]
*Max non-adjacent sum in tree.* · `dfs(node) -> (rob, skip)` where `rob = val + skipL + skipR`, `skip = max(robL, skipL) + max(robR, skipR)`. · **Pitfall:** Using a HashMap memo on `node` (slower; tuple-return is O(1) extra per call). · [link](https://leetcode.com/problems/house-robber-iii/)

### #6 — LC 1373 · Maximum Sum BST in Binary Tree [T-BOTTOM, 4-tuple]
*Largest sum among all subtrees that are valid BSTs.* · `dfs(node) -> (is_bst, min_val, max_val, sum)`. Null returns `(true, +∞, −∞, 0)` so any node passes vacuously. Invalid → propagate `(false, …)`. · **Bottom-up** (BST validity needs full subtree ranges). · **Pitfall:** BST validity check that compares only `node.val > left.val` ignores deep descendants. · [link](https://leetcode.com/problems/maximum-sum-bst-in-binary-tree/)

### #7 — LC 99 · Recover BST [T-MORRIS, in-order]
*Two BST nodes were swapped; restore in-place.* · In-order traversal: track `prev`; at each inversion (`prev.val > cur.val`), set `first` = prev (only first time), always update `second` = cur. Swap their values. · **Morris** for O(1) space: thread predecessors. · **Pitfall:** Adjacent swap → only one inversion, so `second` must be updated at every inversion (not just the second). · [link](https://leetcode.com/problems/recover-binary-search-tree/)

### #8 — LC 987 · Vertical Order Traversal [T-TOP + global sort]
*Group nodes by column; ties by row, then value.* · `dfs(node, row, col)` collects `(col, row, val)`; sort all triples then group. · **Pitfall:** BFS gives row order free but can't tie-break by value within same (col, row). · [link](https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/)

### #9 — LC 1483 · Kth Ancestor [T-LIFT]
*Online k-th ancestor queries.* · `up[v][j] = up[up[v][j−1]][j−1]`. Query: decompose k in binary, jump powers of 2. LOG = 17 covers n ≤ 5·10⁴ but use 18 for safety. · **Pitfall:** Off-by-one on LOG. · [link](https://leetcode.com/problems/kth-ancestor-of-a-tree-node/)

### #10 — LC 1530 · Number of Good Leaf Nodes Pairs [T-BOTTOM, histogram merge]
*Count leaf pairs with shortest path ≤ d.* · `dfs(node) -> int[d+1]` histogram of leaf distances. At each internal: cross-multiply L × R for pairs; merge & shift +1. · **Pitfall:** Not pruning `> d` keeps cross-product cheap. · [link](https://leetcode.com/problems/number-of-good-leaf-nodes-pairs/)

### #11 — LC 2458 · Height After Subtree Removal Queries [T-MIXED]
*For each query node v: height of tree if v's subtree removed.* · Pass 1 bottom-up: `height[v]`. Pass 2 top-down: `dfs(node, depth, max_outside)` — for each child, push `max(max_outside, depth + height[other_child])`. Precomputes per-node answer in O(n+Q). · **Pitfall:** Re-running per query → O(nQ). · [link](https://leetcode.com/problems/height-of-binary-tree-after-subtree-removal-queries/)

### #12 — LC 1339 · Maximum Product of Splitted Binary Tree [T-BOTTOM, 2-pass]
*Max `t · (total − t)` mod 10⁹+7.* · Pass 1 sums total. Pass 2 returns subtree sums; `max_product = max(max_product, t * (total − t))`. · **Pitfall:** Apply mod only at the very end (compare on raw integers). · [link](https://leetcode.com/problems/maximum-product-of-splitted-binary-tree/)

### #13 — LC 1372 · Longest ZigZag Path [T-TOP, dual accumulators]
*Longest L-R-L-… path.* · `dfs(node, left_len, right_len)`: going left → child receives `(right_len + 1, 0)`; going right → `(0, left_len + 1)`. · **Pitfall:** Confusing arrival vs departure direction in the parameters. · [link](https://leetcode.com/problems/longest-zigzag-path-in-a-binary-tree/)

### #14 — LC 222 · Count Complete Tree Nodes (O(log² n))
*Count nodes in a complete binary tree.* · At each node compare leftmost depths; whichever side is "full" contributes `2^h` (incl. root); recurse the other side. · **O(log² n)** · **Pitfall:** O(n) traversal defeats purpose. · [link](https://leetcode.com/problems/count-complete-tree-nodes/)

### #15 — LC 685 · Redundant Connection II [Union-Find + case analysis]
*Directed tree + 1 extra edge: find the edge to remove.* · 3 cases: (a) some node has in-degree 2, no cycle ⇒ remove the second incoming; (b) in-degree-2 + cycle ⇒ remove the first incoming (the one *creating* the cycle); (c) no in-degree-2 but cycle ⇒ Union-Find finds the closing edge. · **Pitfall:** Removing wrong candidate in case (b). · [link](https://leetcode.com/problems/redundant-connection-ii/) [also Graph #18]

### #16 — LC 315 · Count of Smaller Numbers After Self [T-EULER / BIT]
*For each i: count of j > i with `nums[j] < nums[i]`.* · Process right→left; BIT (Fenwick) over coordinate-compressed values. `result[i] = bit.query(rank − 1); bit.update(rank, 1)`. · **Pitfall:** Skipping coordinate compression. · [link](https://leetcode.com/problems/count-of-smaller-numbers-after-self/)

### #17 — LC 1649 · Create Sorted Array Through Instructions [T-EULER / BIT]
*Cost = `min(#smaller, #greater)` already inserted.* · BIT over values; per element: `smaller = bit.query(rank−1)`, `larger = i − bit.query(rank)`; `cost += min(smaller, larger)`. · **Pitfall:** Modulo applied to mins (apply only to final sum). · [link](https://leetcode.com/problems/create-sorted-array-through-instructions/)

### #18 — LC 145 · Iterative Postorder [T-MORRIS / iterative]
*Postorder without recursion.* · Trick: do reverse-pre-order (root → right → left) and reverse the output. · O(1)-space Morris postorder is more involved. · **Pitfall:** Two-stack approach uses O(n). · [link](https://leetcode.com/problems/binary-tree-postorder-traversal/)

### #19 — LC 117 · Populating Next Right Pointers II
*Set `next` per node, O(1) extra space.* · Use level k's `next` chain to build level k+1 with a dummy head and tail pointer. · **Pitfall:** Forgetting to reset dummy/tail per level. · [link](https://leetcode.com/problems/populating-next-right-pointers-in-each-node-ii/)

### #20 — LC 493 · Reverse Pairs [merge-sort tree-shaped recursion]
*Count `(i, j)` with `i < j` and `nums[i] > 2·nums[j]`.* · Modified merge-sort: during merge, two-pointer count cross-pairs first (separate pass), then standard merge. · **O(n log n)/O(n)** · **Pitfall:** Interleaving counting and merging breaks sortedness. · [link](https://leetcode.com/problems/reverse-pairs/)

---

# Part 4 — Graph Hard

## 4.1 Common Graph Patterns

| Tag | Pattern | When | Examples |
|---|---|---|---|
| **GR-BFS** | BFS unweighted shortest path | Edges all cost 1 | 815, 1192 (DFS variant) |
| **GR-MULTI-BFS** | Multi-source BFS | Multiple equally valid starts | 847 |
| **GR-01-BFS** | 0-1 BFS (deque) | Edges cost 0 or 1 | 1263 |
| **GR-DIJKSTRA** | Dijkstra (heap) | Non-negative weighted SSSP | 1514, 1976, 882, 1631, 778, 1928 |
| **GR-DIJKSTRA-MAX** | Max-heap Dijkstra | Maximize multiplicative path metric | 1514 |
| **GR-DIJKSTRA-MINIMAX** | Minimax Dijkstra | `cost = max(seen, edge_w)` | 1631, 778 |
| **GR-DIJKSTRA-2D** | Dijkstra with augmented state | Extra dimension (hops, time, keys) | 787, 1928, 864 |
| **GR-DIJKSTRA-COUNT** | Dijkstra + path counting | Count shortest paths | 1976 |
| **GR-BF** | Bellman-Ford / SPFA | Negative weights or k-edge constraint | 787 |
| **GR-TOPO** | Topological sort + DP on DAG | DAG ordering / cycle detection | 269, 1857 |
| **GR-TARJAN** | Tarjan bridges/articulations | Single-failure analysis | 1192 |
| **GR-EULER** | Eulerian path (Hierholzer) | Use every edge exactly once | 332 |
| **GR-UF** | Union-Find (incremental connectivity) | Online merges, components, MST | 924, 685, 778, 1168, 2076 |
| **GR-MST** | MST (Kruskal/Prim) + virtual node trick | "Connect or stand alone" | 1168 |
| **GR-BITMASK-BFS** | Bitmask BFS over (node, mask) | V ≤ 20 + "visit all" | 847, 864 |
| **GR-BITMASK-DP** | Bitmask DP on bipartite | Cover smaller side | 1595 |
| **GR-IMPLICIT** | Implicit graph modeling (states as nodes) | Problem doesn't say "graph" | 787, 815, 864, 1263, 943 |

## 4.2 Decision tree

```
Unweighted (cost-1 edges)?
  → BFS  [815, 1192-DFS]
  → V ≤ 20 & "visit all"? → Bitmask BFS  [847, 864]

Weighted, NEGATIVE edges?
  → Bellman-Ford O(V·E)
  → k-edge constraint? → BF with snapshot, exactly k+1 iterations  [787]

Weighted, non-negative?
  Bottleneck (minimax)?    → Dijkstra cost = max(seen, w)  [1631, 778]
  Multiplicative?          → Max-heap Dijkstra  [1514]
  Extra state dim?         → Dijkstra on (node, dim)  [787, 864, 1928]
  Count of shortest paths? → Dijkstra + count[]  [1976]
  Plain SSSP?              → Dijkstra heap  [882, 1514]

DAG structure?  → Topological sort + DP  [269, 1857]
Bridges/cuts?   → Tarjan disc/low  [1192]
Eulerian path?  → Hierholzer (post-order DFS, reverse output)  [332]
Connectivity / MST? → Union-Find / Kruskal  [924, 685, 1168]
Online queries with constraints? → UF with pre-validation  [2076]
```

## 4.3 Constraint table

| Constraint | Algorithm | Why |
|---|---|---|
| V ≤ 20 + "visit all" | Bitmask + BFS/DP | 2²⁰ ≈ 10⁶ states |
| V ≤ 500, many APSP queries | Floyd-Warshall O(V³) | Precompute |
| V ≤ 10⁴, E ≤ 10⁵ | Dijkstra heap O((V+E) log V) | Sweet spot |
| V ≤ 10⁵, sparse | Dijkstra heap; avoid O(V²) | — |
| Negative weights | Bellman-Ford O(V·E) | Dijkstra breaks |
| k-edge / k-stop constraint | BF, exactly k+1 iters with snapshot | Iteration count = max hops |
| Offline edge additions in reverse | UF in reverse | Add → union; query |
| Static graph + many connectivity queries | UF + path compression | O(α) per query |
| Bridges / articulation | Tarjan O(V+E) | DFS low-link |
| Eulerian path (directed) | Hierholzer O(E) | Post-order DFS, reverse |
| Bipartite cover w/ small side | Bitmask DP O(m · 2ⁿ) | n ≤ 12 |

## 4.4 Top 20 — Graph Hard

> Format: **LC# — Title** [tag] · *Essence* · **Insight (incl. implicit-graph framing)** · **State** · **Why simpler fails** · **Backend** · `link`

### #1 — LC 269 · Alien Dictionary [GR-TOPO, GR-IMPLICIT]
*Infer char ordering from sorted word list; detect contradictions.* · Build edges from first differing position of consecutive words. Kahn's BFS topo. Cycle ⇒ "". Also handle "prefix-after-longer" invalid case. · State: char (≤ 26) + adjacency. · **Why simpler fails:** Sorting needs the alphabet first — the very thing being inferred. · **Backend:** Maven/npm dependency resolution. · [link](https://leetcode.com/problems/alien-dictionary/)

### #2 — LC 1857 · Largest Color Value in a Directed Graph [GR-TOPO]
*Path maxing one color's count; −1 if cycle.* · `dp[v][c]` = max occurrences of color c on any path ending at v. Process in topo order; propagate `dp[u][c] + (color[v] == c)`. · **O((V+E)·26)** · **Why simpler fails:** Plain BFS without topo order processes a node before all incoming paths are settled. · **Backend:** Pipeline-stage profiling — longest run of "CPU-bound" stages. · [link](https://leetcode.com/problems/largest-color-value-in-a-directed-graph/)

### #3 — LC 1192 · Critical Connections [GR-TARJAN]
*Bridges of an undirected graph.* · Tarjan: `disc[v]` = discovery time, `low[v]` = lowest disc reachable via subtree back-edges. Bridge iff `low[child] > disc[u]`. · **O(V+E)** · **Why simpler fails:** Brute (remove-and-recheck) is O(E·(V+E)). · **Backend:** SPOFs in service topology. · [link](https://leetcode.com/problems/critical-connections-in-a-network/)

### #4 — LC 332 · Reconstruct Itinerary [GR-EULER]
*Use every ticket once; lex-smallest path from JFK.* · Hierholzer: sort tickets reverse-lex per origin; DFS — append airport to result *post-order* (after all departures consumed); reverse result. · **O(E log E)** · **Why simpler fails:** Naïve backtrack is O(E!). · **Backend:** Event sourcing / canonical log replay. · [link](https://leetcode.com/problems/reconstruct-itinerary/)

### #5 — LC 787 · Cheapest Flights Within K Stops [GR-BF, GR-DIJKSTRA-2D]
*Min cost ≤ k stops.* · Bellman-Ford with k+1 iterations, **using a snapshot** of dist to prevent multi-hop chaining within one pass. Or Dijkstra on `(cost, node, stops)`. · **BF: O(k·E), Dijkstra: O(k·E log)** · **Why simpler fails:** Plain Dijkstra ignores hop count. · **Backend:** Service-mesh routing under TTL/hop budget; gRPC deadline propagation. · [link](https://leetcode.com/problems/cheapest-flights-within-k-stops/)

### #6 — LC 847 · Shortest Path Visiting All Nodes [GR-BITMASK-BFS, GR-MULTI-BFS]
*Min steps to visit all nodes (revisits allowed).* · BFS over `(node, mask)`; multi-source: start from every node simultaneously. Goal: `mask == (1<<N) − 1`. · **O(N · 2ᴺ)** · **Why simpler fails:** Plain BFS on nodes can't distinguish revisits with different visited sets. · **Backend:** Distributed health-check probe sequencing. · [link](https://leetcode.com/problems/shortest-path-visiting-all-nodes/)

### #7 — LC 864 · Shortest Path to Get All Keys [GR-BITMASK-BFS, grid]
*Grid; collect all keys, navigate locks.* · State `(r, c, key_mask)`. Lock-gates filter transitions. Revisiting a cell with a new key set is a *valid new state*. · **O(R·C·2ᴷ)** · **Backend:** Multi-stage authorization flow (sequential vault unlocks). · [link](https://leetcode.com/problems/shortest-path-to-get-all-keys/)

### #8 — LC 1976 · Number of Ways to Arrive at Destination [GR-DIJKSTRA-COUNT]
*Count shortest paths mod 10⁹+7.* · Augment Dijkstra with `count[]`. Equal new dist → `count[neighbor] += count[current]`; strictly shorter → reset `count[neighbor] = count[current]`. · **O((V+E) log V)** · **Backend:** ECMP path enumeration. · [link](https://leetcode.com/problems/number-of-ways-to-arrive-at-destination/)

### #9 — LC 1631 · Path With Minimum Effort [GR-DIJKSTRA-MINIMAX, BS+BFS]
*Grid path minimizing max consecutive-cell diff.* · Modified Dijkstra: cost(path) = max edge; relax with `new_effort = max(cur, |Δh|)`. Or binary search on answer + BFS feasibility. · **O(RC log RC)** · **Why simpler fails:** Sum-cost Dijkstra ≠ minimax. · **Backend:** Bandwidth bottleneck (max-min capacity path). · [link](https://leetcode.com/problems/path-with-minimum-effort/)

### #10 — LC 778 · Swim in Rising Water [GR-DIJKSTRA-MINIMAX, GR-UF]
*Min t s.t. cells ≤ t connect (0,0) and (n−1,n−1).* · Three approaches: minimax Dijkstra; binary-search-t + BFS; **Union-Find: process cells in elevation order, union adjacent already-flooded; early-exit when source≡sink**. · **O(n²·α)** for UF · **Backend:** Canary-rollout threshold for connectivity. · [link](https://leetcode.com/problems/swim-in-rising-water/)

### #11 — LC 1928 · Minimum Cost in Time [GR-DIJKSTRA-2D]
*Min passing-fee with travel time ≤ maxTime.* · `dp[t][v]` = min fee to be at v at exactly time t — relax all edges per time step. Or Dijkstra on `(cost, time, node)` pruning `time > maxTime`. · **O(maxTime · E)** · **Backend:** SLO-constrained routing (min cost under latency budget). · [link](https://leetcode.com/problems/minimum-cost-to-reach-destination-in-time/)

### #12 — LC 1514 · Path with Maximum Probability [GR-DIJKSTRA-MAX]
*Max product of edge probabilities.* · Max-heap Dijkstra (probabilities ∈ (0,1] only decrease ⇒ greedy settle valid). · **O((V+E) log V)** · **Backend:** Reliability-aware routing. · [link](https://leetcode.com/problems/path-with-maximum-probability/)

### #13 — LC 882 · Reachable Nodes In Subdivided Graph [GR-DIJKSTRA, GR-IMPLICIT]
*Count reachable nodes (incl. virtual subdivision nodes) within `maxMoves`.* · Dijkstra on **original** graph with edge weight = `cnt + 1` (don't expand). For each edge `[u, v, cnt]`: virtual reach from u = `min(cnt, max(0, maxMoves − dist[u]))`; analogous from v; total = `min(cnt, sum)`. · **Why simpler fails:** Expanding virtual nodes blows up to millions. · **Backend:** Network-segment reachability under hop budget. · [link](https://leetcode.com/problems/reachable-nodes-in-subdivided-graph/)

### #14 — LC 815 · Bus Routes [GR-BFS, GR-IMPLICIT]
*Min bus rides from src to dst stop.* · **Modeling insight:** stops ↔ routes hypergraph. Build `stop → [route_ids]`. BFS on stops; from each stop board any *unvisited* route → in 1 ride visit all stops on that route. Track visited stops AND routes. · **O(L)** · **Why simpler fails:** Stop-to-stop expansion is O(route_size²) per route — quadratic blowup. · **Backend:** Service mesh hop minimization across team boundaries. · [link](https://leetcode.com/problems/bus-routes/)

### #15 — LC 1263 · Min Moves to Move Box [GR-01-BFS, GR-IMPLICIT]
*Push box to target on grid; player repositions free.* · State `(box_pos, player_pos)`. Push = cost 1, player walk = cost 0. **0-1 BFS (deque):** push → back; player moves → front. Inner BFS validates player reachability for each push. · **O((RC)²)** · **Backend:** Two-phase deployment — operator (free moves) repositions before each shard move (expensive). · [link](https://leetcode.com/problems/minimum-moves-to-move-a-box-to-their-target-location/)

### #16 — LC 1168 · Optimize Water Distribution [GR-MST]
*Wells per house OR pipes between houses; minimize total.* · **Virtual node 0**: edges `(0, i, wells[i−1])`. Now Kruskal MST on n+1 nodes over wells + pipes. · **O(E log E)** · **Backend:** Provisioning — each pod gets its own DB (well) or shares via network (pipe). · [link](https://leetcode.com/problems/optimize-water-distribution-in-a-village/)

### #17 — LC 924 · Minimize Malware Spread [GR-UF]
*Remove one initially-infected node to minimize total infected.* · UF for components. For each component, count initial-infected nodes inside. Removing v saves `size(comp(v))` only if v is the **sole** initial-infected in its component (otherwise others spread). Tie-break by smallest index. · **Why simpler fails:** BFS connectivity is fine but you still need cross-reference; the *correctness criterion* is the trick. · **Backend:** Blast-radius-minimizing isolation in incident response. · [link](https://leetcode.com/problems/minimize-malware-spread/)

### #18 — LC 685 · Redundant Connection II [GR-UF, directed]
*Directed tree + 1 edge; find the edge to remove.* · 3-case analysis (see Tree #15). · **Backend:** Raft/Paxos topology repair. · [link](https://leetcode.com/problems/redundant-connection-ii/)

### #19 — LC 1595 · Min Cost to Connect Two Groups of Points [GR-BITMASK-DP, bipartite]
*Every group-1 point connects to ≥1 group-2 point and vice versa; min total.* · Bitmask DP over the *smaller* group: `dp[i][mask]` = min cost after assigning first i group-1 nodes; mask = covered group-2 nodes. Precompute `minCost[j]` = cheapest group-1 connection to group-2 point j (used to cover leftover group-2). · **O(m·n·2ⁿ)** · **Why simpler fails:** Hungarian gives perfect matching (one-to-one), not one-to-many w/ full coverage. · **Backend:** Multi-region DC-to-edge assignment under coverage constraint. · [link](https://leetcode.com/problems/minimum-cost-to-connect-two-groups-of-points/)

### #20 — LC 2076 · Process Restricted Friend Requests [GR-UF, online]
*Online unions subject to "these two cannot ever be in the same group" restrictions.* · For each request `(u,v)`: find roots; if same → accept; else scan restrictions — if any `(x,y)` has `find(x)` and `find(y)` ∈ {root_u, root_v} (one each) → reject. Else union. **Pre-validate ⇒ no rollback needed.** · **O(Q·R·α)** · **Backend:** RBAC group merges with separation-of-duties enforcement. · [link](https://leetcode.com/problems/process-restricted-friend-requests/)

### Common bugs

| Bug | Where | Fix |
|---|---|---|
| BF without snapshot | 787 | Copy `dist` before each iteration |
| Bitmask BFS revisits | 847, 864 | Track `(node, mask)`, not just node |
| Tarjan parent-edge confusion | 1192 | Pass parent edge ID (multi-edges) |
| Min-effort using sum cost | 1631, 778 | Priority key = `max(seen, edge)` |
| 1857 missing self-color +1 | 1857 | `dp[v][color[v]] = max(..., +1)` at init |
| 269 invalid prefix | 269 | Detect `word[i+1]` is a strict prefix of `word[i]` ⇒ `""` |
| 2076 missing same-group fast accept | 2076 | `if find(u)==find(v): accept` early |

---

# Appendix A — Cross-Cutting Patterns

These are the highest-leverage observations: the *same idea* shows up across categories. Internalizing them lets you switch toolkits quickly.

### A.1 Bitmask state (n ≤ 20) — DP, BFS, or both

Whenever `n ≤ 20` and the problem says "all", "every", "visit all", "assign all", or "subset", reach for bitmask state.

| Variant | Where | Key |
|---|---|---|
| Pure subset DP | DP-BITMASK (943, 691, 698, 1595) | `dp[mask]` or `dp[mask][last]` |
| BFS on (node, mask) | 847, 864 | shortest path with all-visited goal |
| Bitmask + BFS hybrid | 847, 943 | unweighted ⇒ BFS; weighted/optimization ⇒ DP |
| Bitmask DP on bipartite | 1595 | DP over the *smaller* side |

Crucial insight: 943 (DP-BITMASK) and 847 (GR-BITMASK-BFS) have *the same state space* — the difference is unweighted (BFS) vs maximizing-overlap (DP).

### A.2 Augmented-state shortest path

When a single dimension (just `node`) isn't enough, add another:

| Extra dim | Where | Why |
|---|---|---|
| `mask` of visited nodes | 847, 864 | "visit all" goal |
| `stops_used` | 787 | hop-count constraint |
| `time_so_far` | 1928 | SLO budget |
| `key_mask` | 864 | inventory acquisition |
| `last_jump` | 403 (DP-DAG) | depends on prior step |
| `transactions_left, holding` | 188 | state machine over a sequence |

The pattern: when greedy/standard Dijkstra is "wrong" because it commits to a node prematurely, **the missing piece is a state dimension**.

### A.3 "Last operation" / "what arrives last" reversal trick

Several Hard problems are solved by reversing the natural temporal direction:

| Problem | Natural | Reversed |
|---|---|---|
| 312 Burst Balloons | first burst | "**last** to burst" — neighbors are still the boundaries |
| 936 Stamping the Sequence | which stamp first? | unstamp from target backward |
| 145 Postorder iterative | post-order | reverse pre-order then reverse output |
| 1192 Tarjan back-edge | which edges are bridges? | which edges go to ancestors via subtree? |

Whenever forward composition makes substructure messy, ask: *what does reversing the order make independent?*

### A.4 Monotonic stack / sorted set (heap with arbitrary delete)

| Where | Use |
|---|---|
| 218 Skyline | sorted multiset / heap-with-lazy-delete (active heights) |
| 1606 Servers | TreeSet for `ceiling(i % k)` |
| 1851 Min interval per query | min-heap with lazy eviction by right endpoint |
| 1834 SJF | min-heap on (proc_time, idx) |
| 1717 Substring removal | counter "stack" |

The unifying property: O(log n) **arbitrary deletion** or **lower_bound query** — heaps alone aren't enough.

### A.5 Exchange argument as the universal greedy proof tool

Every greedy correctness proof reduces to: *for any pair of adjacent items A, B, swapping to B, A doesn't improve the objective ⇒ a global comparator can be derived.*

| Problem | The pairwise compare |
|---|---|
| 1665 | `cost_A − min_A < cost_B − min_B` |
| 354 (LIS sort) | width asc, height **desc** for ties |
| 502 IPO | profit (in current capital tier) |
| 871, 630 | regret heap |

Whenever you can write down the pairwise comparator, you have a sort-based greedy.

### A.6 Two-pass / in-out DFS (rerooting)

| Where | Pass 1 | Pass 2 |
|---|---|---|
| 834 Sum of Distances | subtree sizes + dist_sum at root | reroot via the formula |
| 2458 Height after subtree removal | subtree heights | "max height outside" propagated down |
| 543/124 (within bottom-up) | child returns | parent computes locally |
| 968 Cameras | child states | parent decides (mixed) |

The pattern: **first DFS gathers subtree info; second pushes "outside" info down**, combining.

### A.7 Union-Find as a backend invariant

| Where | What it models |
|---|---|
| 765 | Permutation cycle decomposition |
| 924 | Component sizes for blast-radius |
| 1168 | MST + virtual node |
| 685 | Directed tree + case analysis |
| 778 | Connectivity under threshold (offline-style) |
| 2076 | Online merges + pre-validation |

For backend work: UF *is* the data structure for "consistent hashing rebalance", "shard migration cost", "cluster connectivity under failures". Every UF problem has a near-direct backend interpretation.

### A.8 Binary search on the answer

| Where | Why |
|---|---|
| 2071, 1235, 410 (DP), 778 | Monotone feasibility |
| 1631 (alt approach) | Same |
| Patience-sort LIS (354) | Binary search inside DP transition |

If the answer is a number/threshold and the feasibility check is much cheaper than the optimization, binary-search-the-answer is almost always the right move.

### A.9 "Bitmask BFS = Bitmask DP" duality

When edges are unit-cost: BFS over `(node, mask)` (847).
When you maximize/minimize an additive metric: DP over `(mask, last)` (943).
Same state space; different answer-extraction.

### A.10 Implicit graph modeling

The hardest "graph" problems don't say "graph":
- 815 (stops + routes) → BFS on hypergraph
- 864 (player + keys) → state graph
- 1263 (box + player) → 0-1 BFS
- 269 (chars + ordering) → topo
- 943 (words + overlaps) → TSP DP
- 403 (stones + last_jump) → DP on DAG

Recognition: when transitions between *configurations* obey rules, configurations are nodes. Then ask: weighted? cycles? extra dim?

---

# Appendix B — Backend-Relevance Map

| Backend concept | Algorithm/problem |
|---|---|
| **Token-bucket / rate limiting** | 871 (regret heap), 1675 (adaptive limiter) |
| **CPU/job scheduling (EDF, SJF)** | 630, 1834, 1235 |
| **Load balancer simulation** | 1606 (round-robin + sorted set) |
| **Service mesh routing** | 787 (TTL), 1631/1928 (SLO), 1514 (reliability) |
| **Service topology SPOFs** | 1192 (bridges) |
| **Dependency resolution (Maven, npm)** | 269, 1857 |
| **Consistent-hash rebalancing** | 765 (cycle decomposition) |
| **Incident blast-radius** | 924 (component analysis) |
| **Raft/Paxos topology repair** | 685 (directed tree + extra edge) |
| **MST infrastructure provisioning** | 1168 (virtual node) |
| **Multi-stage auth flows** | 864 (key-mask BFS) |
| **CDN edge / multi-region DC assignment** | 1595 (bipartite bitmask) |
| **RBAC group merges with separation of duties** | 2076 |
| **ECMP path enumeration** | 1976 |
| **Two-phase deployments / shard migration** | 1263 (0-1 BFS) |
| **Min-monitoring probes / alert coverage** | 968 |
| **Time-windowed metric queries / SLA lookup** | 1851, 218 |
| **Event sourcing / canonical replay** | 332 (Eulerian) |
| **Log template reconstruction** | 936 (reverse stamping) |
| **Sequential payment pre-funding** | 1665 |
| **Phased CapEx infra rollout** | 502 |

---

# Appendix C — Constraint-to-Algorithm Cheatsheet (Universal)

```
n ≤ 12             ⇒ Brute permutations (12! ≈ 5·10⁸ borderline) or bitmask
n ≤ 20             ⇒ Bitmask DP / bitmask BFS — 2ⁿ states feasible
n ≤ 100            ⇒ O(n³) interval DP / Floyd-Warshall
n ≤ 500            ⇒ O(n³) tight; O(n²) DP comfortable
n ≤ 1000           ⇒ O(n²) DP comfortable
n ≤ 10⁴            ⇒ O(n log n) preferred; O(n²) only with small constant
n ≤ 10⁵            ⇒ O(n log n): heap, segment tree, BIT, monotonic queue, DP+bsearch
n ≤ 10⁶            ⇒ O(n) or O(n log log n); avoid recursion (stack); Morris if tree
n ≤ 10⁹            ⇒ Matrix exponentiation; closed form; digit DP

V ≤ 500              ⇒ Floyd-Warshall O(V³) for APSP
V ≤ 10⁴, E ≤ 10⁵     ⇒ Dijkstra heap
V ≤ 20 + "visit all" ⇒ Bitmask + BFS/DP

digits ≤ 18 + "count integers ≤ N"  ⇒ Digit DP
"lex smallest/largest"               ⇒ Monotonic stack greedy
"non-overlapping intervals"          ⇒ Sort by end + bsearch DP / sweep + heap
"min total to combine pairwise"      ⇒ Huffman (min-heap)
"min swaps to permute"               ⇒ Cycle decomposition (UF)
"every interval covers ≥ k points"   ⇒ Sort + greedy rightmost picks
"answer is a count, monotone feasibility" ⇒ Binary-search-the-answer
"product of edge metrics" / "probability" ⇒ Max-heap Dijkstra (or log-transform)
"path's max edge is the cost"        ⇒ Minimax Dijkstra / UF on sorted edges
```

---

# Appendix D — How to read the gist file

`pattern_gists.md` (separate file) is the running, living memory we update together. Format per pattern entry:

```
### Pattern: <TAG> — <name>
- Trigger: <when to reach for it>
- State / Sort key / Recurrence: <one-line>
- Why it works: <one-line proof>
- Pitfall: <one-line>
- Problems solved: <LC numbers>
- Notes from <date>: <anything you learned solving it>
```

Workflow:
1. **Before** attempting a problem, read its entry in this runbook.
2. **After** solving (or being stuck), open `pattern_gists.md` and update the relevant pattern's "Notes". Add new patterns if you discover one.
3. **When cross-questioning**, ping me: "Quiz me on G-REGRET" / "What's the wrong state for LC 546?" — I'll riff off the gist file plus the runbook.

---

*This runbook is a living document. As we work through problems together, the gist file grows; the runbook itself can be amended for new patterns or sharper insights.*

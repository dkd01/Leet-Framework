# Pattern Gists — Living Companion to RUNBOOK.md

This file is a *living* notebook of pattern-level intuition. Update it after every Hard problem you solve.

**How to use**
1. Before attempting a problem, read its entry in `RUNBOOK.md`.
2. After solving (or being stuck), open this file and update the relevant pattern's `Notes from <date>`.
3. If you discover a sub-pattern not listed here, add a new section using the same template.
4. For cross-questioning, say: "Quiz me on G-REGRET" or "What's the wrong state for LC 546?" — I'll use this file plus the runbook.

**Gist template** (copy this when adding new patterns)

```
### Pattern: <TAG> — <name>
- Trigger: <when to reach for it>
- State / Sort key / Recurrence: <one-line>
- Why it works: <one-line proof / exchange argument / invariant>
- Pitfall: <one-line>
- Problems solved: <LC numbers>
- Notes from <YYYY-MM-DD>: <what you learned solving it>
```

---

## Part 1 — Greedy Hard

### Pattern: G-REGRET — Regret / Replacement Heap
- Trigger: "Pick k items, decisions are reversible later, and a better item arrives" — scheduling, hiring, K-th picks where you can swap out the worst already-chosen item.
- State / Sort key / Recurrence: Sort events by deadline/time; maintain a min-heap of accepted items; when a new item beats the heap's min, pop and push.
- Why it works: At any prefix, the heap holds the optimal set among items seen so far; swapping only happens when it strictly improves the objective (exchange argument).
- Pitfall: Forgetting to also enforce the *primary* feasibility constraint (e.g., deadline) before considering replacement.
- Problems solved: 630, 1383, 502
- Notes from <date>: <fill in after solving>

### Pattern: G-SORT-HEAP — Sort + Priority Queue (deadline / cost / arrival)
- Trigger: Two-axis problem where one axis is best handled by sorting, the other by a heap (e.g., sort by start, heap by end).
- State / Sort key / Recurrence: Sort by axis A; iterate; push relevant axis-B value into heap; pop when an invariant breaks.
- Why it works: Sorting fixes one dimension's order; the heap maintains the optimal frontier on the other.
- Pitfall: Mixing up which axis goes into the heap (min vs max) — usually the one you'd want to discard first.
- Problems solved: 1942, 1834, 1851
- Notes from <date>:

### Pattern: G-COVER — Greedy Interval / Range Cover
- Trigger: Cover a line/range with fewest items, or schedule max non-overlapping intervals.
- State / Sort key / Recurrence: Sort by start; for each uncovered point, pick the interval that starts ≤ point and reaches farthest right.
- Why it works: Choosing the farthest-reaching feasible interval never makes future coverage worse (exchange argument).
- Pitfall: Off-by-one on inclusive/exclusive endpoints; failing when no interval covers a gap.
- Problems solved: 1326, 757, 1024
- Notes from <date>:

### Pattern: G-SWEEP — Line Sweep / Difference Array
- Trigger: Many range updates / overlapping events; need count, max, or feasibility at every point.
- State / Sort key / Recurrence: Build (start, +1) and (end+1, −1) events; sort; prefix-sum sweep.
- Why it works: Linearity — each event's contribution is local; sweep aggregates them in O(n log n).
- Pitfall: Forgetting end+1 (vs end), or sorting starts and ends together with wrong tie-break.
- Problems solved: 1851, 218, 1326
- Notes from <date>:

### Pattern: G-2PASS — Two-Pass Greedy (left then right)
- Trigger: Each element's answer depends on both neighbors; one-pass greedy is asymmetric.
- State / Sort key / Recurrence: Left-to-right pass enforces one constraint; right-to-left pass enforces the other; combine via max/sum.
- Why it works: Each pass is locally optimal under one direction; combining yields a value satisfying both constraints simultaneously.
- Pitfall: Combining via wrong operator (max vs sum vs min) or only running one pass.
- Problems solved: 135, 42, 134
- Notes from <date>:

### Pattern: G-EXCHANGE — Custom Comparator via Exchange Argument
- Trigger: Order matters and "what's the right sort?" is non-obvious — concatenation, scheduling cost, ratios.
- State / Sort key / Recurrence: For two items a, b, prefer a before b iff combine(a,b) < combine(b,a); use that as comparator.
- Why it works: Pairwise optimality + transitivity ⇒ globally optimal order.
- Pitfall: Comparator not transitive (then sort is undefined behavior); integer overflow on combine.
- Problems solved: 179, 502, 1665
- Notes from <date>:

### Pattern: G-BS-FEASIBILITY — Binary Search on the Answer + Greedy Check
- Trigger: "Find the min/max X such that we can do Y" with a monotone feasibility predicate.
- State / Sort key / Recurrence: Binary-search X; write a greedy `feasible(X)` — usually O(n).
- Why it works: Feasibility is monotone in X; binary search converges in log(range).
- Pitfall: The greedy check is wrong (not actually optimal under fixed X); off-by-one on bounds.
- Problems solved: 1231, 1011, 410
- Notes from <date>:

### Pattern: G-STACK — Monotonic Stack Greedy
- Trigger: "Smallest/largest subsequence" / "remove K digits" / "next greater" — local removal decision based on stack top.
- State / Sort key / Recurrence: For each element, pop while stack-top "loses" to current and you can still afford to pop.
- Why it works: A popped element will never re-enter the optimal answer because a strictly better predecessor is now in place.
- Pitfall: Forgetting the "can still afford to pop" budget (k removals left, or future-occurrence constraints).
- Problems solved: 321, 316, 1081, 402
- Notes from <date>:

### Pattern: G-TREE — Greedy on Tree (post-order propagation)
- Trigger: Tree problem where each node's decision is local + a single value bubbled up from children.
- State / Sort key / Recurrence: DFS; child returns a "deficit" / "state" / "depth"; parent combines and decides.
- Why it works: Each subtree is independent; locally optimal child decisions compose into globally optimal.
- Pitfall: Returning the wrong abstraction (e.g., raw count vs. signed deficit); double-counting at root.
- Problems solved: 968, 979, 834
- Notes from <date>:

### Pattern: G-HUFFMAN — Repeated Min-Pair Merging
- Trigger: Build optimal-cost merge tree; repeatedly combine two cheapest items.
- State / Sort key / Recurrence: Min-heap of weights; pop two, push their sum, accumulate cost.
- Why it works: Two smallest weights must sit at the deepest level of the optimal tree (exchange argument on depth × weight).
- Pitfall: Variants that *don't* satisfy the exchange property (e.g., k-ary with non-multiple count needing dummies).
- Problems solved: 1000, 1167, 1199
- Notes from <date>:

### Pattern: G-CYCLE — Cyclic / Modular Greedy
- Trigger: Circular arrays, gas station, rotating choices.
- State / Sort key / Recurrence: One linear pass with a running total; when total goes negative, reset start to next index.
- Why it works: If sum total ≥ 0, the reset point is provably the unique valid start.
- Pitfall: Not checking the global feasibility condition (sum ≥ 0) before returning.
- Problems solved: 134, 918
- Notes from <date>:

---

## Part 2 — DP Hard

### Pattern: DP-STR2D — 2-D String DP (edit distance / LCS family)
- Trigger: Two strings, transform/match/align with insert/delete/replace.
- State / Sort key / Recurrence: dp[i][j] = answer over s[:i], t[:j]; transition from (i−1,j), (i,j−1), (i−1,j−1).
- Why it works: Optimal substructure — last operation partitions the problem.
- Pitfall: Wrong base case for empty strings; forgetting one of the three transitions.
- Problems solved: 72, 44, 10, 115, 87
- Notes from <date>:

### Pattern: DP-INTERVAL — 1-D Interval DP (length-major iteration)
- Trigger: "Last to do" or "last to merge" inside a range; answer for [i,j] depends on splits k in (i,j).
- State / Sort key / Recurrence: dp[i][j] = best over [i,j]; iterate by length; dp[i][j] = min/max over k of dp[i][k−1] + dp[k+1][j] + cost.
- Why it works: Picking the *last* element to act on cleanly splits the interval into independent sub-intervals.
- Pitfall: Choosing "first to do" instead of "last to do" — sub-intervals stop being independent.
- Problems solved: 312, 1547, 1000
- Notes from <date>:

### Pattern: DP-INTERVAL-3D — Interval DP with extra dimension
- Trigger: Interval DP where the cost of merging depends on what's *adjacent* (boxes, sticks with same color).
- State / Sort key / Recurrence: dp[i][j][k] where k tracks adjacent same-color count or similar; transition includes "merge now" vs "delay".
- Why it works: The extra dim captures the only info from outside [i,j] that affects [i,j]'s cost.
- Pitfall: Forgetting to include k in the recurrence's split case; memo key collisions.
- Problems solved: 546, 664, 1547
- Notes from <date>:

### Pattern: DP-BITMASK — Bitmask DP (subset state)
- Trigger: n ≤ 20 ish; assignment / TSP / "visit all" / pair-up problems.
- State / Sort key / Recurrence: dp[mask] (or dp[mask][i]) = best to reach subset `mask` (ending at i); transition adds one bit.
- Why it works: 2^n subsets cover the full state space; transitions are local in the "add one element" sense.
- Pitfall: Iteration order — must process masks in increasing popcount or by mask value.
- Problems solved: 943, 847, 1125, 1986, 1681
- Notes from <date>:

### Pattern: DP-DIGIT — Digit DP
- Trigger: Count / sum numbers in [L, R] with a digit-level property.
- State / Sort key / Recurrence: dp[pos][tight][state] where state is what you're tracking (sum mod k, last digit, mask of digits seen).
- Why it works: Digits are independent given (tight, state); memoize over the non-tight path.
- Pitfall: Forgetting the "tight" flag, or memoizing tight states (incorrect — they're position-specific).
- Problems solved: 233, 902, 1012, 600
- Notes from <date>:

### Pattern: DP-STATE-MACHINE — Multi-State DP
- Trigger: Each position has a few discrete "modes" (holding/not, cooldown, k transactions left).
- State / Sort key / Recurrence: dp[i][state] = best at position i in mode `state`; transitions are explicit state graph.
- Why it works: Finite state machine + DP collapses exponential decision trees into linear scans.
- Pitfall: Missing a state, or wrong base case for "haven't started yet".
- Problems solved: 188, 309, 1235, 1659
- Notes from <date>:

### Pattern: DP-KNAPSACK — Knapsack-style (bounded subset sum)
- Trigger: Items with weights/values, capacity bound; "max value within capacity" or "count ways".
- State / Sort key / Recurrence: dp[i][w]; classic 0/1 transition; rolling array for space.
- Why it works: Each item is independent given remaining capacity.
- Pitfall: Loop order for 0/1 (capacity descending) vs unbounded (ascending).
- Problems solved: 879, 1981, 956
- Notes from <date>:

### Pattern: DP-MONOQUEUE — DP with Monotonic Queue Optimization
- Trigger: dp[i] = min/max of dp[j] + cost(i,j) over a sliding window of j.
- State / Sort key / Recurrence: Maintain a monotonic deque keyed on dp[j]; pop stale and dominated entries.
- Why it works: The window's optimum is always at the deque front; amortized O(1) per i.
- Pitfall: Wrong direction of monotonicity, or forgetting to pop expired indices.
- Problems solved: 1696, 239 (warm-up), 1425
- Notes from <date>:

### Pattern: DP-BSEARCH — DP + Binary Search
- Trigger: dp[i] depends on dp[j] where j is determined by a sorted/monotone property (LIS / event scheduling).
- State / Sort key / Recurrence: dp[i] = dp[binary_search(...)] + value(i).
- Why it works: Binary search collapses an O(n) inner loop to O(log n).
- Pitfall: Wrong search predicate (lower vs upper bound); off-by-one.
- Problems solved: 1235, 1751, 354 (warm-up), 1671
- Notes from <date>:

### Pattern: DP-DAG — DP on DAG (topological order)
- Trigger: Graph with no cycles + each node's value depends on predecessors.
- State / Sort key / Recurrence: dp[v] = aggregate over (u→v) of dp[u] + edge cost; iterate in topo order.
- Why it works: Topo order guarantees all predecessors of v are computed before v.
- Pitfall: Confirm acyclicity first; cycles silently give wrong answers in plain DP.
- Problems solved: 1857, 329, 1129 (warm-up)
- Notes from <date>:

### Pattern: DP-COUNTING — Counting DP (mod prime)
- Trigger: "Count number of ways" — every transition is `+=`, not `min/max`.
- State / Sort key / Recurrence: dp[state] += dp[prev_state]; take mod 1e9+7.
- Why it works: Each path is counted exactly once because transitions partition the path space.
- Pitfall: Forgetting modulo at every step; accidental double-counting via overlapping decompositions.
- Problems solved: 1799, 920, 1289 (warm-up)
- Notes from <date>:

### Pattern: DP-HASH — Hashable State DP (when state isn't a small tuple)
- Trigger: State is a string, multiset, or arbitrary object; can't index into a 2D array.
- State / Sort key / Recurrence: Memo via dict keyed on canonicalized state.
- Why it works: Same as standard DP; just a different storage backend.
- Pitfall: Non-canonical state keys (e.g., list vs tuple) blow up memo; missing prunes.
- Problems solved: 691, 1255, 1799
- Notes from <date>:

### Pattern: DP-PALIN — Palindrome DP
- Trigger: Palindrome partition / count / longest palindromic subseq.
- State / Sort key / Recurrence: dp[i][j] = is/length palindrome of s[i..j]; transition uses dp[i+1][j-1] + char compare.
- Why it works: Palindromes have nested structure: P(i,j) ↔ s[i]==s[j] AND P(i+1,j−1).
- Pitfall: Iteration order (length-major), and base cases for length 1 and 2.
- Problems solved: 132, 1745, 516 (warm-up)
- Notes from <date>:

### Pattern: DP-MATEXP — Matrix Exponentiation
- Trigger: Linear recurrence with HUGE n (10^9 or more); transition matrix has small dim.
- State / Sort key / Recurrence: Build transition matrix M; answer = M^n · v0.
- Why it works: Linear recurrence ⇔ linear operator; powering by repeated squaring is O(d^3 log n).
- Pitfall: Off-by-one in initial vector; forgetting modular arithmetic.
- Problems solved: 1220, 935, 552
- Notes from <date>:

---

## Part 3 — Tree Hard

### Pattern: T-BOTTOM — Bottom-Up Post-Order DFS
- Trigger: Each node's answer needs aggregated info from children.
- State / Sort key / Recurrence: dfs(node) returns a tuple/struct; parent combines children's returns.
- Why it works: Tree has clear leaf-to-root processing order; subtree results are independent.
- Pitfall: Returning the wrong abstraction; forgetting to also update a global answer separately from the return.
- Problems solved: 124, 543, 968, 1372, 333
- Notes from <date>:

### Pattern: T-TOP — Top-Down DFS (carry context)
- Trigger: Each node needs info from its *ancestors* (path so far, depth, accumulated value).
- State / Sort key / Recurrence: dfs(node, context); update global answer; recurse with extended context.
- Why it works: Ancestors are fixed before recursion; top-down passes them down naturally.
- Pitfall: Mutating shared context without backtracking.
- Problems solved: 437, 1457, 1448
- Notes from <date>:

### Pattern: T-REROOT — Rerooting (two DFS passes)
- Trigger: Need an "as if rooted at v" answer for *every* v; brute force is O(n^2).
- State / Sort key / Recurrence: First DFS computes subtree answers rooted at 0; second DFS propagates "the rest of the tree" to each child.
- Why it works: When rerooting from u to its child v, only the contribution between them changes — recompute in O(1).
- Pitfall: Edge-counted vs node-counted rerooting formulas; forgetting to subtract the child's old contribution.
- Problems solved: 834, 310, 2581
- Notes from <date>:

### Pattern: T-MIXED — Mixed Top + Bottom (path with turn)
- Trigger: Best path in a tree may go up then down (V-shape) or include the current node as the peak.
- State / Sort key / Recurrence: dfs(node) returns "best straight-down path"; at the node, combine left + node + right for V-path; update global max.
- Why it works: Any path in a tree has a unique highest node — process the answer there.
- Pitfall: Returning the V-path (which can't extend upward); should return only one branch.
- Problems solved: 124, 687, 543
- Notes from <date>:

### Pattern: T-MORRIS — Morris Traversal (O(1) space)
- Trigger: Inorder/preorder traversal with constant extra space.
- State / Sort key / Recurrence: Thread the tree via predecessor's right pointer; un-thread on second visit.
- Why it works: Each edge is traversed at most twice; threading restores the tree before exit.
- Pitfall: Forgetting to un-thread (corrupts the tree); handling edge cases at the leftmost spine.
- Problems solved: 99, 501
- Notes from <date>:

### Pattern: T-EULER — Euler Tour + RMQ for LCA
- Trigger: Many LCA queries on a static tree (q ≫ 1).
- State / Sort key / Recurrence: Euler tour (2n−1 nodes); LCA(u,v) = node with min depth in tour[first[u]..first[v]]; sparse table for RMQ.
- Why it works: LCA in tour = the highest (smallest depth) node visited between any two occurrences.
- Pitfall: Off-by-one on `first[]`; sparse-table interval inclusivity.
- Problems solved: 1483 (compare), 1740
- Notes from <date>:

### Pattern: T-LIFT — Binary Lifting (kth ancestor / LCA)
- Trigger: Jump up k levels or LCA with reasonable preprocessing budget; tree may be large.
- State / Sort key / Recurrence: par[k][v] = 2^k-th ancestor; build via par[k][v] = par[k−1][par[k−1][v]]; LCA via lifting both nodes to same depth then jumping in tandem.
- Why it works: Any k decomposes into powers of 2; log n table covers all jumps.
- Pitfall: Forgetting to equalize depths first in LCA; off-by-one in the binary representation of k.
- Problems solved: 1483, 1923
- Notes from <date>:

---

## Part 4 — Graph Hard

### Pattern: GR-BFS — Plain BFS Shortest Path
- Trigger: Unweighted graph, shortest distance / fewest steps.
- State / Sort key / Recurrence: Queue + visited; pop, expand, mark.
- Why it works: BFS visits nodes in nondecreasing distance order.
- Pitfall: Marking visited at *pop* instead of *push* (causes duplicate enqueues, sometimes wrong on weighted layered cases).
- Problems solved: 815, 854 (compare), 433 (warm-up)
- Notes from <date>:

### Pattern: GR-MULTI-BFS — Multi-Source BFS
- Trigger: "Distance from nearest of many sources" (rotting oranges, fire spread).
- State / Sort key / Recurrence: Push all sources at distance 0; BFS as usual.
- Why it works: Equivalent to BFS from a virtual super-source.
- Pitfall: Initializing only one source instead of all; double-counting source distances.
- Problems solved: 1162, 994 (warm-up), 317
- Notes from <date>:

### Pattern: GR-01-BFS — 0/1 BFS (deque)
- Trigger: Edges have weights only 0 or 1.
- State / Sort key / Recurrence: Use deque; push 0-weight edges to *front*, 1-weight to back.
- Why it works: Maintains the BFS invariant of nondecreasing distance with O(V+E) time.
- Pitfall: Using a queue (gives wrong answer); forgetting to skip stale states.
- Problems solved: 2290, 1368
- Notes from <date>:

### Pattern: GR-DIJKSTRA — Dijkstra (non-negative weights)
- Trigger: Shortest path with non-negative edge weights.
- State / Sort key / Recurrence: Min-heap by distance; pop smallest, relax neighbors; skip if popped distance > stored.
- Why it works: Once popped, a node's distance is final (no negative edges to improve it later).
- Pitfall: Using on graphs with negative edges; not skipping stale heap entries.
- Problems solved: 743 (warm-up), 1631, 1976
- Notes from <date>:

### Pattern: GR-DIJKSTRA-MAX — Dijkstra on Max-Edge / Min-Edge
- Trigger: Path cost is max (or min) of edges, not sum (e.g., minimize the worst edge on a path).
- State / Sort key / Recurrence: Same as Dijkstra but `dist[v] = min(dist[v], max(dist[u], w(u,v)))`.
- Why it works: max is also a monotone, non-decreasing aggregator like sum-with-non-negative-weights.
- Pitfall: Mixing up max-of-edges with sum-of-edges relaxation.
- Problems solved: 1631, 778 (warm-up)
- Notes from <date>:

### Pattern: GR-DIJKSTRA-MINIMAX — Augmented-State Dijkstra
- Trigger: Standard SP doesn't work because state ≠ just node (e.g., (node, fuel left), (node, k removals used)).
- State / Sort key / Recurrence: Dijkstra over (node, extra-state); heap key is total cost; transitions update both.
- Why it works: With non-negative cost increments, Dijkstra on the product-state graph is still optimal.
- Pitfall: Exploding state space — prune aggressively (e.g., dominate states).
- Problems solved: 787, 1928, 1786
- Notes from <date>:

### Pattern: GR-DIJKSTRA-2D — Dijkstra on Grids
- Trigger: Grid with cell weights / heights / costs; shortest weighted path.
- State / Sort key / Recurrence: Min-heap over (cost, r, c); 4-direction relaxation.
- Why it works: Grids are graphs; Dijkstra applies as long as costs are non-negative.
- Pitfall: Using BFS when weights aren't uniform; off-grid bound checks.
- Problems solved: 778, 1631, 1102
- Notes from <date>:

### Pattern: GR-DIJKSTRA-COUNT — Dijkstra + Path Counting
- Trigger: Count number of shortest paths from s to t.
- State / Sort key / Recurrence: Standard Dijkstra; maintain `cnt[v]`; when relax improves, `cnt[v] = cnt[u]`; when ties, `cnt[v] += cnt[u]`.
- Why it works: Each shortest path's last edge is from some optimal predecessor; sum counts.
- Pitfall: Updating count *before* confirming the relaxation; integer overflow.
- Problems solved: 1976, 2737
- Notes from <date>:

### Pattern: GR-BF — Bellman-Ford (with edge limits / negative edges)
- Trigger: Negative weights, OR "shortest path with ≤ k edges".
- State / Sort key / Recurrence: Relax all edges k times; for k-edge variant, use prev-iteration dp to avoid using the same edge twice in one round.
- Why it works: After i iterations, dp[v] is the shortest path using ≤ i edges.
- Pitfall: Using current-iteration values during relaxation (bleeds future edges into a single round).
- Problems solved: 787, 743 (with negative)
- Notes from <date>:

### Pattern: GR-TOPO — Topological Sort + DP
- Trigger: DAG with constraints / longest path / counts on nodes.
- State / Sort key / Recurrence: Kahn's BFS by indegree; DP in topo order.
- Why it works: Topo order guarantees predecessors processed before successors.
- Pitfall: Not detecting cycles (stalled BFS) ⇒ silently wrong answers.
- Problems solved: 269, 329, 2127
- Notes from <date>:

### Pattern: GR-TARJAN — Tarjan's SCC / Bridges / Articulation Points
- Trigger: Find strongly connected components, bridges (critical edges), or articulation points.
- State / Sort key / Recurrence: DFS with `disc[]` and `low[]`; bridge iff `low[v] > disc[u]`; articulation via root/non-root rules.
- Why it works: low[] tracks the earliest reachable ancestor; comparing it with disc[] reveals back-edge structure.
- Pitfall: Tracking "parent edge" by edge id (not by parent node) for multi-graphs; off-by-one on root case.
- Problems solved: 1192, 1568
- Notes from <date>:

### Pattern: GR-EULER — Eulerian Circuit / Path (Hierholzer)
- Trigger: Use every edge exactly once.
- State / Sort key / Recurrence: From start, DFS pushing edges to stack; when stuck, pop into result; reverse at end.
- Why it works: Greedy edge-removal always extends to a valid circuit if degree conditions hold.
- Pitfall: Not handling multi-edges; non-existence (degree parity check skipped).
- Problems solved: 332, 753
- Notes from <date>:

### Pattern: GR-UF — Union-Find (incremental connectivity / MST)
- Trigger: Online connectivity; offline queries sorted by weight; cycle detection on undirected graph.
- State / Sort key / Recurrence: parent[] + rank; union by rank + path compression.
- Why it works: Near-O(α(n)) amortized; correctness via tree-of-sets representation.
- Pitfall: Forgetting path compression; using union-by-size vs rank inconsistently.
- Problems solved: 1102, 1631, 1579, 952
- Notes from <date>:

### Pattern: GR-MST — Kruskal / Prim
- Trigger: Min weight to connect all nodes / second-best MST / MST with constraints.
- State / Sort key / Recurrence: Kruskal: sort edges, UF-merge skip cycles. Prim: heap from a start node.
- Why it works: Cut property — the lightest edge crossing any cut is in *some* MST.
- Pitfall: Ties in edge weights causing non-unique MSTs (matters for "critical/pseudo-critical edges").
- Problems solved: 1489, 1584
- Notes from <date>:

### Pattern: GR-BITMASK-BFS — BFS on (node, visited-mask)
- Trigger: "Shortest path that visits every node" / set-of-states constraints; n ≤ 12-ish.
- State / Sort key / Recurrence: Queue of (node, mask); transitions add a new visited bit.
- Why it works: BFS over the product graph (node × subset) gives shortest steps.
- Pitfall: Memory blowup; failing to seed all (node, 1<<node) starting states for "any source".
- Problems solved: 847, 864
- Notes from <date>:

### Pattern: GR-BITMASK-DP — Held-Karp / Assignment DP
- Trigger: TSP-like or assignment with n ≤ 20.
- State / Sort key / Recurrence: dp[mask][i] = best to visit set `mask` ending at i; transition: pick next j ∉ mask.
- Why it works: Subset structure + last vertex captures all info needed for future cost.
- Pitfall: Iteration order — process masks in order of popcount (or by mask number, since adding a bit always increases mask).
- Problems solved: 943, 1125, 1986
- Notes from <date>:

### Pattern: GR-IMPLICIT — Implicit / Hidden Graphs
- Trigger: Problem isn't *stated* as a graph but the state space + transitions form one (word ladders, board games, dice rolls).
- State / Sort key / Recurrence: Define states (strings, configurations, tuples); define neighbors (operations, valid moves); apply BFS/Dijkstra.
- Why it works: Anything with a discrete state space and deterministic transitions is a graph.
- Pitfall: Not canonicalizing state (different reps for same config); not pruning visited.
- Problems solved: 815, 773, 854
- Notes from <date>:

---

## Open / TBD Patterns
Add anything you discover that doesn't fit the above:

### Pattern: <NEW-TAG> — <name>
- Trigger:
- State / Sort key / Recurrence:
- Why it works:
- Pitfall:
- Problems solved:
- Notes from <date>:

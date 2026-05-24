# LeetCode Interview Problem-Solving Framework

**Audience:** LeetCode Medium to Hard, roughly Codeforces 1600-1800 intuition, with a ceiling at interview-realistic LeetCode Hard.

**Goal:** Build a repeatable way to diagnose, plan, solve, explain, and review DSA problems. This is not a catalog of tricks. It is a decision system.

**Primary source files used:** `RUNBOOK.md` and `pattern_gists.md`.

**External calibration:** LeetCode Top Interview 150, LeetCode hard problem patterns, Codeforces only as inspiration for hybrid pattern thinking.

---

## 0. Philosophy

Most interview failures do not happen because the candidate has never seen the data structure. They happen because the candidate cannot map the problem to the data structure under pressure.

This framework forces that mapping:

```
Statement signals
  -> constraints
  -> brute force
  -> bottleneck
  -> operation needed
  -> pattern family
  -> data structure
  -> proof invariant
  -> implementation plan
  -> post-mortem card
```

The key interview skill is not "I know DP." It is: "The brute force recomputes the best previous compatible interval, so after sorting by end time I need binary search into a DP prefix."

---

## 1. The 7-Minute Diagnosis Loop

Use this before writing code.

### Minute 0-1: Restate the objective

Ask:

- Are we finding min/max, count, existence, construction, or all answers?
- Is the output one value, a path/order, or per-query/per-node answers?
- Does the problem ask for exact optimum or any valid solution?

Common mapping:

| Objective | First suspicion |
|---|---|
| Min/max over choices | Greedy, DP, graph shortest path, binary search on answer |
| Count ways | Counting DP, combinatorics, graph path counting |
| Exists? | BFS/DFS, union-find, topological sort, binary search feasibility |
| Construct sequence/order | Greedy with invariant, topological sort, heap, stack |
| Per-query answers | Precompute, offline sorting, prefix/BIT/segment tree, caching |

### Minute 1-2: Extract constraints

| Constraint | What it usually permits |
|---|---|
| `n <= 15-20` | Bitmask DP/BFS, subset search |
| `n <= 100` | O(n^3) interval DP, Floyd-Warshall |
| `n <= 500-2000` | O(n^2) DP, pair loops |
| `n <= 1e5` | O(n log n), heap, sort, Fenwick, segment tree, graph traversal |
| `values <= 1e5` | Frequency array, counting, coordinate compression |
| `digits <= 18/32/64` | Digit DP, bit tricks |
| `q large` | Precompute, offline queries, indexed data structure |
| `grid <= 40x40` | BFS/DFS, Dijkstra, state-space search |
| `k small` | Add `k` as a state dimension |

### Minute 2-3: Write the brute force

Do this verbally:

- "Try every subset."
- "Try every split."
- "For every query, scan all intervals."
- "For every node, run BFS."
- "For every i, scan all previous j."

Then name the bottleneck:

| Bottleneck | Typical fix |
|---|---|
| Scan all previous j | DP + prefix max, heap, binary search, monotonic deque |
| Recompute range info | Prefix sums, sparse table, Fenwick, segment tree |
| Re-run BFS/DFS per node | Rerooting, multi-source BFS, union-find |
| Try all subsets | Bitmask DP, meet-in-the-middle, pruning |
| Try all split points | Interval DP, sometimes optimized only if constraints demand |
| Maintain active intervals/items | Heap, sweep line, ordered set |
| Need kth/rank/count smaller | Fenwick, merge sort count, ordered set/PBDS in C++ |

### Minute 3-5: Pick a pattern family

Use the decision tree below.

### Minute 5-6: State the proof handle

Every solution should have one sentence of proof:

- Greedy: exchange argument or invariant.
- DP: state completeness and transition partition.
- Graph: BFS/Dijkstra/topo invariant.
- Tree: return signature and why parent has enough information.
- Binary search: monotonic feasibility.
- Data structure: operation support and complexity.

### Minute 6-7: Plan implementation

Say:

- Data structures.
- Loop order.
- Base cases.
- Edge cases.
- Complexity.

Only then code.

---

## 2. Master Decision Tree

```
Is the input naturally a graph/grid/tree/state machine?
  Tree?
    Need subtree info -> bottom-up DFS
    Need ancestor/path context -> top-down DFS
    Need answer for every root/node -> rerooting or two-pass DFS
    Need many ancestor queries -> binary lifting

  Graph/grid?
    Unweighted shortest path -> BFS
    Multiple sources -> multi-source BFS
    Edge weights 0/1 -> 0-1 BFS
    Non-negative weights -> Dijkstra
    Constraint like stops/time/keys -> augment state
    DAG/order/dependencies -> topological sort + DP
    Connectivity/cycles/MST -> union-find

Sequence/array/string?
  Contiguous subarray/window?
    Fixed/variable window -> sliding window
    Range aggregate -> prefix sum
    Next greater/smaller/removal -> monotonic stack
    Active intervals -> sweep line + heap

  Choices over positions/items?
    Local irreversible choice with proof -> greedy
    Reversible choices / "undo worst" -> regret heap
    Need min/max threshold -> binary search on answer
    Need all combinations and n small -> bitmask/backtracking
    Repeated overlapping subproblems -> DP

Two strings?
  Match/transform -> 2D string DP
  Palindrome -> interval/palindrome DP
  Pattern with wildcard/star -> 2D DP with special transitions

Intervals/jobs/events?
  Non-overlap max profit -> sort by end + DP + binary search
  Min resources/active set -> sweep + heap
  Cover range -> greedy farthest reach
  Merge/remove range -> interval DP

Counting?
  Count arrangements -> counting DP
  Count paths shortest -> Dijkstra + count
  Count numbers with digit property -> digit DP
  Count smaller/inversions -> Fenwick/merge sort
```

---

## 3. Taxonomy For LeetCode Interviews

This taxonomy is intentionally capped at LeetCode Hard. It avoids heavy competitive-programming-only material unless it appears in popular interview problems.

### Tier A: Must-own interview patterns

| Family | Patterns | Representative problems |
|---|---|---|
| Arrays and strings | prefix sum, sliding window, two pointers, monotonic stack | 42, 76, 84, 239, 560 |
| Binary search | answer search, lower/upper bound, rotated arrays | 33, 34, 410, 875, 1011 |
| Heap/greedy | sort+heap, regret heap, meeting rooms, scheduling | 253, 502, 630, 871, 1383 |
| Intervals | merge, cover, non-overlap, sweep line | 56, 57, 435, 986, 1851 |
| Trees | DFS return tuples, path sums, BST invariants, rerooting-lite | 124, 297, 337, 968, 2458 |
| Graphs | BFS, topo, Dijkstra, union-find, implicit graph | 127, 269, 743, 787, 847, 1192 |
| DP basics | 1D, 2D, state machine, knapsack, LIS | 72, 123, 188, 300, 354, 416 |
| Backtracking | subsets/permutations, constraint search, pruning | 37, 51, 79, 212 |

### Tier B: Hard but interview-realistic

| Family | Patterns | Representative problems |
|---|---|---|
| Interval DP | "last operation", merge/remove ranges | 312, 546, 664, 1000 |
| Bitmask DP/BFS | visit all, assignment, shortest superstring | 847, 864, 943, 1595 |
| Digit DP | count integers with digit constraints | 233, 600, 902, 1012 |
| Fenwick/merge sort count | count smaller, reverse pairs, sorted insertion cost | 315, 493, 1649 |
| Trie/string search | word search, autocomplete-ish, prefix pruning | 208, 212, 336 |
| Advanced graph state | path with budget, keys/locks, hop limits | 787, 864, 1928 |

### Tier C: Know, but do not over-prioritize

| Topic | Why lower priority |
|---|---|
| Heavy segment tree with lazy propagation | Rare in standard interviews; useful for contests |
| Persistent data structures | Too CP-heavy for this goal |
| Convex hull trick / Li Chao | Beyond LeetCode interview ceiling |
| Max flow/min-cost flow | Occasionally appears, but uncommon in normal interview loops |
| Suffix automaton/array | Powerful but not a practical first-line interview tool |
| Complex number theory | Rare outside special roles |

---

## 4. Pattern Cards

Use these as the reusable memory units. Add to `pattern_gists.md` after every solve.

### A. Greedy

#### G-REGRET: Regret heap / replacement

- **Trigger:** "Choose items as you go, but a later item may replace a worse earlier one."
- **Bottleneck:** Need best feasible set among prefix items.
- **Data structure:** Heap of chosen items, usually max-heap/min-heap depending on what gets revoked.
- **Proof:** At every prefix, heap stores the best feasible choices seen so far.
- **Problems:** 630, 871, 1383, 502.
- **Pitfall:** Picking too early without allowing replacement.

#### G-SORT-HEAP: Sort one axis, heap the other

- **Trigger:** Jobs/events with start/end/capital/deadline plus a secondary optimization key.
- **Bottleneck:** Need the best currently available candidate.
- **Data structure:** Sort + priority queue.
- **Proof:** Sorting fixes eligibility order; heap gives optimal eligible choice.
- **Problems:** 502, 1834, 1851, 1606.
- **Pitfall:** Heap key is often the discard/choose axis, not the sorted axis.

#### G-COVER: Farthest reach interval cover

- **Trigger:** Cover `[0..n]`, minimum jumps/taps, choose intervals to extend reach.
- **Bottleneck:** Naive DP scans all intervals.
- **Data structure:** Sorted intervals or reach array.
- **Proof:** Among intervals starting before current uncovered point, farthest reach dominates.
- **Problems:** 45, 55, 1024, 1326.
- **Pitfall:** Off-by-one on inclusive interval ends.

#### G-EXCHANGE: Custom sort via pairwise swap

- **Trigger:** "Find best ordering" where pairwise comparison determines order.
- **Bottleneck:** Try all permutations.
- **Data structure:** Sort with comparator.
- **Proof:** If every adjacent inversion can be swapped to improve or preserve answer, sorted order is optimal.
- **Problems:** 179, 354, 1665, 757.
- **Pitfall:** Comparator must be transitive and overflow-safe.

#### G-BS-FEASIBILITY: Binary search answer + greedy check

- **Trigger:** "Minimum X such that possible" or "maximum X such that possible."
- **Bottleneck:** Direct optimization is hard, feasibility is easier.
- **Data structure:** Depends on check: greedy, heap, deque, multiset.
- **Proof:** Feasibility is monotonic in X.
- **Problems:** 410, 875, 1011, 1231, 2071.
- **Pitfall:** The check must be optimal for fixed X, not just plausible.

### B. Dynamic Programming

#### DP-STR2D: Two-string transform/match

- **Trigger:** Two strings, edit/match/delete/replace/subsequence.
- **State:** `dp[i][j] = answer for prefixes s[:i], t[:j]`.
- **Proof:** Last operation partitions the problem into smaller prefixes.
- **Problems:** 10, 44, 72, 115.
- **Pitfall:** Base cases with empty prefixes.

#### DP-INTERVAL: Last operation on a range

- **Trigger:** Burst/remove/merge inside `[l..r]`.
- **State:** `dp[l][r] = best answer for interval`.
- **Move:** Pick the last operation or final split.
- **Proof:** Last operation makes left and right intervals independent.
- **Problems:** 312, 664, 1000, 1547.
- **Pitfall:** Thinking "first operation" when neighbors mutate.

#### DP-INTERVAL-EXTRA: Interval with outside attachment

- **Trigger:** Same-color/same-value blocks can merge across removed middle.
- **State:** `dp[l][r][k]`, where `k` captures external same-value count.
- **Proof:** Extra dimension stores the only outside context that affects interval value.
- **Problems:** 546, 87.
- **Pitfall:** Dropping `k` gives the same interval multiple meanings.

#### DP-BITMASK: Subset state

- **Trigger:** `n <= 20`, visit/assign/use all items.
- **State:** `dp[mask]` or `dp[mask][last]`.
- **Proof:** Mask captures exactly which items are already handled.
- **Problems:** 691, 698, 847, 943, 1595.
- **Pitfall:** Forgetting `last` when future cost depends on the last chosen item.

#### DP-STATE-MACHINE: Small mode set

- **Trigger:** Holding/not holding, cooldown, transactions left, attendance states.
- **State:** `dp[i][mode]` or rolling mode variables.
- **Proof:** The mode captures all relevant history.
- **Problems:** 123, 188, 309, 552.
- **Pitfall:** Missing a mode or initializing impossible states as zero.

#### DP-KNAPSACK: Items plus capacity

- **Trigger:** Choose subset under capacity, count ways, threshold profit.
- **State:** `dp[capacity]`, `dp[i][capacity]`, or multidimensional.
- **Proof:** Each item is taken or skipped once.
- **Problems:** 416, 494, 879, 956.
- **Pitfall:** Loop direction: descending for 0/1, ascending for unbounded.

#### DP-BSEARCH: Sorted compatibility DP

- **Trigger:** Weighted non-overlapping intervals or LIS-like compatibility.
- **State:** `dp[i] = best using first i sorted items`.
- **Move:** Binary search previous compatible item.
- **Problems:** 354, 1235, 1751.
- **Pitfall:** Sorting by wrong endpoint.

### C. Trees

#### T-BOTTOM: Postorder return tuple

- **Trigger:** Parent answer depends on child summaries.
- **Return:** scalar, pair, tuple, histogram.
- **Proof:** Subtrees are independent once rooted.
- **Problems:** 124, 337, 543, 968, 1373, 1530.
- **Pitfall:** Returning a global answer upward instead of a value extendable by parent.

#### T-TOP: Carry context downward

- **Trigger:** Node answer depends on ancestors, depth, path prefix, max-so-far.
- **Args:** `dfs(node, context)`.
- **Proof:** Ancestor context is fixed before visiting children.
- **Problems:** 437, 987, 1372, 1448.
- **Pitfall:** Mutable shared state without backtracking.

#### T-REROOT: Two-pass tree DP

- **Trigger:** Need answer for every node as root or after removing a subtree.
- **Passes:** bottom-up subtree info, top-down outside info.
- **Proof:** Moving root across one edge changes contribution in O(1).
- **Problems:** 834, 2458, 2581.
- **Pitfall:** Mixing node-counted and edge-counted formulas.

#### T-BST-INORDER: BST sorted order

- **Trigger:** BST validation, kth, recover, iterator, range sum.
- **Invariant:** Inorder traversal is sorted.
- **Problems:** 98, 99, 173, 230, 285.
- **Pitfall:** Comparing only with parent instead of valid min/max range.

### D. Graphs

#### GR-BFS: Unweighted shortest path

- **Trigger:** Minimum number of steps/moves with equal edge cost.
- **State:** queue of nodes or states.
- **Proof:** BFS explores in increasing distance.
- **Problems:** 127, 433, 815, 994.
- **Pitfall:** Mark visited on push, not pop.

#### GR-BITMASK-BFS: Shortest path over visited set

- **Trigger:** Visit all nodes/keys; `n` or key count is small.
- **State:** `(node, mask)`.
- **Proof:** BFS on product graph gives shortest number of transitions.
- **Problems:** 847, 864.
- **Pitfall:** Revisiting same node with different mask is valid.

#### GR-DIJKSTRA: Non-negative weighted shortest path

- **Trigger:** Min cost path, weights non-negative.
- **State:** min-heap by current best distance.
- **Proof:** Popped node has final shortest distance.
- **Problems:** 743, 1514, 1631, 1976.
- **Pitfall:** Not skipping stale heap states.

#### GR-AUGMENTED: Add missing dimension

- **Trigger:** Plain node distance is not enough because constraints include stops, time, fuel, keys.
- **State:** `(node, extra)`, e.g. `(node, stops)` or `(row, col, keys)`.
- **Proof:** Once state is complete, BFS/Dijkstra invariants apply.
- **Problems:** 787, 864, 1263, 1928.
- **Pitfall:** Over-pruning states that are not actually dominated.

#### GR-TOPO: DAG order + DP

- **Trigger:** Dependencies, prerequisites, alien ordering, largest path value.
- **State:** indegree + queue; sometimes `dp[node][feature]`.
- **Proof:** Topological order processes all prerequisites first.
- **Problems:** 207, 210, 269, 329, 1857.
- **Pitfall:** Missing cycle detection.

#### GR-UF: Connectivity components

- **Trigger:** Merge groups, cycle detection, MST, online connectivity.
- **State:** parent + size/rank.
- **Proof:** Components are equivalence classes under union.
- **Problems:** 684, 685, 721, 924, 1168, 1579.
- **Pitfall:** Using union-find for directed reachability where it does not apply.

### E. Data Structure Patterns

#### DS-FENWICK: Prefix counts/sums over compressed values

- **Trigger:** Count smaller/greater before/after, dynamic prefix sums.
- **Operations:** `add(index, delta)`, `sum(index)`.
- **Problems:** 315, 493, 1649, 327.
- **C++17:** Fenwick is usually simpler and more portable than PBDS.
- **Python:** use Fenwick manually; `bisect` list insertion is O(n), so avoid for large n.
- **Java:** Fenwick array is easier than `TreeMap` for rank queries after compression.

#### DS-ORDERED-SET: Need lower_bound/ceiling/delete

- **Trigger:** Maintain active values and query predecessor/successor.
- **C++17:** `std::set`, `multiset`; PBDS if rank/kth needed.
- **Java:** `TreeSet`, `TreeMap` shine here.
- **Python:** standard library lacks a balanced tree; use heap/lazy deletion, Fenwick, or mention SortedList only if allowed.
- **Problems:** 1606, 218, 220.

#### DS-HEAP-LAZY: Heap with invalid entries

- **Trigger:** Need min/max active item but deletion is by condition, not direct handle.
- **State:** heap plus while-loop eviction when top is stale.
- **Problems:** 1851, 218, 1834.
- **Pitfall:** Forgetting stale eviction before reading top.

---

## 5. Language Notes

### C++17

Best for:

- Performance-sensitive Hard problems.
- Priority queues, sets, maps, Fenwick, DSU.
- Fine control over structs and comparators.

Watch:

- Integer overflow: use `long long`.
- Comparator strict weak ordering.
- `priority_queue` defaults to max-heap.
- Recursion depth can still break on skewed trees.

Use PBDS only when rank/kth queries are naturally required and the interviewer accepts GNU extensions. Prefer Fenwick after coordinate compression for portability.

### Python

Best for:

- DP memoization with `lru_cache`.
- Backtracking.
- Graph BFS/DFS.
- Clean interview explanation.

Watch:

- No built-in balanced tree.
- Heap is min-heap only; use negative values for max-heap.
- Recursion depth.
- O(n) list insertion/deletion can kill solutions.

Python shines when the state is irregular: strings, tuples, frozensets, memo dictionaries.

### Java

Best for:

- `TreeMap`/`TreeSet` ceiling/floor operations.
- Strong typing for larger codebases.
- Enterprise/backend interview environments.

Watch:

- Verbosity under time pressure.
- Need custom classes for heap tuples.
- `PriorityQueue` is min-heap by default.
- `long` for overflow.

Java shines in ordered-map problems where Python lacks a native tree and C++ PBDS would be non-standard.

---

## 6. Universal Pseudocode Templates

### Binary search on answer

```text
lo = definitely_bad_or_min
hi = definitely_good_or_max
while lo < hi:
    mid = ...
    if feasible(mid):
        hi = mid      # for minimum feasible
    else:
        lo = mid + 1
return lo
```

Proof question: "Why is `feasible(x)` monotonic?"

### DP state design

```text
1. Define dp[state] in a full English sentence.
2. Define base case.
3. Define transition from smaller states.
4. Pick iteration order so dependencies are ready.
5. Return the state matching the full problem.
```

If step 1 is vague, code will be vague.

### Tree DFS return

```text
dfs(node):
    if null: return neutral_value
    left = dfs(node.left)
    right = dfs(node.right)
    update global answer using left/right/node
    return value parent needs
```

Interview line: "The returned value must be extendable by the parent; the global answer can be larger."

### Graph state search

```text
start_state = ...
queue/heap = [start_state]
dist/visited[start_state] = ...

while queue/heap:
    state = pop()
    if goal(state): return answer
    for next in neighbors(state):
        if relax/first_visit:
            push(next)
```

If the same node can be reached with different inventory/budget/history, the state is not just `node`.

### Fenwick tree

```text
add(i, delta):
    while i <= n:
        bit[i] += delta
        i += i & -i

sum(i):
    ans = 0
    while i > 0:
        ans += bit[i]
        i -= i & -i
    return ans
```

Use 1-based compressed indices.

---

## 7. Interview Explanation Script

Use this exact flow:

1. "The brute force would be..."
2. "The bottleneck is..."
3. "The constraint tells us we need..."
4. "The key observation is..."
5. "So I will maintain..."
6. "Correctness comes from..."
7. "Complexity is..."
8. "I will handle these edge cases..."

Example:

> The brute force scans all previous compatible jobs for every job, so O(n^2). Since n can be large, we sort jobs by end time and maintain `dp[i]` as the best profit using the first i jobs. For job i, the only previous information needed is the best job ending before its start, found by binary search. Correctness follows because every optimal solution either excludes job i or includes it plus an optimal compatible prefix.

---

## 8. Post-Mortem System

After every problem, write one card.

### Problem card

```md
## LC <id> — <title>

- Date:
- Difficulty felt: Easy / Medium / Hard / Brutal
- Solved in:
- Pattern:
- First wrong idea:
- Bottleneck I missed:
- Correct state/data structure:
- Proof handle:
- Bug encountered:
- Language note:
- Re-solve date:
```

### Pattern card

```md
### Pattern: <TAG> — <name>

- Trigger:
- Bottleneck:
- State / structure:
- Why it works:
- Pitfall:
- Problems:
- Notes:
```

### Failure taxonomy

| Failure | Meaning | Repair |
|---|---|---|
| Could not classify | Pattern vocabulary gap | Add trigger words to pattern card |
| Found brute force, no optimization | Bottleneck mapping gap | Write "bottleneck -> operation -> DS" |
| Chose wrong DP state | State completeness gap | Ask what future decisions need |
| Greedy felt intuitive but unprovable | Proof gap | Look for exchange/invariant or switch to DP |
| Timed out in code | Complexity mismatch | Re-check constraints |
| Bugs in implementation | Template gap | Add snippet or edge-case checklist |
| Could explain but not code | Syntax/template gap | Practice skeleton only |
| Could code but not explain | Interview communication gap | Rehearse 8-step script |

### Repetition schedule

- Day 0: Solve or read editorial.
- Day 1: Re-solve from blank.
- Day 4: Explain without code.
- Day 10: Re-solve with timer.
- Day 30: Classify only from statement and constraints.

---

## 9. Practice Ladder

### Phase 1: Core reflexes

Goal: classify fast and code cleanly.

- Arrays/sliding: 42, 76, 84, 239.
- Binary search: 410, 875, 1011.
- Heap/greedy: 502, 630, 871.
- Tree DFS: 124, 297, 337.
- Graph BFS/topo: 127, 207, 269.
- DP: 72, 123, 300, 416.

### Phase 2: Hard interview patterns

Goal: handle LeetCode Hard without CP-heavy tools.

- Interval DP: 312, 664, 1547.
- Bitmask: 847, 864, 943.
- Dijkstra variants: 787, 1631, 1976.
- Fenwick/counting: 315, 493, 1649.
- Greedy proof: 1326, 1383, 1665, 2071.
- Tree reroot/two-pass: 834, 2458.

### Phase 3: Hybrid recognition

Goal: combine patterns.

- 1235: sort + binary search + DP.
- 1851: offline sort + heap.
- 218: sweep line + heap/multiset.
- 864: BFS + bitmask + grid.
- 1928: shortest path + time budget state.
- 1595: graph framing + bitmask DP.
- 546: interval DP + extra outside context.

---

## 10. What Not To Do For This Goal

Avoid turning this into a competitive programming syllabus.

Do not prioritize:

- Persistent segment trees.
- Heavy-light decomposition.
- Suffix automata.
- Convex hull trick.
- Li Chao tree.
- Advanced flows.
- Polynomial FFT/NTT.
- Mo's algorithm.
- DSU rollback.

These are excellent tools, but they are outside the intended ceiling unless a specific company or role demands them.

---

## 11. Lightweight VS Code Setup

Keep it simple.

Recommended files:

```text
template.cpp
snippets/
  fenwick.cpp
  dsu.cpp
  graph_bfs.cpp
  dijkstra.cpp
  tree_dfs.cpp
  binary_search_answer.cpp
notes/
  solved_log.md
  pattern_gists.md
```

Minimal C++17 compile command:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Wshadow -fsanitize=address,undefined main.cpp && ./a.out
```

For LeetCode submissions, remove sanitizer assumptions and avoid non-standard PBDS unless necessary.

---

## 12. One-Page Checklist

Before coding:

- What is the objective?
- What are the constraints?
- What is the brute force?
- What is the bottleneck?
- What operation would remove the bottleneck?
- Which pattern supports that operation?
- What data structure implements it?
- What is the proof invariant?
- What are edge cases?
- What is complexity?

After coding:

- Empty/singleton input?
- All equal values?
- Negative values?
- Duplicate values?
- Large values/overflow?
- Disconnected graph?
- Cycles?
- Skewed tree?
- Impossible case?
- Modulo timing?

After solving:

- Add/update pattern card.
- Record first wrong idea.
- Record bottleneck.
- Record proof sentence.
- Schedule re-solve.

---

## 13. Research Notes

This handbook takes structure from your existing `RUNBOOK.md` and `pattern_gists.md`: pattern tags, insight-first problem cards, decision trees, constraint tables, and cross-cutting patterns.

External calibration:

- LeetCode Top Interview 150 confirms that interview-prep focus should stay around arrays, intervals, stacks, binary search, trees, graphs, DP, heaps, and tries.
- Codeforces hard problems are useful only for the meta-lesson that hard problems combine ideas. They are not the target difficulty here.
- GNU PBDS is useful in C++ for ordered statistics, but for interview portability prefer Fenwick, `set/multiset`, or explain the operation abstractly.


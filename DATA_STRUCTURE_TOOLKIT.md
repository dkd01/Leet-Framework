# Data Structure Toolkit

This handbook is the companion to `LEETCODE_INTERVIEW_FRAMEWORK.md`.

The main framework answers:

- How do I diagnose a problem?
- Which pattern family is it?
- What proof or state do I need?

This toolkit answers a different question:

- What operations do I need from my data?
- Which data structure gives me those operations cleanly?
- What are the tradeoffs if the question is new and I do not have a memorized pattern yet?

The goal is to build **question-agnostic tool intuition**.

---

## 0. The Data-Structure Lens

Before choosing an algorithm, ask what the data must do.

```text
What is stored?
  -> values, pairs, intervals, components, frequencies, states

What changes?
  -> insert, erase, update, merge, split, union, append

What is queried?
  -> membership, min/max, predecessor/successor, rank, range sum, kth, connectivity

What is the timing model?
  -> online, offline, one-time build, many queries, immutable, partially dynamic

What is the shape?
  -> array, set, multiset, tree, graph, prefix, disjoint components
```

Most new questions become easier once phrased as:

> I need an object that supports `insert`, `erase`, and `ceiling`, or I need prefix frequency queries with point updates, or I need to union groups and test whether two things are connected.

---

## 1. Operation-First Decision Tree

```
Need only scan once, aggregate prefix/range, no updates?
  -> prefix sum / difference array / sorting / offline sweep

Need min/max of active items with push/pop?
  -> heap / deque / monotonic queue

Need membership and average O(1) lookup?
  -> hash set / hash map

Need sorted order, predecessor, successor, lower_bound?
  -> ordered set/map (RB tree, TreeMap, std::set, multiset)

Need rank of x or kth smallest dynamically?
  -> Fenwick after compression, PBDS ordered tree, segment tree

Need point update + prefix/range aggregate?
  -> Fenwick tree

Need range update, range query, or custom associative merge?
  -> segment tree

Need repeated static range query, no updates?
  -> sparse table or prefix array

Need merge components / connectivity?
  -> DSU

Need prefix/pattern lookup on strings?
  -> trie

Need bitwise subset/state compression?
  -> bitset / masks
```

---

## 2. The Core Questions To Ask

When a question feels unfamiliar, ask these in order.

### A. Is the data static or dynamic?

- Static: build once, query many times.
- Dynamic: inserts, deletes, updates, unions, or sliding active window.

### B. Do I need order or just access?

- No order needed: hash map/set often wins.
- Sorted order needed: tree-based set/map or sorted vector.

### C. Do I need local queries or global queries?

- Global min/max: heap.
- Prefix/range: Fenwick, segment tree, sparse table, prefix sum.
- Neighborhood query: predecessor/successor in ordered set.

### D. Is the query by value, by position, or by component?

- By value: maps, sets, compression.
- By position: arrays, prefix sums, BIT, segment tree.
- By component: DSU.

### E. Are updates reversible, monotone, or arbitrary?

- Monotone insert-only: easier, heaps and sweeps work well.
- Point update: BIT often enough.
- Arbitrary update/query mix: segment tree is safer.

### F. Is the hidden operation actually counting?

Many problems that look like ordering or geometry are secretly:

- count smaller before/after
- count active intervals
- count frequencies in a prefix
- count distinct states

That often means Fenwick, merge-sort counting, or compression.

---

## 3. The Toolkit Catalog

### 3.1 Array / Vector

**Use when**

- Direct indexed access matters.
- You can sort once and scan.
- Cache-friendly linear passes matter.

**Operations**

- `a[i]`, append, sort, binary search on sorted vector.

**Strength**

- Fastest constant factors.
- Often the right answer before a fancy structure.

**Weakness**

- Mid-array insertion/deletion is expensive.

**Typical problems**

- sorted intervals
- LIS tails array
- prefix-based DP
- coordinate compression

**Mental model**

If the data is mostly static, try solving it with a sorted array before reaching for a tree.

---

### 3.2 Hash Map / Hash Set

**Use when**

- Need fast membership or frequency count.
- Order does not matter.
- State keys are strings, tuples, masks, positions.

**Operations**

- insert, erase, contains, count/frequency, memoization.

**Strength**

- Excellent for graph state search, counting, memo, duplicate detection.

**Weakness**

- No order, no predecessor/successor, no rank.

**Typical problems**

- two sum style lookup
- DP memo with sparse state
- visited states in BFS
- frequency maps

**Language note**

- C++: `unordered_map`, `unordered_set`
- Python: `dict`, `set`
- Java: `HashMap`, `HashSet`

---

### 3.3 Ordered Set / Ordered Map

**Use when**

- Need sorted keys.
- Need `lower_bound`, `upper_bound`, floor, ceiling, predecessor, successor.
- Need to insert/delete dynamically.

**Operations**

- insert, erase, find, lower_bound, upper_bound, floor/ceiling equivalents.

**Strength**

- Ideal for active intervals, nearest values, server allocation, seat assignment.

**Weakness**

- No direct rank/kth in standard C++/Java tree containers.

**Typical problems**

- active server/resource assignment
- skyline style active set
- interval stabbing with live candidates
- nearest available slot

**Language note**

- C++: `set`, `multiset`, `map`
- Java: `TreeSet`, `TreeMap`
- Python: no built-in balanced tree

**Important distinction**

If you need ordering only, `set`/`TreeSet` is enough.
If you need ordering plus rank, move to Fenwick, PBDS, or a segment tree.

---

### 3.4 Heap / Priority Queue

**Use when**

- Need current min or max among active items.
- Need regret/replacement greedy.
- Need Dijkstra or event scheduling.

**Operations**

- push, pop-top, peek-top.

**Strength**

- Perfect for "best active candidate right now."

**Weakness**

- Arbitrary deletion is awkward.
- No efficient predecessor/successor or rank.

**Typical problems**

- Dijkstra
- meeting rooms
- course schedule III
- IPO
- minimum interval per query with lazy eviction

**Mental model**

If you only ever care about the best current item, a heap is probably enough.

---

### 3.5 Monotonic Stack / Monotonic Deque

**Use when**

- Need next greater/smaller.
- Need max/min over a sliding window.
- Need to maintain candidates in dominance order.

**Operations**

- push while removing dominated elements
- pop stale elements
- query best at front/top

**Strength**

- Converts repeated range maxima/minima from quadratic to linear.

**Weakness**

- Only works when dominance is monotone and local.

**Typical problems**

- sliding window max
- largest rectangle
- remove k digits
- jump game VI

**Mental model**

This is a data structure built from invariants, not from a library.

---

### 3.6 Prefix Sum / Difference Array

**Use when**

- Static ranges.
- Many range sum/count queries.
- Many batch range increments.

**Operations**

- prefix build
- `sum(l..r)` via two prefix values
- difference mark then one final sweep

**Strength**

- Simpler than trees when updates are offline or one-shot.

**Weakness**

- Not suited for arbitrary online mixed updates and queries.

**Typical problems**

- range frequency/count
- subarray sums
- sweep line event accumulation

**Mental model**

Before inventing a tree, ask whether one final sweep would solve it.

---

### 3.7 Fenwick Tree

**Use when**

- Need point update + prefix query.
- Need dynamic frequency counts.
- Need order statistics after coordinate compression.

**Operations**

- `add(i, delta)`
- `prefixSum(i)`
- `rangeSum(l, r)`
- sometimes binary lifting on BIT for kth by frequency

**Strength**

- Small, fast, easier than segment tree.
- Great for inversion counts, counts smaller, order-frequency problems.

**Weakness**

- Works best when the operation is invertible and prefix-based.
- Less flexible than segment tree for custom merges.

**Typical problems**

- 315 Count of Smaller Numbers After Self
- 493 Reverse Pairs
- 1649 Create Sorted Array Through Instructions
- dynamic frequency/rank after compression

**Mental model**

Fenwick is the "I only need prefix math" tree.

**Trigger phrases**

- count smaller before/after
- dynamic prefix sum
- add/remove one value, query number less than x

---

### 3.8 Segment Tree

**Use when**

- Need range query with point updates.
- Need more than sums: min, max, gcd, count, custom merge.
- Need range updates or multiple query types.

**Operations**

- build, point update, range query
- optionally lazy propagation

**Strength**

- Most general practical range structure.

**Weakness**

- Bigger code surface and more bug-prone.
- Often overkill for interview problems.

**Typical problems**

- dynamic range max/min/sum
- interval DP optimizations in contests
- some skyline/range assignment variants

**Mental model**

Use this when Fenwick is almost enough but not quite.

---

### 3.9 Sparse Table

**Use when**

- Array is static.
- Query is idempotent or associative in a way the table supports.
- Many range min/max/gcd queries.

**Operations**

- preprocess `O(n log n)`
- query `O(1)` for RMQ-type operations

**Strength**

- Great query speed on immutable data.

**Weakness**

- No updates.

**Typical problems**

- range minimum query
- LCA via Euler tour + RMQ

**Mental model**

If the array never changes, precomputation can beat dynamic structures.

---

### 3.10 DSU / Union-Find

**Use when**

- Need to merge groups.
- Need fast connectivity checks.
- Need cycle detection in undirected graphs.

**Operations**

- `find(x)`
- `union(a, b)`
- component size/metadata on representative

**Strength**

- Extremely fast for dynamic connectivity by union only.

**Weakness**

- Does not answer general path queries.
- Not for directed reachability.
- Hard to support deletions in the basic form.

**Typical problems**

- redundant connection
- accounts merge
- malware spread
- MST Kruskal
- process friend requests

**Mental model**

DSU is for **equivalence classes**, not for arbitrary graph navigation.

---

### 3.11 Trie

**Use when**

- Need prefix-based retrieval.
- Need fast dictionary navigation by characters/bits.

**Operations**

- insert word
- query prefix
- DFS/backtrack from prefixes

**Strength**

- Perfect for word search and prefix pruning.

**Weakness**

- Memory-heavy.

**Typical problems**

- Word Search II
- design add/search dictionary
- maximum XOR with bitwise trie variants

---

### 3.12 Bitset / Bitmask

**Use when**

- Small universe.
- Need compact state or fast boolean operations.
- Need subset DP/BFS.

**Operations**

- set bit, clear bit, test bit
- bitwise and/or/xor
- iterate subsets

**Strength**

- Huge compression of state.

**Weakness**

- Universe must be small or structured.

**Typical problems**

- visit-all-node BFS
- subset DP
- mask-based memo

**Mental model**

A bitmask is a data structure too, not just a trick.

---

### 3.13 PBDS Ordered Tree

**Use when**

- Need dynamic ordered set behavior plus rank/kth operations.
- Want `order_of_key(x)` and `find_by_order(k)` directly in C++.

**Operations**

- insert, erase
- `order_of_key(x)`
- `find_by_order(k)`

**Strength**

- Very convenient for order statistics in GNU C++.

**Weakness**

- Not standard C++.
- Can be awkward with duplicates.
- Not always accepted or portable outside GCC/libstdc++ environments.

**Typical problems**

- kth smallest in a dynamic set
- number of active elements smaller than x
- dynamic ranking

**Mental model**

PBDS is a convenience layer for a very specific need: **ordered data with dynamic rank queries**.

**Practical warning**

For interview portability, Fenwick after compression is often a better story.

---

### 3.14 Balanced BST By Construction: Treap / Custom Tree

**Use when**

- Need split/merge or custom ordered structure.
- Library support is weak or unavailable.

**Operations**

- split by key
- merge
- insert/erase
- augment subtree metadata

**Strength**

- Flexible.
- Teaches how ordered dynamic structures work internally.

**Weakness**

- Higher bug risk.
- Usually unnecessary for interview-first prep.

**Why it still matters**

Even if you never deploy a treap in an interview, understanding it makes RB trees, ordered sets, PBDS, and augmented trees feel much less magical.

---

## 4. Inbuilt vs Constructed Structures

### Inbuilt or library-backed

- array/vector
- hash map/set
- heap / priority queue
- set/map / TreeSet / TreeMap
- bitset
- PBDS ordered tree in GNU C++

### Usually constructed by you

- Fenwick
- segment tree
- DSU
- trie
- monotonic deque/stack
- treap / augmented BST

### Why this distinction matters

The library gives interface confidence.
The constructed structures give internal-mechanics confidence.
You want both:

- library instinct for speed
- constructed instinct for deep understanding

---

## 5. The Data-Flow Framework

This is the more general systems view you asked for: not just competitive programming, but how data can be structured and moved.

### A. Accumulation

Data arrives and you keep totals, counts, or extrema.

- prefix sums
- heaps
- frequency maps

### B. Ordering

Data matters because of relative position.

- sorted arrays
- ordered set/map
- PBDS
- Fenwick after compression

### C. Grouping

Data forms clusters or components.

- DSU
- hash map of vectors
- graph adjacency

### D. Range aggregation

Answers depend on intervals rather than single elements.

- prefix sums
- Fenwick
- segment tree
- sparse table

### E. State compression

The full object is too big; you keep only what matters.

- bitmask
- DP state tuple
- trie path
- DSU representative

### F. Frontier maintenance

Only a few candidates matter at any moment.

- heap
- monotonic deque
- active interval set

This lens is useful well beyond CP. It is how real systems work too:

- logs and metrics: accumulation
- schedulers: ordering + frontier
- caches: grouping + lookup
- indexes: ordered queries
- stream processing: active windows + aggregates

---

## 6. Data Structure -> Problem Signal Map

| Signal in problem | Likely structure |
|---|---|
| "count smaller than x so far" | Fenwick / PBDS |
| "kth smallest dynamically" | PBDS / Fenwick by freq / segment tree |
| "closest available slot >= x" | ordered set / TreeSet |
| "merge two users/components" | DSU |
| "current best active candidate" | heap |
| "range sum many times" | prefix / Fenwick |
| "range min/max with updates" | segment tree |
| "many overlapping intervals active now" | heap + sweep / ordered set |
| "words sharing prefixes" | trie |
| "visit all small number of states" | bitmask |
| "next greater/smaller" | monotonic stack |

---

## 7. The Reach-For Ladder

When several structures could work, try them in this order.

1. Plain array/vector plus sorting.
2. Prefix sum or difference array.
3. Hash map/set.
4. Heap or deque.
5. Ordered set/map.
6. Fenwick.
7. DSU.
8. Trie.
9. Segment tree.
10. PBDS or custom balanced tree.

This keeps solutions simpler and more interview-friendly.

---

## 8. Language Notes

### C++17

Best overall toolkit.

- `vector`, `deque`, `priority_queue`, `set`, `multiset`, `map`
- custom Fenwick, DSU, segment tree
- PBDS available under GNU libstdc++

Use PBDS when:

- you are in GNU C++
- dynamic rank/kth is central
- you do not want to hand-roll compression + BIT

Avoid PBDS when:

- portability matters
- interviewer expects standard-library-only C++
- duplicates make the model messy

### Python

Strong for:

- hash maps/sets
- heaps
- deque
- memoized DP

Weaker for:

- built-in ordered dynamic sets/maps
- raw constant factors in tree-heavy tasks

Often the right workaround is:

- sorted array + `bisect` if updates are rare
- heap + lazy deletion
- Fenwick you implement yourself

### Java

Strong ordered-tool story:

- `TreeMap`
- `TreeSet`
- `PriorityQueue`
- arrays and hash structures

Java is often the cleanest mainstream language for "ordered map with floor/ceiling" problems.

---

## 9. Practice Framework For Data Structures

Do not practice data structures only by memorizing code.

Practice them in four layers:

### Layer 1: Interface

Know the operations by heart.

- what it stores
- what it returns
- asymptotic cost
- what it cannot do

### Layer 2: Trigger

Know the problem signals.

- "count smaller"
- "active intervals"
- "merge components"
- "prefix aggregation"

### Layer 3: Translation

Be able to convert a problem into operations.

Example:

> For each new element, count how many earlier elements are strictly smaller.

This translates to:

- compress values
- insert current value
- query prefix frequency below current rank

### Layer 4: Failure mode

Know when not to use it.

Example:

- heap fails if you need arbitrary deletion by key
- DSU fails if you need shortest path
- Fenwick fails if you need arbitrary non-prefix structural queries

---

## 10. Suggested Data-Structure Ladder

Start with:

1. vector + sort + binary search
2. hash map/set
3. heap
4. ordered set/map
5. prefix sum / difference array
6. monotonic stack/deque
7. DSU
8. Fenwick
9. trie
10. segment tree
11. PBDS
12. treap or augmented BST for understanding

For your current scope, the highest-value deep dives are:

- ordered set/map
- heap
- DSU
- Fenwick
- trie
- segment tree basics
- PBDS as a convenience extension

---

## 11. Quick Comparison Table

| Structure | Order? | Dynamic? | Rank/kth? | Range agg? | Merge comps? |
|---|---|---|---|---|---|
| vector + sort | yes | weak | binary search only | weak | no |
| hash map/set | no | yes | no | no | no |
| heap | partial top only | yes | no | no | no |
| ordered set/map | yes | yes | not standard | no | no |
| Fenwick | by index/rank | yes | possible by freq | prefix/range | no |
| segment tree | by index | yes | possible custom | yes | no |
| DSU | component only | union-only | no | no | yes |
| trie | lexicographic/prefix | yes | no | no | no |
| PBDS | yes | yes | yes | no | no |

---

## 12. Practical Takeaways

When a new problem appears, do not ask:

> Which famous problem is this?

Ask:

> What operations am I missing?

Then ask:

> What is the smallest structure that gives me exactly those operations?

That is the data-structure instinct we want to build.


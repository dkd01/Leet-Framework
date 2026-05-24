# Taxonomy Map

This is the quick classification layer. Use it before opening the full handbook.

## Objective -> likely family

| Objective | First families |
|---|---|
| Minimum/maximum value | Greedy, DP, binary search answer, shortest path |
| Count ways | Counting DP, combinatorics, graph path count |
| Existence | BFS/DFS, union-find, topo sort, binary search feasibility |
| Construct order/sequence | Greedy, heap, stack, topo sort |
| Per-query answer | Precompute, offline sort, Fenwick/segment tree, memoization |

## Constraint -> likely tool

| Constraint | Tool |
|---|---|
| `n <= 20` | Bitmask DP/BFS |
| `n <= 100` | O(n^3), interval DP, Floyd-Warshall |
| `n <= 2000` | O(n^2) DP/pair loops |
| `n <= 1e5` | O(n log n), heap, sort, Fenwick, Dijkstra |
| `q` large | Offline processing, prefix, Fenwick, segment tree |
| Small alphabet | Frequency arrays, trie, bitmask |
| Small `k` | Add `k` to state |
| Grid shortest path | BFS/Dijkstra/state BFS |

## Bottleneck -> operation -> pattern

| Bottleneck | Operation needed | Pattern |
|---|---|---|
| Scan all previous items | Best compatible previous | DP + binary search / heap / prefix max |
| Recompute range | Fast range aggregate | Prefix / sparse table / Fenwick |
| Maintain active intervals | Insert, expire, query best | Sweep + heap / ordered set |
| Need count smaller | Prefix count over values | Fenwick / merge sort |
| Try all subsets | Encode chosen set | Bitmask DP |
| Re-run graph search | Share work | Multi-source BFS / union-find / rerooting |
| Mutating interval neighbors | Reverse time | Interval DP, "last operation" |
| Node state insufficient | Add missing history | Augmented BFS/Dijkstra/DP |

## LeetCode-hard ceiling

Prioritize:

- Greedy proof patterns
- DP state design
- Tree DFS return signatures
- BFS/Dijkstra/topo/union-find
- Fenwick and merge-sort counting
- Bitmask for small `n`
- Binary search on answer

Deprioritize:

- Heavy-light decomposition
- Persistent segment trees
- Convex hull trick
- Li Chao tree
- Suffix automaton
- Flow algorithms unless a company explicitly expects them


# Data Structure Catalog

This is the short operational index. Use it when you want a quick answer.

| Need | Structure |
|---|---|
| fast lookup, no order | hash map / hash set |
| min/max active item | heap |
| sorted dynamic values | set / multiset / TreeSet / TreeMap |
| floor/ceiling/lower_bound | ordered set/map |
| point update + prefix sum | Fenwick tree |
| range query + point/range update | segment tree |
| static range query | prefix sum / sparse table |
| dynamic connectivity | DSU |
| prefix string lookup | trie |
| next greater/smaller | monotonic stack |
| sliding window min/max | monotonic deque |
| kth / rank in GNU C++ | PBDS |
| kth / rank with compression | Fenwick / segment tree |
| many range adds, one final pass | difference array |
| tiny universe / subset state | bitmask / bitset |

## Anti-pattern reminders

- Do not use DSU for shortest path.
- Do not use a heap when you need arbitrary delete by value.
- Do not use a segment tree before asking whether prefix sums or Fenwick are enough.
- Do not use PBDS as your first explanation in a portability-sensitive interview.
- Do not use a hash map when predecessor/successor is the real need.


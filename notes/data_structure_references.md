# Data Structure References

These are the primary references used to anchor the toolkit notes for built-in structures.

## GNU PBDS

- `tree_order_statistics_node_update`:
  [GCC libstdc++ API](https://gcc.gnu.org/onlinedocs/gcc-15.2.0/libstdc%2B%2B/api/a11741.html)
- Older libstdc++ extension page with `order_of_key` and `find_by_order` descriptions:
  [GCC extension reference](https://gcc.gnu.org/onlinedocs/libstdc%2B%2B/ext/pb_ds/tree_order_statistics_node_update.html)

## C++ ordered containers

- `std::set` reference:
  [cppreference set](https://en.cppreference.com/w/cpp/container/set.html)
- `lower_bound` member:
  [cppreference set::lower_bound](https://en.cppreference.com/cpp/container/set/lower_bound)

## Java ordered containers

- `TreeMap`:
  [Oracle Java 17 TreeMap](https://docs.oracle.com/en/java/javase/17/docs/api/java.base/java/util/TreeMap.html)
- `NavigableMap`:
  [Oracle Java 21 NavigableMap](https://docs.oracle.com/en/java/javase/21/docs/api/java.base/java/util/NavigableMap.html)

## Python sorted lookup

- `bisect`:
  [Python bisect docs](https://docs.python.org/3.14/library/bisect.html)

## Notes

- `TreeMap` is documented by Oracle as a Red-Black-tree-based `NavigableMap`.
- PBDS order statistics are GNU extensions, not standard C++.
- `std::set` provides ordered lookup such as `lower_bound`, but not built-in order statistics.


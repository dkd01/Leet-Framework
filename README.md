# LeetCode Interview Framework

This directory is the working setup for the DSA framework from our chat.

The goal is not to become a competitive-programming encyclopedia. The ceiling is **LeetCode Hard for interviews**. Codeforces is useful only as inspiration for hybrid thinking, not as the training target.

## How to use this folder

1. Start with `LEETCODE_INTERVIEW_FRAMEWORK.md`.
2. Use `practice_ladders/leetcode_ladder.md` to pick the next problem.
3. Before coding, run the 7-minute diagnosis loop.
4. After solving, add one entry to `notes/solved_log.md`.
5. If the problem teaches or sharpens a pattern, update `notes/pattern_gists.md`.
6. For misses, write a short post-mortem in `postmortems/`.

## Directory map

```text
LeetCode_Interview_Framework/
  DATA_STRUCTURE_TOOLKIT.md
  README.md
  CHAT_CONTEXT.md
  LEETCODE_INTERVIEW_FRAMEWORK.md
  source/
    RUNBOOK.md
  notes/
    data_structure_catalog.md
    pattern_gists.md
    solved_log.md
    taxonomy_map.md
  practice_ladders/
    data_structure_ladder.md
    leetcode_ladder.md
  postmortems/
    TEMPLATE.md
  snippets/
    binary_search_answer.cpp
    dijkstra.cpp
    dsu.cpp
    fenwick.cpp
    graph_bfs.cpp
    pbds_ordered_set.cpp
    tree_dfs.cpp
```

## Current direction

- Optimize for LeetCode interviews.
- Level: comfortable around CF 1600-1800 intuition, but do not train beyond LeetCode Hard.
- Primary language: C++17.
- Secondary references: Python and Java pseudocode/notes where useful.
- Artifact style: Markdown handbook plus living notes.
- Main system: diagnosis tree + deeper post-mortem loop.

## The core loop

```text
statement signals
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

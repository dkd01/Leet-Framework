# Chat Context

This file captures the decisions from the setup conversation so the framework stays pointed in the right direction.

## User direction

- Optimize for **LeetCode interviews**, not Codeforces.
- Difficulty ceiling: **LeetCode Hard**.
- Current comfort: roughly Codeforces 1600-1800 intuition.
- Use Codeforces only to learn how hard problems combine ideas, not as the target problem set.
- Primary language: **C++17**.
- Include Python and Java notes/pseudocode where they clarify tradeoffs.
- Final artifact should be a **Markdown handbook**.
- Include a decision-making checklist and a deeper post-mortem analysis system.
- Focus on popular LeetCode patterns and LeetCode contest-style Hard problems.
- VS Code/setup should stay basic; framework over tooling.
- Build a taxonomy so problems can be classified against patterns.

## Working principle

Every problem should be reduced through this chain:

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

## What this system is not

It is not a full competitive-programming roadmap. Avoid expanding into heavy CP topics unless a specific interview target demands them.

Out of current scope:

- Heavy-light decomposition
- Persistent segment trees
- Convex hull trick
- Li Chao tree
- Suffix automaton
- Advanced flow algorithms
- FFT/NTT
- Mo's algorithm
- DSU rollback


# Member 2 — AVL Tree and Smart Search

## Files
- `AVLTree.h` / `AVLTree.cpp` — Custom self-balancing AVL Tree with height tracking, balance factors, LL / RR / LR / RL rotations, rotation history logging, duplicate-name ID lists per node, and pruned prefix range search.
- `SmartSearch.h` / `SmartSearch.cpp` — Case-insensitive normalization layer connecting Contact and Document names to the AVL Tree.
- `test_avl.cpp` — Verifies empty trees, all four rotations (`LL`, `RR`, `LR`, `RL`), duplicate names, prefix queries, missing keys, and balance invariants across deletions.

## Complexity
- Insert / Delete: **O(log n)** guaranteed.
- Exact Name / Prefix Range Search: **O(log n + k)** where `k` is the number of matching IDs.

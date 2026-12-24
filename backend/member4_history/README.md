# Member 4 — Linked List, History and Storage

## Files
- `LinkedList.h` / `LinkedList.cpp` — Custom doubly linked list supporting O(1) head insertion, move-to-front relinking on re-access, node removal by ID, clear history, and bidirectional JSON visualization.
- `HistoryManager.h` / `HistoryManager.cpp` — Coordinates recently accessed and recently added doubly linked lists alongside a custom binary Max-Heap (`AccessMaxHeap`) for top-K frequently accessed ranking.
- `FileStorage.h` / `FileStorage.cpp` — Atomic local JSON persistence (`contacts.json`, `documents.json`, `history.json`) via write-to-temp + rename.
- `test_history.cpp` — Tests LRU ordering, node deletion, Max-Heap ranking, and disk round-trip persistence.

## Complexity
- Insert at head: **O(1)**.
- Remove by ID / move-to-front lookup: **O(n)** traversal + **O(1)** pointer relink.
- Top-K frequent ranking via Max-Heap: **O(n + k log n)**.

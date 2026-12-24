# SmartIndex Architecture

## High-Level Flow

```text
React Frontend (Vite + Tailwind CSS)
        │  HTTP JSON (/api/*)
        ▼
Express Reverse Proxy (server.ts :3000)
        │  HTTP JSON (127.0.0.1:8080)
        ▼
C++17 REST Backend (Crow or Built-in POSIX HttpServer)
        │
        ▼
RecordManager (Member 5 — Central Mutex-Protected Coordinator)
   ├── ExactSearch / HashTable (Member 1)      ── ID, Phone, Email -> O(1) avg
   ├── SmartSearch / AVLTree (Member 2)        ── Name & Prefix    -> O(log n + k)
   ├── RecordOrdering / BST (Member 3)         ── Alphabetical     -> O(n) traversal
   ├── HistoryManager / DLL + MaxHeap (M4)     ── Recent & Top-K   -> O(1) head / O(k log n)
   ├── UndoStack (Member 5)                    ── LIFO Undo Delete -> O(1) push/pop
   └── FileStorage (Member 4)                  ── contacts.json, documents.json, history.json
```

## Consistency Guarantee
Every record receives a unique ID (`CON-xxxx` for contacts, `DOC-xxxx` for documents). All indexes store ID references pointing to the single canonical record vector owned by `RecordManager`.

On every mutation (`create`, `update`, `delete`):
1. Validate input format first.
2. Check duplicate normalized phone/email in `ExactSearch` (rejecting with HTTP `409` before modifying anything).
3. Update all four DSA indexes atomically under a mutex lock.
4. Persist updated JSON files atomically using temp-file + rename.

On application restart, `RecordManager` loads the three JSON files and calls `rebuildAllIndexes()` to reconstruct every hash bucket, AVL node, BST node, and history counter cleanly.

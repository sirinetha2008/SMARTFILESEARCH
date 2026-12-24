# Member 1 — Hashing and Exact Search

## Files
- `HashTable.h` / `HashTable.cpp` — Manual prime-sized hash table using FNV-1a 64-bit hashing and separate chaining (singly linked bucket lists). Automatically rehashes when load factor exceeds `0.85`.
- `ExactSearch.h` / `ExactSearch.cpp` — Manages three independent `HashTable` instances indexing unique IDs, normalized phone numbers (digits only), and normalized emails (trimmed lowercase) with duplicate detection.
- `test_hashing.cpp` — Standalone unit tests verifying empty tables, collisions, rehashing, normalization, duplicate detection, and stale-entry cleanup during updates.

## Complexity
- Insert / Search / Delete: **O(1)** average, **O(n)** worst-case when all keys collide into one bucket.
- Duplicate Detection: **O(1)** average.

# Testing Guide & Verified Results

## Running All 5 Test Suites (Linux / macOS / WSL)
```bash
cd backend
make run-tests
```

## Running with CMake + CTest
```bash
cd backend
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Running Live from the Web Interface
Open **Team & Tests** in the SmartIndex UI and click **Run All C++ Unit Tests**. The Express backend executes the actual compiled C++17 binaries and streams stdout plus execution duration.

## Verified Execution Output (g++ 12.2.0, `-std=c++17 -O2 -Wall -Wextra`)
All five standalone test executables compiled with zero warnings and passed:
- `test_hashing` (Member 1): `[Member 1] All Hashing & ExactSearch tests PASSED.`
- `test_avl` (Member 2): `[Member 2] All AVL Tree & SmartSearch tests PASSED.`
- `test_bst` (Member 3): `[Member 3] All BST & RecordOrdering tests PASSED.`
- `test_history` (Member 4): `[Member 4] All LinkedList, HistoryManager & FileStorage tests PASSED.`
- `test_integration` (Member 5): `[Member 5] All Integration & Restart Persistence tests PASSED.`

Covered edge cases:
- Empty data structures (search, delete, traversal, validation).
- Forced hash collisions and automatic prime rehashing.
- Duplicate phone/email blocking with format normalization and self-exclusion on update.
- All four AVL rotations (`LL`, `RR`, `LR`, `RL`) and balance verification after deletions.
- Duplicate-name storage and selective single-ID removal.
- Case-insensitive prefix search and missing-key handling.
- BST root deletion (2 children), traversal ordering, and strict invariant check.
- Doubly linked list LRU move-to-front, deletion, and Max-Heap ranking.
- Delete + Undo Stack restoration and JSON persistence across simulated restarts.

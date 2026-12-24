# SmartIndex — File/Contact Indexing and Smart Search System

**Group 10 · Aurora University · Advanced Data Structures and Algorithms (C++17)**

SmartIndex is a full-stack personal information management system combining a **real, manually implemented C++17 DSA backend** with a modern, Netflix-inspired React + Tailwind CSS frontend.

No core data structures are replaced with JavaScript arrays, SQL, `std::map`, or `std::unordered_map`. Every search, duplicate check, AVL rotation, BST traversal, LRU history update, Max-Heap ranking, Undo Stack restore, and JSON file write executes inside the compiled C++17 backend.

## Team Structure

- **Member 1** (`backend/member1_hashing/`): Custom Hash Table (FNV-1a + Separate Chaining), `ExactSearch`, duplicate detection.
- **Member 2** (`backend/member2_avl/`): Self-Balancing AVL Tree (LL/RR/LR/RL rotations), duplicate-name ID lists, `SmartSearch`, prefix range queries.
- **Member 3** (`backend/member3_bst/`): Custom BST, inorder/preorder/postorder traversals, alphabetical sorting, strict BST validation.
- **Member 4** (`backend/member4_history/`): Doubly Linked List LRU history, Binary Max-Heap top-K ranking, atomic JSON `FileStorage`.
- **Member 5** (`backend/member5_integration/`): `RecordManager`, Crow + POSIX HTTP REST API (`ApiRoutes`), LIFO `UndoStack`, CSV import/export, React UI.

## Quick Start — Linux / macOS / WSL

```bash
# 1. Build and test the C++17 backend
cd backend
make -j4 all
make run-tests

# 2. Run the full-stack app (Express proxy launches backend/smartindex_server automatically)
cd ..
npm install
npm run dev
```

Open `http://localhost:3000`.

## Windows + VS Code Setup (with Crow REST API & CMake)

1. Install **Visual Studio Build Tools** (Desktop development with C++) or **MinGW-w64** (`g++` with C++17 support), **CMake 3.16+**, **Git**, and **Node.js 20+**.
2. Install VS Code extensions: *C/C++ (Microsoft)* and *CMake Tools*.
3. To build with the full **Crow REST API framework**:
   ```powershell
   cd backend
   cmake -B build -DUSE_CROW=ON
   cmake --build build --config Release
   ctest --test-dir build -C Release --output-on-failure
   .\build\Release\smartindex_server.exe --port 8080 --data .\data
   ```
   *(To build standalone without downloading Crow/Asio, omit `-DUSE_CROW=ON`.)*
4. In a second terminal from the project root:
   ```powershell
   npm install
   npm run dev
   ```

## REST API Endpoints

- `GET /api/contacts`, `POST /api/contacts`, `PUT /api/contacts/:id`, `DELETE /api/contacts/:id`
- `GET /api/documents`, `POST /api/documents`, `PUT /api/documents/:id`, `DELETE /api/documents/:id`
- `GET /api/search?q=...`, `GET /api/search/prefix?prefix=...`, `GET /api/search/benchmark?q=...`
- `GET /api/records/:id`, `GET /api/records/alphabetical?order=asc|desc`
- `GET /api/history/recent`, `GET /api/history/frequent`, `DELETE /api/history`
- `GET /api/dashboard/stats`
- `GET /api/dsa/hashing`, `GET /api/dsa/avl`, `GET /api/dsa/bst`, `GET /api/dsa/linkedlist`
- `POST /api/undo`, `GET /api/export/csv?target=contacts|documents`, `POST /api/import/csv`
- `GET /api/project/tests` (executes the 5 compiled C++ unit test binaries)
- `GET /api/project/export` (downloads the full SmartIndex source archive `.tar.gz`)

## Documentation
- [Architecture](docs/Architecture.md)
- [Team Contributions](docs/TeamContributions.md)
- [Algorithms](docs/Algorithms.md)
- [Time Complexity](docs/TimeComplexity.md)
- [Testing & Verified Results](docs/Testing.md)
- [Viva Questions & Answers](docs/VivaQuestions.md)

*Note on environment:* In this hosted workspace, `g++ 12.2.0` and `make` are installed while `cmake` and Crow/Asio headers are not pre-installed. Therefore, the live backend runs the exact C++17 codebase compiled with `g++ -std=c++17 -O2 -pthread` using the lightweight POSIX HTTP adapter (`backend/member5_integration/HttpServer.h`), while `backend/CMakeLists.txt` supports full Crow builds locally (`-DUSE_CROW=ON`).

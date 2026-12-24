# Member 5 — Backend Integration and User Interface

## Files
- `RecordManager.h` / `RecordManager.cpp` — Thread-safe central coordinator unifying Member 1–4 indexes, input validation, duplicate prevention, unique ID generation, custom LIFO `UndoStack`, CSV import/export, and linear-vs-indexed search benchmarking.
- `ApiRoutes.h` / `ApiRoutes.cpp` — Maps all 20+ REST endpoints to `RecordManager` with standardized JSON responses and HTTP status codes.
- `HttpServer.h` — Built-in zero-dependency POSIX HTTP/1.1 adapter for standalone compilation when Crow/Asio headers are not installed.
- `main.cpp` — Server entry point supporting both **Crow REST API** (`-DSMARTINDEX_USE_CROW`) and the built-in POSIX server.
- `test_integration.cpp` — End-to-end CRUD, duplicate rejection, update propagation, Undo Stack, and simulated restart persistence test.

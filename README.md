# RopeTextBuffer — CO2003 Assignment 2

A text editor buffer implemented in C++ using an **AVL-balanced Rope** data structure, enabling efficient string manipulation at arbitrary positions.

## Features

- **Rope (AVL-based)** — Binary tree with fixed leaf chunk size of 8, supporting O(log n) insert, delete, split, concat, and character access
- **RopeTextBuffer** — Cursor-based text buffer built on Rope with insert, delete, replace, and search operations
- **HistoryManager** — Linear undo/redo history tracking insert, delete, move, and replace actions

## Project Structure

```
.
├── main.cpp                  # Entry point & test runner
├── main.h                    # cursor_error exception & EXPECT_EQ macro
├── RopeTextBuffer.h          # Class declarations (Rope, RopeTextBuffer, HistoryManager)
├── RopeTextBuffer.cpp        # Class implementations
└── test/
    ├── TestHelper.h          # Test utilities & white-box access helpers
    ├── test_private_rope.cpp # Internal Rope operations (rotate, rebalance, split, concat)
    ├── test_public_rope.cpp  # Public Rope API (insert, delete, charAt, substring)
    ├── test_rope_text_buffer.cpp
    ├── test_history.cpp
    └── test_undo_redo.cpp
```

## Build & Run

```bash
# Compile
g++ -o main main.cpp RopeTextBuffer.cpp -I . -std=c++17

# Run all tests
./main all

# Run a specific test
./main test_private_Split
```

## Rope Overview

| Operation | Complexity |
|-----------|-----------|
| `charAt` | O(log n) |
| `insert` | O(log n) |
| `deleteRange` | O(log n) |
| `split` / `concat` | O(log n) |
| `toString` | O(n) |

Each leaf node holds up to **8 characters** (`CHUNK_SIZE = 8`). Internal nodes store only `weight` (left subtree length) and AVL `balance` factor (`LH` / `EH` / `RH`).

## Undo / Redo Behaviour

| Action | Stored as | Data field |
|--------|-----------|------------|
| `insert(s)` | `insert` | inserted string |
| `deleteRange(n)` | `delete` | deleted string |
| `moveCursorLeft/Right()` | `move` | `"L"` / `"R"` |
| `moveCursorTo(i)` | `move` | `"J"` |
| `replace(n, s)` | `replace` | replaced string |

History is stored as a flat list with a `currentIndex` pointer — undo moves the pointer back, redo moves it forward. Performing a new `insert` or `delete` truncates any future redo entries.

## Course

**CO2003 — Data Structures & Algorithms**  
Ho Chi Minh City University of Technology (HCMUT), Semester 3 — 2024/2025

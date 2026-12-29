# Generalised Data Structures Library

**Technology:** C++ Programming (Header-Only Templates, C++11+)

## Project Overview

This project is a **C++ library of generic data structures** providing **object-oriented, template-based implementations** designed to be reused with any data type (`int`, `float`, `double`, `std::string`, and custom objects).

It offers ready-to-use fundamental and helper operations—built with clean OOP principles, modular header organization, and Rule of 3 deep-copy safety—making it suitable for both academic learning and reusable client integration.

---

## Key Features

### Linear Data Structures *(Implemented)*
- **Singly Linear Linked List** (`singly_ll<T>`)
- **Singly Circular Linked List** (`singly_cl<T>`)
- **Doubly Linear Linked List** (`doubly_ll<T>`)
- **Doubly Circular Linked List** (`doubly_cl<T>`)
- **Stack — LIFO** (`stack<T>`)
- **Queue — FIFO** (`queue<T>`)

### Non-Linear Data Structures *(Planned)*
- **Binary Search Tree (BST)** with insert, delete, and traversal operations

### Generic Implementation
- Uses **C++ templates** for data-type independence.
- Same implementation works with integers, floating-point numbers, strings, and custom structs/classes (supporting `==`, `<<`, and default construction).

### Library Format
- Designed as a reusable **header-only C++ library**—include either the umbrella header `mystl.hpp` or just the specific container header you need.

---

## Project Structure

```text
generalised-data-structures-library/
├── include/
│   ├── mystl.hpp          # Umbrella header (includes all containers)
│   ├── detail/
│   │   └── node.hpp       # Shared Snode<T> and Dnode<T> structs
│   ├── singly_ll.hpp      # singly_ll<T>
│   ├── doubly_ll.hpp      # doubly_ll<T>
│   ├── singly_cl.hpp      # singly_cl<T>
│   ├── doubly_cl.hpp      # doubly_cl<T>
│   ├── stack.hpp          # stack<T>
│   └── queue.hpp          # queue<T>
├── test/
│   └── .gitkeep           # Placeholder for scratch testing
├── tests/
│   └── test_mystl.cpp     # Assertion-based test suite
├── examples/
│   └── main.cpp           # Usage example
├── .gitignore
├── LICENSE
└── README.md
```

---

## API Summary

| Header | Class | Operations |
| --- | --- | --- |
| `singly_ll.hpp` | `singly_ll<T>` | `insert_first`, `insert_last`, `insert_at_pos`, `delete_first`, `delete_last`, `delete_at_pos`, `display`, `count`, `reverse_ll`, `search`, `count_freq`, `generate_ll`, `clear`, `to_array` |
| `doubly_ll.hpp` | `doubly_ll<T>` | `insert_first`, `insert_last`, `insert_at_pos`, `delete_first`, `delete_last`, `delete_at_pos`, `display`, `reverse_display`, `count`, `search`, `count_freq`, `generate_ll`, `clear`, `to_array` |
| `singly_cl.hpp` | `singly_cl<T>` | `insert_first`, `insert_last`, `insert_at_pos`, `delete_first`, `delete_last`, `delete_at_pos`, `display`, `count`, `search`, `count_freq`, `generate_ll`, `clear`, `to_array` |
| `doubly_cl.hpp` | `doubly_cl<T>` | `insert_first`, `insert_last`, `insert_at_pos`, `delete_first`, `delete_last`, `delete_at_pos`, `display`, `count`, `count_freq`, `search`, `generate_ll`, `clear`, `to_array` |
| `stack.hpp` | `stack<T>` | `push`, `pop`, `peek`, `display`, `count`, `search`, `generate_stack`, `clear`, `to_array` |
| `queue.hpp` | `queue<T>` | `enqueue`, `dequeue`, `front`, `rear`, `display`, `count`, `search`, `generate_queue`, `clear`, `to_array` |

---

## Usage

Include the full library:
```cpp
#include "mystl.hpp"
```

Or include an individual container:
```cpp
#include "stack.hpp"
```

---

## Build & Run

Requires a C++11 (or newer) compiler.

```bash
# Run example
g++ -std=c++17 -Wall -Wextra -Iinclude examples/main.cpp -o demo && ./demo

# Run assertion test suite
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_mystl.cpp -o test_mystl && ./test_mystl
```

---

## Implementation Notes

- Positions in `insert_at_pos` and `delete_at_pos` are **1-based**.
- `pop()`, `peek()`, `dequeue()`, `front()`, and `rear()` throw `std::underflow_error` when empty.
- `generate_ll()`, `generate_stack()`, and `generate_queue()` throw `std::invalid_argument` if given `nullptr` with `iSize > 0`.
- `generate_stack(Arr, iSize)` places `Arr[0]` at the **top** of the stack.
- `to_array()` returns a heap-allocated `T*` (or `nullptr` if empty); callers must release it with `delete[]`.
- All 6 classes implement deep copy construction and copy assignment (Rule of 3).

---

## Learning Outcomes

- Mastery of **C++ Object-Oriented Programming (OOP)** principles and Rule of 3 memory safety.
- Strong foundation in **linear data structures** (and expanding into non-linear structures).
- Implementation of **generic programming with C++ templates**.
- Practical experience with **linear search and frequency counting** across linked lists, stacks, and queues.
- Experience designing **reusable, modular header-only libraries** for C++ projects.

---

## License

MIT — see [LICENSE](LICENSE).

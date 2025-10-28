# LList - Circular Singly Linked List Module

This module provides a **circular singly linked list** implementation (without a sentinel node) wrapped in a modern C++ RAII-friendly class.

## Features

- **RAII semantics**: Automatic memory management, no manual memory handling needed
- **Full standard container interface**: Support for copy/move construction and assignment
- **Iterator support**: Range-based for loops and STL-compatible iterators
- **Circular structure**: Last node points back to head, allowing seamless circular traversal
- **Comprehensive API**: Insert/remove/access elements by index or value
- **Exception-safe**: Defensive checks with informative error messages

## Building

```bash
cd LList
make
```

The executable will be built in `output/main`.

## Running

### Run Automated Tests (Default)
```bash
./output/main
```

This runs a comprehensive test suite covering:
- Empty list edge cases
- Head/tail insertions and removals
- Mid-list insertions and removals
- Search operations (success and failure)
- Iterator functionality
- Circular structure verification
- Copy/move semantics
- RAII behavior

### Run Interactive Demo
```bash
./output/main --demo
```

Provides a menu-driven interface to:
- Insert elements at various positions
- Remove elements by index
- Search for values
- Display the list
- Demonstrate circular traversal

### Run Both Tests and Demo
```bash
./output/main --both
```

## API Documentation

The main class is `practice::llist::CircularList`, defined in `include/llist.hpp`.

### Example Usage

```cpp
#include "llist.hpp"
using practice::llist::CircularList;

// Construction
CircularList list{1, 2, 3, 4, 5};

// Insertion
list.push_front(0);      // [0, 1, 2, 3, 4, 5]
list.push_back(6);       // [0, 1, 2, 3, 4, 5, 6]
list.insert(3, 99);      // [0, 1, 2, 99, 3, 4, 5, 6]

// Removal
int removed = list.remove(0);  // removed = 0, list = [1, 2, 99, 3, 4, 5, 6]

// Access
int front = list.front();      // 1
int back = list.back();        // 6
int at_idx = list.at(2);       // 99

// Search
auto idx = list.index_of(99);  // std::optional<size_t>{2}
bool has = list.contains(4);   // true

// Iteration
for (int value : list) {
    // Process each value
}

// Circular traversal via raw nodes
auto* node = list.head();
for (size_t i = 0; i < list.size(); ++i) {
    // Process node->value
    node = node->next;  // Wraps around automatically
}
```

### Key Methods

- **Construction**: `CircularList()`, `CircularList({...})`, copy/move constructors
- **Capacity**: `empty()`, `size()`
- **Modification**: `push_front()`, `push_back()`, `insert()`, `remove()`, `clear()`
- **Access**: `front()`, `back()`, `at()`
- **Search**: `index_of()`, `contains()`
- **Traversal**: `begin()`, `end()` (iterators), `head()`, `tail()`, `advance()`
- **Utilities**: `swap()`

## Design Notes

- **No sentinel node**: The circular structure is maintained by having the tail's `next` pointer directly reference the head
- **Iterator model**: Iterators track a starting node and recognize when they've completed a full cycle
- **Exception safety**: Uses copy-and-swap idiom for assignment, throws informative exceptions on invalid operations
- **Zero I/O in library code**: All console interaction is confined to `main.cpp`

## Testing

The module includes assertion-based tests that verify:
- Correctness of all operations
- Edge case handling (empty list, single element, boundary indices)
- Memory safety (no leaks, proper RAII cleanup)
- Circular invariants (tail points to head)

Run `make && ./output/main` to execute the full test suite.

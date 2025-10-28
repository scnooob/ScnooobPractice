# CDLL - Circular Doubly Linked List

A robust, production-quality implementation of a circular doubly linked list with comprehensive documentation, error handling, and safety guarantees.

## Overview

This module provides a sentinel-based circular doubly linked list where:
- The sentinel head node maintains circular invariants (always points to itself when empty)
- All operations maintain the circular structure (last node points to head, head points back to last)
- The sentinel's `data` field stores the element count for O(1) length queries
- Operations validate inputs and handle errors gracefully

## Key Features

- **Memory Safety**: All allocations use `std::nothrow` and check for failures
- **No Console I/O**: Library code is pure logic; demos handle user interaction
- **Comprehensive Guards**: Prevents self-linking, null operations, and structure corruption
- **Bounded Traversal**: Uses stored length to avoid infinite loops in corrupted structures
- **Modern C++**: Namespace isolation, const correctness, STL integration

## API Reference

### Initialization

```cpp
bool ListInit(CDLL &head);
```
- Allocates and initializes a sentinel node
- Returns `false` if allocation fails
- **Postcondition**: `head->next == head && head->prior == head`

### Filling Lists

```cpp
bool ListFill(CDLL &head, const ElemType *elements, std::size_t count);
bool ListFill(CDLL &head, const Range &values);  // template overload
```
- Appends elements to the end of the list
- Maintains circular invariants after each insertion
- **Preconditions**: 
  - `head != nullptr`
  - `elements != nullptr` if `count > 0`
- **Returns**: `false` on null inputs, allocation failure, or overflow
- **Example**:
  ```cpp
  std::vector<int> data = {1, 2, 3};
  ListFill(list, data);
  ```

### Linking Lists

```cpp
bool ListLink(CDLL &first, CDLL &second, std::size_t *combinedLength = nullptr);
```
- Concatenates `second` after `first` while preserving circular structure
- The `second` list becomes empty and reusable (not destroyed)
- **Preconditions**:
  - Both lists must be non-null and initialized
  - Lists must be distinct (`first != second`)
  - Lists must not share nodes
- **Returns**: `false` if preconditions fail or overflow would occur
- **Complexity**: O(1)
- **Example**:
  ```cpp
  size_t totalSize = 0;
  if (ListLink(list1, list2, &totalSize)) {
      // list1 now contains all elements
      // list2 is empty but valid
  }
  ```

### Traversal & Inspection

```cpp
void PrintList(const CDLL head, std::ostream &out);
std::size_t ListLength(const CDLL head);
bool IsEmpty(const CDLL head);
std::vector<ElemType> ToVector(const CDLL head);
```

#### Safe Traversal Pattern

The recommended pattern for manual traversal:

```cpp
const std::size_t total = ListLength(head);
CDLN *current = head->next;
std::size_t count = 0;

while (current != head && count < total) {
    // Process current->data
    current = current->next;
    ++count;
}
```

Always include both termination conditions:
1. `current != head` (circular boundary)
2. `count < total` (guards against infinite loops in corrupted structures)

### Cleanup

```cpp
void DestroyList(CDLL &head);
```
- Frees all nodes including the sentinel
- Sets `head` to `nullptr`
- Safe to call on null or already-destroyed lists

## Circular Invariants

The implementation maintains these invariants:

1. **Empty List**: `head->next == head && head->prior == head`
2. **Non-Empty List**:
   - `head->next` points to the first data node
   - `head->prior` points to the last data node
   - Last node's `next` points back to `head`
   - First node's `prior` points back to `head`
3. **Length Tracking**: `head->data` stores the element count

## Error Handling

Operations fail gracefully and return `false` for:
- Null pointers
- Allocation failures
- Self-linking attempts
- Overflow conditions (exceeding `INT_MAX` elements)
- Lists sharing nodes

## Testing

The module includes comprehensive tests covering:
- Empty list operations
- Single and multiple element insertions
- All linking combinations (empty+empty, empty+non-empty, non-empty+non-empty)
- Boundary cases (large lists, multiple fills)
- Error conditions (null inputs, self-linking)

Run tests:
```bash
cd CDLL
make run
```

## Example Usage

```cpp
#include "cdll.h"
#include <iostream>
#include <vector>

using namespace cdll;

int main() {
    CDLL list = nullptr;
    if (!ListInit(list)) {
        std::cerr << "Initialization failed\n";
        return 1;
    }

    std::vector<int> data = {10, 20, 30};
    if (!ListFill(list, data)) {
        std::cerr << "Fill failed\n";
        DestroyList(list);
        return 1;
    }

    std::cout << "List length: " << ListLength(list) << "\n";
    PrintList(list, std::cout);

    // Link another list
    CDLL list2 = nullptr;
    ListInit(list2);
    ListFill(list2, std::vector<int>{40, 50});
    
    size_t total;
    if (ListLink(list, list2, &total)) {
        std::cout << "Combined length: " << total << "\n";
        PrintList(list, std::cout);
    }

    DestroyList(list);
    DestroyList(list2);
    return 0;
}
```

## Complexity Guarantees

| Operation | Time | Space |
|-----------|------|-------|
| ListInit | O(1) | O(1) |
| ListFill (n elements) | O(n) | O(n) |
| ListLink | O(1) | O(1) |
| ListLength | O(1) | O(1) |
| IsEmpty | O(1) | O(1) |
| PrintList | O(n) | O(1) |
| ToVector | O(n) | O(n) |
| DestroyList | O(n) | O(1) |

## Thread Safety

This implementation is **not thread-safe**. External synchronization is required for concurrent access.

## Design Notes

### Sentinel Node Benefits
- Eliminates special cases for empty lists
- Simplifies insertion/deletion logic
- Provides storage for metadata (element count)

### Why Store Length?
- Enables O(1) length queries
- Prevents infinite loops if structure becomes corrupted
- Useful for validation and diagnostics

### Why Reset Second List in ListLink?
Rather than invalidating the second list, we reset it to an empty state, allowing callers to continue using the list handle for new operations without re-initialization.

## Building

```bash
make        # Build executable
make run    # Build and run tests
make clean  # Remove build artifacts
```

Requires C++17 or later.

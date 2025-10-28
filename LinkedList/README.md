# LinkedList - Singly Linked List Implementation

This module provides a clean, well-documented implementation of a singly-linked list with a sentinel head node.

## Key Features

### Namespace Organization
All code is contained in the `linkedlist` namespace to avoid global namespace pollution. No `using namespace std;` in headers or implementation.

### Header Dependencies
The header explicitly includes its dependencies:
- `<cstddef>` for `std::size_t`
- `<stdexcept>` for exception types

### Type Definitions
- `ElemType`: The type of elements stored in the list (currently `int`)
- `LNode`: Node structure with `data` and `next` pointer
- `LinkList`: Pointer to a list node (typedef for `LNode*`)

### Core Functions

All core functions follow these conventions:
- **Position indices**: 1-based for retrieval/deletion operations, 0-based for insertion via `ListInsert`
- **Null head validation**: All functions throw `std::invalid_argument` if passed a null head pointer
- **Range validation**: All position-based functions throw `std::out_of_range` for invalid positions
- **Memory safety**: Allocation is checked; failures throw `std::bad_alloc`

#### Initialization and Destruction
- `void ListInit(LinkList& L)`: Initialize an empty list with a sentinel head node. Throws if `L` is not nullptr.
- `void ListDestroy(LinkList& L) noexcept`: Free all nodes including the head. Sets `L` to nullptr.

#### Query Operations
- `std::size_t ListLength(LinkList L)`: Return the number of data nodes (excluding head sentinel).
- `bool GetElem(LinkList L, std::size_t position, ElemType& e)`: Retrieve element at 1-based position.
- `LNode* GetNode(LinkList L, std::size_t position)`: Get pointer to node at 1-based position.
- `LNode* LocateElem(LinkList L, ElemType x)`: Find first node containing value `x`.

#### Insertion
- `bool ListInsert(LinkList& L, std::size_t position, ElemType x)`: Insert after 0-based position.
  - `position=0` inserts as first data node
  - `position=ListLength(L)` appends to tail
- `bool ListInsertH(LinkList& L, std::size_t position, ElemType x)`: Insert before 1-based position.
  - `position=1` inserts as first data node
  - `position=ListLength(L)+1` appends to tail

#### Deletion
- `bool NodeDel(LinkList& L, std::size_t position, ElemType& e)`: Delete node at 1-based position and return its value.
- `bool NodeDelByVal(LinkList& L, ElemType x)`: Delete first occurrence of value `x`. Returns `true` if found, `false` otherwise.

### RAII Helper: ListGuard

`ListGuard` is a move-only RAII wrapper that automatically destroys a list when it goes out of scope:

```cpp
LinkList list = nullptr;
ListInit(list);
ListGuard guard(list);
list = nullptr; // ownership transferred
// guard automatically destroys the list when it goes out of scope
```

### Bug Fixes

This revision fixes critical bugs present in the original implementation:

1. **GetElem infinite loop**: Position counter `i` was never incremented in the traversal loop (line 24 originally).
2. **NodeDel position bug**: Loop condition `while (p && 1 < pos-1)` was always false; counter `i` was never used (line 86 originally).
3. **ListInsertH tail rejection**: Function incorrectly rejected valid tail insertions by checking `!prev->next` (line 75 originally).

All loops now use consistent patterns with clear loop invariants and proper position counting.

### Higher-Level Operations

The following utility functions are retained for compatibility with the demo program:
- `ListCreateH()`: Interactively create a list via head insertion
- `ListCreateT()`: Interactively create a list via tail insertion
- `ListPrint(LinkList L)`: Print list contents
- `DelX(LinkList& L, ElemType x)`: Delete all nodes with value `x`
- `DelMin(LinkList& L, ElemType& minVal)`: Delete minimum value node
- `ListRevert(LinkList& L)`: Reverse list in place
- `DelBet(LinkList& L, ElemType a, ElemType b)`: Delete nodes with values between `a` and `b`
- `SplitList(...)`: Split list into odd/even positions
- `DelRep(LinkList& L)`: Remove duplicate values
- `MergeCommonElement(...)`: Merge common elements from two sorted lists
- `IntersectList(...)`: Compute intersection of two sorted lists
- `IsSubarray(...)`: Check if one list is a subsequence of another

## Testing

The module includes comprehensive unit tests in `src/test_linkedlist.cpp` that verify:
- Initialization and RAII cleanup
- Length computation
- Insertion at head, middle, and tail positions
- Retrieval by position and value
- Deletion by position and value
- Error handling for invalid positions and null pointers
- Boundary conditions (empty lists, single-element lists)

Build and run tests:
```bash
g++ -std=c++14 -Wall -Wextra -o test_linkedlist src/test_linkedlist.cpp src/LinkedList.cpp
./test_linkedlist
```

## Building the Demo

Compile the demo program:
```bash
g++ -std=c++14 -Wall -Wextra -o main_demo src/main.cpp src/LinkedList.cpp
```

The demo program provides an interactive console interface to exercise all list operations.

## Memory Safety

- All allocations rely on throwing `new`; allocation failures surface as `std::bad_alloc` and immediately unwind the stack.
- `ListDestroy` is marked `noexcept` and safely handles null pointers.
- Higher-level operations that create lists clean up on failure via `ListDestroy`.
- The RAII `ListGuard` provides automatic cleanup for exception-safe code.

Run with Valgrind to verify no memory leaks:
```bash
valgrind --leak-check=full ./test_linkedlist
```

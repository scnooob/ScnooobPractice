# Stack Module

A generic, header-only stack implementation in C++17 with safe memory management and exception-safe operations.

## Features

- **Template-based**: Works with any copyable or movable type (`Stack<T>`)
- **Safe memory management**: Backed by `std::vector`, no manual memory management required
- **Exception-safe operations**: Pop and peek return `std::optional` to avoid throwing on empty stack
- **Optional capacity management**: Configurable capacity constraints with overflow detection
- **Modern C++17**: Uses move semantics, `std::optional`, and `[[nodiscard]]` attributes

## API Overview

### Class: `ds::Stack<T>`

#### Construction

```cpp
Stack<int> stack;                          // Unbounded stack
Stack<int> bounded_stack(100);             // Stack with capacity limit of 100
```

#### Core Operations

| Operation | Time Complexity | Description |
|-----------|----------------|-------------|
| `push(value)` | Amortized O(1) | Adds an element to the top; throws `std::overflow_error` if at capacity |
| `pop()` | O(1) | Removes and returns the top element; returns `std::nullopt` if empty |
| `peek()` | O(1) | Returns a const reference to the top element; returns `std::nullopt` if empty |
| `clear()` | O(n) | Removes all elements |
| `size()` | O(1) | Returns the number of elements |
| `empty()` | O(1) | Checks if the stack is empty |
| `capacity()` | O(1) | Returns the configured capacity constraint (if any) |
| `set_capacity(cap)` | O(1) | Sets or removes the capacity constraint |

### Error Handling

- **Underflow**: `pop()` and `peek()` return `std::nullopt` when called on an empty stack (no exceptions)
- **Overflow**: `push()` throws `std::overflow_error` when the stack is at capacity
- **Invalid capacity**: Constructor and `set_capacity()` throw `std::invalid_argument` for invalid values

## Usage Examples

### Basic Operations

```cpp
#include "stack.hpp"
using namespace ds;

Stack<int> stack;

// Push elements
stack.push(10);
stack.push(20);
stack.push(30);

// Peek at top
if (auto top = stack.peek()) {
    std::cout << "Top: " << top->get() << std::endl;  // Output: 30
}

// Pop elements
while (auto val = stack.pop()) {
    std::cout << "Popped: " << *val << std::endl;
}
```

### Capacity Management

```cpp
// Create a bounded stack
Stack<int> stack(5);  // Maximum 5 elements

// Fill to capacity
for (int i = 0; i < 5; ++i) {
    stack.push(i);
}

// This will throw std::overflow_error
try {
    stack.push(999);
} catch (const std::overflow_error& e) {
    std::cerr << "Stack full!" << std::endl;
}

// Dynamically adjust capacity
stack.set_capacity(10);              // Increase to 10
stack.set_capacity(std::nullopt);    // Remove limit (unbounded)
```

### Template Instantiation

```cpp
// Stack of strings
Stack<std::string> str_stack;
str_stack.push("Hello");
str_stack.push("World");

// Stack of custom types
struct Point { int x, y; };
Stack<Point> point_stack;
point_stack.push({1, 2});
```

## Building and Testing

### Build the demo program

```bash
cd Stack
make
```

### Run automated tests

```bash
make run
```

The test suite includes:
- Basic push/pop/peek operations
- Underflow handling
- Capacity constraints and overflow detection
- Clear operation
- String stack (template instantiation)
- Dynamic capacity adjustment
- Stress test (10,000 operations)
- Move semantics
- Copy and assignment operations

### Clean build artifacts

```bash
make clean
```

## Implementation Details

### Memory Management

The stack uses `std::vector<T>` as the underlying storage, providing:
- Automatic memory management (no manual `new`/`delete`)
- Exception safety guarantees
- Efficient amortized O(1) push operations through exponential growth

### Space Complexity

- Base overhead: O(1) for stack metadata
- Element storage: O(n) where n is the number of stored elements
- The stack reserves capacity as needed but never shrinks automatically

### Thread Safety

This implementation is **not thread-safe**. If you need concurrent access, wrap the stack in appropriate synchronization primitives (e.g., `std::mutex`).

## Design Decisions

1. **`std::optional` for pop/peek**: Returns `std::nullopt` instead of throwing exceptions for empty stack operations, allowing for more elegant control flow
2. **Separate push overloads**: Provides both copy and move versions for optimal performance
3. **`[[nodiscard]]` attribute**: Prevents accidentally ignoring the return values of `pop()` and `peek()`
4. **Header-only**: Template implementation is entirely in the header for ease of use
5. **Namespace**: All stack code is in the `ds` namespace to avoid conflicts

## Comparison with std::stack

| Feature | `ds::Stack<T>` | `std::stack<T>` |
|---------|----------------|-----------------|
| Capacity limits | ✓ Optional | ✗ None |
| Exception-safe pop | ✓ Returns optional | ✗ Throws or UB |
| Direct size query | ✓ Yes | ✓ Yes |
| Clear operation | ✓ Built-in | ✗ Requires workaround |
| Underlying container | `std::vector` (fixed) | Configurable adapter |

## Contributing

When modifying the stack implementation:
1. Run the test suite to ensure correctness
2. Update the complexity annotations in comments
3. Add new test cases for any new functionality
4. Follow the existing code style and documentation format

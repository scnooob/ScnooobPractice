#include "../include/stack.hpp"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

using namespace ds;
using std::cout;
using std::endl;

template <typename T>
void print_stack_status(const Stack<T>& stack, const std::string& prefix = "") {
    cout << prefix << "Stack size: " << stack.size() 
         << ", empty: " << (stack.empty() ? "true" : "false");
    if (stack.capacity()) {
        cout << ", capacity: " << *stack.capacity();
    }
    cout << endl;
}

void test_basic_operations() {
    cout << "\n=== Test 1: Basic Push/Pop Operations ===" << endl;
    
    Stack<int> stack;
    assert(stack.empty());
    assert(stack.size() == 0);
    
    cout << "Pushing elements: 10, 20, 30" << endl;
    stack.push(10);
    stack.push(20);
    stack.push(30);
    
    print_stack_status(stack, "After pushes: ");
    assert(stack.size() == 3);
    assert(!stack.empty());
    
    auto top = stack.peek();
    assert(top.has_value());
    cout << "Top element (peek): " << top.value().get() << endl;
    assert(top.value().get() == 30);
    
    auto val1 = stack.pop();
    assert(val1.has_value());
    cout << "Popped: " << *val1 << endl;
    assert(*val1 == 30);
    
    auto val2 = stack.pop();
    assert(val2.has_value());
    cout << "Popped: " << *val2 << endl;
    assert(*val2 == 20);
    
    print_stack_status(stack, "After two pops: ");
    assert(stack.size() == 1);
    
    cout << "✓ Basic operations test passed!" << endl;
}

void test_underflow_handling() {
    cout << "\n=== Test 2: Underflow Handling ===" << endl;
    
    Stack<int> stack;
    
    cout << "Attempting to pop from empty stack..." << endl;
    auto val = stack.pop();
    assert(!val.has_value());
    cout << "Pop returned std::nullopt (expected behavior)" << endl;
    
    cout << "Attempting to peek at empty stack..." << endl;
    auto top = stack.peek();
    assert(!top.has_value());
    cout << "Peek returned std::nullopt (expected behavior)" << endl;
    
    cout << "✓ Underflow handling test passed!" << endl;
}

void test_capacity_constraints() {
    cout << "\n=== Test 3: Capacity Constraints ===" << endl;
    
    Stack<int> stack(5);
    print_stack_status(stack, "Created stack with capacity 5: ");
    
    cout << "Pushing 5 elements..." << endl;
    for (int i = 1; i <= 5; ++i) {
        stack.push(i * 10);
        cout << "  Pushed: " << (i * 10) << " (size: " << stack.size() << ")" << endl;
    }
    
    print_stack_status(stack, "After pushing 5 elements: ");
    
    cout << "Attempting to push beyond capacity..." << endl;
    bool overflow_caught = false;
    try {
        stack.push(999);
    } catch (const std::overflow_error& e) {
        cout << "Caught overflow_error: " << e.what() << endl;
        overflow_caught = true;
    }
    assert(overflow_caught);
    
    cout << "Removing some elements and verifying..." << endl;
    (void)stack.pop();
    (void)stack.pop();
    print_stack_status(stack, "After two pops: ");
    
    cout << "Pushing one more element..." << endl;
    stack.push(100);
    print_stack_status(stack, "After push: ");
    assert(stack.size() == 4);
    
    cout << "✓ Capacity constraints test passed!" << endl;
}

void test_clear_operation() {
    cout << "\n=== Test 4: Clear Operation ===" << endl;
    
    Stack<int> stack;
    
    cout << "Pushing 10 elements..." << endl;
    for (int i = 1; i <= 10; ++i) {
        stack.push(i);
    }
    print_stack_status(stack, "After pushes: ");
    
    cout << "Clearing stack..." << endl;
    stack.clear();
    print_stack_status(stack, "After clear: ");
    assert(stack.empty());
    assert(stack.size() == 0);
    
    cout << "Pushing elements after clear..." << endl;
    stack.push(42);
    assert(stack.size() == 1);
    auto top = stack.peek();
    assert(top.has_value() && top.value().get() == 42);
    
    cout << "✓ Clear operation test passed!" << endl;
}

void test_string_stack() {
    cout << "\n=== Test 5: String Stack (Template Instantiation) ===" << endl;
    
    Stack<std::string> stack;
    
    cout << "Pushing strings..." << endl;
    stack.push("Hello");
    stack.push("World");
    stack.push("Stack");
    
    print_stack_status(stack, "After pushes: ");
    
    cout << "Popping and displaying strings:" << endl;
    while (!stack.empty()) {
        auto val = stack.pop();
        if (val) {
            cout << "  Popped: \"" << *val << "\"" << endl;
        }
    }
    
    assert(stack.empty());
    cout << "✓ String stack test passed!" << endl;
}

void test_dynamic_capacity_adjustment() {
    cout << "\n=== Test 6: Dynamic Capacity Adjustment ===" << endl;
    
    Stack<int> stack(3);
    print_stack_status(stack, "Initial: ");
    
    cout << "Filling to capacity (3 elements)..." << endl;
    stack.push(1);
    stack.push(2);
    stack.push(3);
    
    cout << "Increasing capacity to 5..." << endl;
    stack.set_capacity(5);
    print_stack_status(stack, "After capacity increase: ");
    
    cout << "Pushing two more elements..." << endl;
    stack.push(4);
    stack.push(5);
    print_stack_status(stack, "After pushes: ");
    assert(stack.size() == 5);
    
    cout << "Attempting to set capacity below current size..." << endl;
    bool exception_caught = false;
    try {
        stack.set_capacity(2);
    } catch (const std::invalid_argument& e) {
        cout << "Caught invalid_argument: " << e.what() << endl;
        exception_caught = true;
    }
    assert(exception_caught);
    
    cout << "Removing capacity constraint (unbounded)..." << endl;
    stack.set_capacity(std::nullopt);
    print_stack_status(stack, "After removing constraint: ");
    
    cout << "✓ Dynamic capacity adjustment test passed!" << endl;
}

void stress_test() {
    cout << "\n=== Test 7: Stress Test (10000 operations) ===" << endl;
    
    Stack<int> stack;
    const int num_ops = 10000;
    
    cout << "Pushing " << num_ops << " elements..." << endl;
    for (int i = 0; i < num_ops; ++i) {
        stack.push(i);
    }
    assert(stack.size() == num_ops);
    cout << "  Stack size: " << stack.size() << endl;
    
    cout << "Popping all elements and verifying LIFO order..." << endl;
    for (int i = num_ops - 1; i >= 0; --i) {
        auto val = stack.pop();
        assert(val.has_value());
        assert(*val == i);
    }
    assert(stack.empty());
    cout << "  All elements verified in correct LIFO order" << endl;
    
    cout << "✓ Stress test passed!" << endl;
}

void test_move_semantics() {
    cout << "\n=== Test 8: Move Semantics ===" << endl;
    
    Stack<std::vector<int>> stack;
    
    cout << "Creating vector and pushing via move..." << endl;
    std::vector<int> vec = {1, 2, 3, 4, 5};
    cout << "  Vector size before move: " << vec.size() << endl;
    stack.push(std::move(vec));
    cout << "  Vector size after move: " << vec.size() << " (should be 0 or unspecified)" << endl;
    
    assert(stack.size() == 1);
    auto top = stack.peek();
    assert(top.has_value());
    assert(top.value().get().size() == 5);
    
    cout << "  Stack top vector: [";
    const auto& top_vec = top.value().get();
    for (size_t i = 0; i < top_vec.size(); ++i) {
        if (i > 0) cout << ", ";
        cout << top_vec[i];
    }
    cout << "]" << endl;
    
    cout << "✓ Move semantics test passed!" << endl;
}

void test_copy_and_assignment() {
    cout << "\n=== Test 9: Copy and Assignment Operations ===" << endl;
    
    Stack<int> stack1;
    stack1.push(10);
    stack1.push(20);
    stack1.push(30);
    
    cout << "Original stack size: " << stack1.size() << endl;
    
    cout << "Copy construction..." << endl;
    Stack<int> stack2(stack1);
    assert(stack2.size() == stack1.size());
    cout << "  Copy size: " << stack2.size() << endl;
    
    cout << "Copy assignment..." << endl;
    Stack<int> stack3;
    stack3.push(999);
    stack3 = stack1;
    assert(stack3.size() == stack1.size());
    cout << "  Assignment copy size: " << stack3.size() << endl;
    
    cout << "Verifying independence of copies..." << endl;
    (void)stack1.pop();
    assert(stack1.size() != stack2.size());
    assert(stack2.size() == 3);
    cout << "  Original size after pop: " << stack1.size() << endl;
    cout << "  Copy size (unchanged): " << stack2.size() << endl;
    
    cout << "✓ Copy and assignment test passed!" << endl;
}

void run_all_tests() {
    cout << "\n╔════════════════════════════════════════════╗" << endl;
    cout << "║   Stack Implementation Test Suite         ║" << endl;
    cout << "╚════════════════════════════════════════════╝" << endl;
    
    test_basic_operations();
    test_underflow_handling();
    test_capacity_constraints();
    test_clear_operation();
    test_string_stack();
    test_dynamic_capacity_adjustment();
    stress_test();
    test_move_semantics();
    test_copy_and_assignment();
    
    cout << "\n╔════════════════════════════════════════════╗" << endl;
    cout << "║   All Tests Passed Successfully! ✓        ║" << endl;
    cout << "╚════════════════════════════════════════════╝" << endl;
}

int main() {
    try {
        run_all_tests();
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n✗ Test failed with exception: " << e.what() << endl;
        return 1;
    } catch (...) {
        std::cerr << "\n✗ Test failed with unknown exception" << endl;
        return 1;
    }
}

/**
 * @file main.cpp
 * @brief Demo and test harness for the CircularList module.
 */

#include "../include/llist.hpp"

#include <cassert>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using practice::llist::CircularList;

namespace {

void print_list(const CircularList& list, const std::string& label = "") {
    if (!label.empty()) {
        std::cout << label << ": ";
    }
    std::cout << "[ ";
    for (auto value : list) {
        std::cout << value << " ";
    }
    std::cout << "]  (size=" << list.size() << ")\n";
}

void test_construction_and_destruction() {
    std::cout << "\n=== Test: Construction and Destruction ===\n";

    CircularList empty;
    assert(empty.empty());
    assert(empty.size() == 0);
    std::cout << "✓ Default construction creates empty list\n";

    CircularList init_list{1, 2, 3, 4, 5};
    assert(init_list.size() == 5);
    assert(init_list.front() == 1);
    assert(init_list.back() == 5);
    print_list(init_list, "Initializer list {1,2,3,4,5}");
    std::cout << "✓ Initializer list construction\n";
}

void test_copy_and_move() {
    std::cout << "\n=== Test: Copy and Move Semantics ===\n";

    CircularList original{10, 20, 30};
    print_list(original, "Original");

    CircularList copy(original);
    print_list(copy, "Copy");
    assert(copy.size() == 3);
    assert(copy.front() == 10);
    original.push_back(40);
    print_list(original, "Original after modification");
    print_list(copy, "Copy should be unchanged");
    assert(copy.size() == 3);
    std::cout << "✓ Copy constructor creates independent copy\n";

    CircularList moved(std::move(original));
    print_list(moved, "Moved");
    assert(moved.size() == 4);
    assert(original.empty());
    std::cout << "✓ Move constructor transfers ownership\n";

    CircularList assigned;
    assigned = copy;
    print_list(assigned, "Copy assigned");
    assert(assigned.size() == 3);
    std::cout << "✓ Copy assignment works\n";

    CircularList move_assigned;
    move_assigned = std::move(moved);
    assert(move_assigned.size() == 4);
    assert(moved.empty());
    std::cout << "✓ Move assignment works\n";
}

void test_insertions() {
    std::cout << "\n=== Test: Insertions ===\n";

    CircularList list;

    list.push_front(3);
    print_list(list, "After push_front(3)");
    assert(list.size() == 1);
    assert(list.front() == 3);
    assert(list.back() == 3);

    list.push_front(2);
    print_list(list, "After push_front(2)");
    assert(list.size() == 2);
    assert(list.front() == 2);
    assert(list.back() == 3);

    list.push_back(4);
    print_list(list, "After push_back(4)");
    assert(list.size() == 3);
    assert(list.back() == 4);

    list.insert(0, 1);
    print_list(list, "After insert(0, 1)");
    assert(list.front() == 1);
    assert(list.size() == 4);

    list.insert(4, 5);
    print_list(list, "After insert(4, 5)");
    assert(list.back() == 5);
    assert(list.size() == 5);

    list.insert(2, 99);
    print_list(list, "After insert(2, 99)");
    assert(list.at(2) == 99);
    assert(list.size() == 6);

    std::cout << "✓ All insertion operations work correctly\n";
}

void test_removals() {
    std::cout << "\n=== Test: Removals ===\n";

    CircularList list{10, 20, 30, 40, 50};
    print_list(list, "Initial");

    int removed = list.remove(0);
    print_list(list, "After remove(0)");
    assert(removed == 10);
    assert(list.front() == 20);
    assert(list.size() == 4);

    removed = list.remove(list.size() - 1);
    print_list(list, "After remove(last)");
    assert(removed == 50);
    assert(list.back() == 40);
    assert(list.size() == 3);

    removed = list.remove(1);
    print_list(list, "After remove(1)");
    assert(removed == 30);
    assert(list.size() == 2);

    std::cout << "✓ All removal operations work correctly\n";
}

void test_element_access() {
    std::cout << "\n=== Test: Element Access ===\n";

    CircularList list{100, 200, 300, 400};
    print_list(list, "List");

    assert(list.at(0) == 100);
    assert(list.at(3) == 400);
    std::cout << "✓ at() returns correct values\n";

    list.at(2) = 999;
    assert(list.at(2) == 999);
    std::cout << "✓ at() allows modification\n";

    assert(list.front() == 100);
    assert(list.back() == 400);
    std::cout << "✓ front() and back() work\n";

    list.front() = 111;
    list.back() = 444;
    assert(list.at(0) == 111);
    assert(list.at(3) == 444);
    std::cout << "✓ front() and back() allow modification\n";
}

void test_search() {
    std::cout << "\n=== Test: Search Operations ===\n";

    CircularList list{5, 10, 15, 20, 25};
    print_list(list, "List");

    auto idx = list.index_of(15);
    assert(idx.has_value());
    assert(idx.value() == 2);
    std::cout << "✓ index_of(15) found at index 2\n";

    idx = list.index_of(999);
    assert(!idx.has_value());
    std::cout << "✓ index_of(999) returns nullopt for missing value\n";

    assert(list.contains(20));
    assert(!list.contains(99));
    std::cout << "✓ contains() works correctly\n";
}

void test_iterators() {
    std::cout << "\n=== Test: Iterator Support ===\n";

    CircularList list{1, 2, 3, 4, 5};
    print_list(list, "List");

    std::vector<int> collected;
    for (auto value : list) {
        collected.push_back(value);
    }
    assert(collected.size() == 5);
    assert(collected[0] == 1 && collected[4] == 5);
    std::cout << "✓ Range-based for loop works\n";

    collected.clear();
    for (auto it = list.begin(); it != list.end(); ++it) {
        collected.push_back(*it);
    }
    assert(collected.size() == 5);
    std::cout << "✓ Explicit iterator traversal works\n";

    CircularList empty;
    int count = 0;
    for ([[maybe_unused]] auto value : empty) {
        ++count;
    }
    assert(count == 0);
    std::cout << "✓ Empty list iteration terminates correctly\n";
}

void test_circular_structure() {
    std::cout << "\n=== Test: Circular Structure ===\n";

    CircularList list{1, 2, 3};
    print_list(list, "List");

    auto* node = list.head();
    assert(node != nullptr);
    std::cout << "Head node value: " << node->value << "\n";

    node = node->next;
    std::cout << "Next node value: " << node->value << "\n";

    node = node->next;
    std::cout << "Next node value: " << node->value << "\n";

    node = node->next;
    assert(node == list.head());
    std::cout << "✓ After 3 steps, wraps back to head (circular)\n";

    node = list.advance(list.head(), list.size() * 5);
    assert(node == list.head());
    std::cout << "✓ advance() wraps after full rotations\n";

    node = list.advance(list.head(), 10);
    assert(node != nullptr);
    assert(node->value == 2);
    std::cout << "✓ advance() handles large step counts (10 -> value 2)\n";
}

void test_edge_cases() {
    std::cout << "\n=== Test: Edge Cases ===\n";

    CircularList list;

    bool exception_caught = false;
    try {
        list.front();
    } catch (const std::logic_error&) {
        exception_caught = true;
    }
    assert(exception_caught);
    std::cout << "✓ front() on empty list throws\n";

    exception_caught = false;
    try {
        list.remove(0);
    } catch (const std::out_of_range&) {
        exception_caught = true;
    }
    assert(exception_caught);
    std::cout << "✓ remove() on empty list throws\n";

    list.push_back(42);
    int val = list.remove(0);
    assert(val == 42);
    assert(list.empty());
    std::cout << "✓ Single-element list can be cleared\n";

    list.push_back(1);
    list.push_back(2);
    list.clear();
    assert(list.empty());
    std::cout << "✓ clear() empties the list\n";
}

void test_raii_safety() {
    std::cout << "\n=== Test: RAII and Exception Safety ===\n";

    {
        CircularList temp{1, 2, 3, 4, 5};
        std::cout << "Created list in scope, size=" << temp.size() << "\n";
    }
    std::cout << "✓ List destroyed on scope exit (RAII)\n";

    CircularList list1{10, 20, 30};
    CircularList list2{40, 50};
    list1.swap(list2);
    assert(list1.size() == 2);
    assert(list2.size() == 3);
    assert(list1.front() == 40);
    assert(list2.front() == 10);
    std::cout << "✓ swap() exchanges contents correctly\n";
}

void interactive_demo() {
    std::cout << "\n=== Interactive Demo ===\n";
    CircularList list;

    while (true) {
        std::cout << "\n--- Menu ---\n";
        std::cout << "1. Push front\n";
        std::cout << "2. Push back\n";
        std::cout << "3. Insert at index\n";
        std::cout << "4. Remove from index\n";
        std::cout << "5. Display list\n";
        std::cout << "6. Search for value\n";
        std::cout << "7. Clear list\n";
        std::cout << "8. Show circular structure\n";
        std::cout << "0. Exit demo\n";
        std::cout << "Choice: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        if (choice == 0) {
            break;
        }

        try {
            switch (choice) {
                case 1: {
                    std::cout << "Enter value: ";
                    int val;
                    std::cin >> val;
                    list.push_front(val);
                    std::cout << "Pushed " << val << " to front.\n";
                    break;
                }
                case 2: {
                    std::cout << "Enter value: ";
                    int val;
                    std::cin >> val;
                    list.push_back(val);
                    std::cout << "Pushed " << val << " to back.\n";
                    break;
                }
                case 3: {
                    std::cout << "Enter index: ";
                    std::size_t idx;
                    std::cin >> idx;
                    std::cout << "Enter value: ";
                    int val;
                    std::cin >> val;
                    list.insert(idx, val);
                    std::cout << "Inserted " << val << " at index " << idx << ".\n";
                    break;
                }
                case 4: {
                    std::cout << "Enter index: ";
                    std::size_t idx;
                    std::cin >> idx;
                    int removed = list.remove(idx);
                    std::cout << "Removed " << removed << " from index " << idx << ".\n";
                    break;
                }
                case 5: {
                    print_list(list, "Current list");
                    break;
                }
                case 6: {
                    std::cout << "Enter value to search: ";
                    int val;
                    std::cin >> val;
                    auto idx = list.index_of(val);
                    if (idx.has_value()) {
                        std::cout << "Found " << val << " at index " << idx.value() << ".\n";
                    } else {
                        std::cout << "Value " << val << " not found.\n";
                    }
                    break;
                }
                case 7: {
                    list.clear();
                    std::cout << "List cleared.\n";
                    break;
                }
                case 8: {
                    if (list.empty()) {
                        std::cout << "List is empty.\n";
                    } else {
                        std::cout << "Circular traversal starting from head:\n";
                        auto* node = list.head();
                        for (std::size_t i = 0; i < list.size() + 2; ++i) {
                            std::cout << "  Step " << i << ": " << node->value;
                            if (i >= list.size()) {
                                std::cout << " (wrapped back)";
                            }
                            std::cout << "\n";
                            node = node->next;
                        }
                    }
                    break;
                }
                default:
                    std::cout << "Unknown option.\n";
            }
        } catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << "\n";
        }
    }

    std::cout << "Exiting demo.\n";
}

} // namespace

int main(int argc, char* argv[]) {
    std::cout << "========================================\n";
    std::cout << " LList Module: CircularList Demo\n";
    std::cout << "========================================\n";

    bool run_tests = true;
    bool run_demo = false;

    if (argc > 1) {
        std::string arg = argv[1];
        if (arg == "--demo" || arg == "-d") {
            run_tests = false;
            run_demo = true;
        } else if (arg == "--both" || arg == "-b") {
            run_demo = true;
        } else if (arg == "--help" || arg == "-h") {
            std::cout << "Usage: " << argv[0] << " [OPTIONS]\n";
            std::cout << "Options:\n";
            std::cout << "  (none)          Run automated tests only\n";
            std::cout << "  --demo, -d      Run interactive demo only\n";
            std::cout << "  --both, -b      Run tests then demo\n";
            std::cout << "  --help, -h      Show this help\n";
            return 0;
        }
    }

    if (run_tests) {
        std::cout << "\n*** Running Automated Tests ***\n";
        test_construction_and_destruction();
        test_copy_and_move();
        test_insertions();
        test_removals();
        test_element_access();
        test_search();
        test_iterators();
        test_circular_structure();
        test_edge_cases();
        test_raii_safety();
        std::cout << "\n✓✓✓ All tests passed! ✓✓✓\n";
    }

    if (run_demo) {
        interactive_demo();
    }

    return 0;
}

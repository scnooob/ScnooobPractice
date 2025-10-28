#include <iostream>
#include <cassert>
#include <vector>
#include <stdexcept>
#include "../include/dlistn.h"

void printVector(const std::vector<ElemType> &vec) {
    std::cout << "[";
    for (size_t i = 0; i < vec.size(); i++) {
        std::cout << vec[i];
        if (i < vec.size() - 1) std::cout << ", ";
    }
    std::cout << "]";
}

void testInitialization() {
    std::cout << "Test 1: Initialization" << std::endl;
    DList L = nullptr;
    assert(DListInit(L) == true);
    assert(L != nullptr);
    assert(L->next == L);
    assert(L->prior == L);
    assert(L->freq == 0);
    
    std::vector<ElemType> vec = ToVector(L);
    assert(vec.empty());
    
    DestroyList(L);
    assert(L == nullptr);
    std::cout << "  ✓ Initialization test passed" << std::endl;
}

void testListFillEmpty() {
    std::cout << "\nTest 2: ListFill with empty values" << std::endl;
    DList L = nullptr;
    assert(DListInit(L) == true);
    
    std::vector<ElemType> empty;
    assert(ListFill(L, empty) == false);
    
    std::vector<ElemType> vec = ToVector(L);
    assert(vec.empty());
    
    DestroyList(L);
    std::cout << "  ✓ Empty ListFill test passed" << std::endl;
}

void testListFillAndBasicStructure() {
    std::cout << "\nTest 3: ListFill basic structure" << std::endl;
    DList L = nullptr;
    assert(DListInit(L) == true);
    
    std::vector<ElemType> values = {10, 20, 30, 40, 50};
    assert(ListFill(L, values) == true);
    
    std::vector<ElemType> vec = ToVector(L);
    assert(vec == values);
    
    assert(L->next != L);
    assert(L->prior != L);
    assert(L->next->data == 10);
    assert(L->prior->data == 50);
    assert(L->prior->next == L);
    
    DestroyList(L);
    std::cout << "  ✓ ListFill basic structure test passed" << std::endl;
}

void testLocateMissing() {
    std::cout << "\nTest 4: Locate missing element" << std::endl;
    DList L = nullptr;
    assert(DListInit(L) == true);
    
    std::vector<ElemType> values = {10, 20, 30};
    assert(ListFill(L, values) == true);
    
    DNode *result = Locate(L, 99);
    assert(result == nullptr);
    
    std::vector<ElemType> vec = ToVector(L);
    assert(vec == values);
    
    DestroyList(L);
    std::cout << "  ✓ Locate missing element test passed" << std::endl;
}

void testLocateEmptyList() {
    std::cout << "\nTest 5: Locate in empty list" << std::endl;
    DList L = nullptr;
    assert(DListInit(L) == true);
    
    DNode *result = Locate(L, 10);
    assert(result == nullptr);
    
    DestroyList(L);
    std::cout << "  ✓ Locate in empty list test passed" << std::endl;
}

void testFrequencyIncrement() {
    std::cout << "\nTest 6: Frequency increment" << std::endl;
    DList L = nullptr;
    assert(DListInit(L) == true);
    
    std::vector<ElemType> values = {10, 20, 30};
    assert(ListFill(L, values) == true);
    
    DNode *node = Locate(L, 20);
    assert(node != nullptr);
    assert(node->freq == 1);
    
    node = Locate(L, 20);
    assert(node->freq == 2);
    
    node = Locate(L, 20);
    assert(node->freq == 3);
    
    DestroyList(L);
    std::cout << "  ✓ Frequency increment test passed" << std::endl;
}

void testFrequencyReordering() {
    std::cout << "\nTest 7: Frequency-based reordering" << std::endl;
    DList L = nullptr;
    assert(DListInit(L) == true);
    
    std::vector<ElemType> values = {10, 20, 30, 40, 50};
    assert(ListFill(L, values) == true);
    
    std::cout << "  Initial: ";
    printVector(ToVector(L));
    std::cout << std::endl;
    
    Locate(L, 50);
    std::cout << "  After 50(1): ";
    printVector(ToVector(L));
    std::cout << std::endl;
    assert(ToVector(L) == std::vector<ElemType>({50, 10, 20, 30, 40}));
    
    Locate(L, 30);
    std::cout << "  After 30(1): ";
    printVector(ToVector(L));
    std::cout << std::endl;
    assert(ToVector(L) == std::vector<ElemType>({50, 30, 10, 20, 40}));
    
    Locate(L, 30);
    std::cout << "  After 30(2): ";
    printVector(ToVector(L));
    std::cout << std::endl;
    assert(ToVector(L) == std::vector<ElemType>({30, 50, 10, 20, 40}));
    
    Locate(L, 10);
    std::cout << "  After 10(1): ";
    printVector(ToVector(L));
    std::cout << std::endl;
    assert(ToVector(L) == std::vector<ElemType>({30, 50, 10, 20, 40}));
    
    Locate(L, 10);
    std::cout << "  After 10(2): ";
    printVector(ToVector(L));
    std::cout << std::endl;
    assert(ToVector(L) == std::vector<ElemType>({30, 10, 50, 20, 40}));
    
    Locate(L, 10);
    std::cout << "  After 10(3): ";
    printVector(ToVector(L));
    std::cout << std::endl;
    assert(ToVector(L) == std::vector<ElemType>({10, 30, 50, 20, 40}));
    
    DestroyList(L);
    std::cout << "  ✓ Frequency-based reordering test passed" << std::endl;
}

void testStableOrdering() {
    std::cout << "\nTest 8: Stable ordering for equal frequencies" << std::endl;
    DList L = nullptr;
    assert(DListInit(L) == true);
    
    std::vector<ElemType> values = {10, 20, 30, 40};
    assert(ListFill(L, values) == true);
    
    Locate(L, 40);
    Locate(L, 30);
    Locate(L, 20);
    std::vector<ElemType> vec = ToVector(L);
    std::cout << "  After 40, 30, 20 each accessed once: ";
    printVector(vec);
    std::cout << std::endl;
    assert(vec == std::vector<ElemType>({40, 30, 20, 10}));
    
    DestroyList(L);
    std::cout << "  ✓ Stable ordering test passed" << std::endl;
}

void testMultipleAccesses() {
    std::cout << "\nTest 9: Multiple accesses demonstration" << std::endl;
    DList L = nullptr;
    assert(DListInit(L) == true);
    
    std::vector<ElemType> values = {1, 2, 3, 4, 5};
    assert(ListFill(L, values) == true);
    
    std::cout << "  Initial: ";
    printVector(ToVector(L));
    std::cout << std::endl;
    
    for (int i = 0; i < 3; i++) Locate(L, 3);
    std::cout << "  After 3 accesses to element 3: ";
    printVector(ToVector(L));
    std::cout << std::endl;
    
    for (int i = 0; i < 5; i++) Locate(L, 5);
    std::cout << "  After 5 accesses to element 5: ";
    printVector(ToVector(L));
    std::cout << std::endl;
    
    for (int i = 0; i < 4; i++) Locate(L, 1);
    std::cout << "  After 4 accesses to element 1: ";
    printVector(ToVector(L));
    std::cout << std::endl;
    
    std::vector<ElemType> final = ToVector(L);
    assert(final[0] == 5);
    assert(final[1] == 1);
    assert(final[2] == 3);
    
    DestroyList(L);
    std::cout << "  ✓ Multiple accesses test passed" << std::endl;
}

void testExceptionHandling() {
    std::cout << "\nTest 10: Exception handling" << std::endl;
    
    DList L = nullptr;
    try {
        ListFill(L, {1, 2, 3});
        assert(false);
    } catch (const std::logic_error&) {
        std::cout << "  ✓ ListFill correctly throws on uninitialized list" << std::endl;
    }
    
    try {
        Locate(L, 10);
        assert(false);
    } catch (const std::logic_error&) {
        std::cout << "  ✓ Locate correctly throws on uninitialized list" << std::endl;
    }
    
    std::cout << "  ✓ Exception handling test passed" << std::endl;
}

int main() {
    std::cout << "=== DListN Module Tests ===" << std::endl;
    std::cout << "Testing frequency-based self-organizing doubly linked list\n" << std::endl;
    
    testInitialization();
    testListFillEmpty();
    testListFillAndBasicStructure();
    testLocateMissing();
    testLocateEmptyList();
    testFrequencyIncrement();
    testFrequencyReordering();
    testStableOrdering();
    testMultipleAccesses();
    testExceptionHandling();
    
    std::cout << "\n=== All tests passed! ===" << std::endl;
    
    return 0;
}

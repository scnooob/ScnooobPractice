#include "../include/cdll.h"
#include <cassert>
#include <iostream>
#include <vector>

using namespace cdll;

void testEmptyList() {
    std::cout << "\n=== Test: Empty List ===" << std::endl;
    
    CDLL list = nullptr;
    assert(ListInit(list));
    assert(list != nullptr);
    assert(list->next == list);
    assert(list->prior == list);
    assert(IsEmpty(list));
    assert(ListLength(list) == 0);
    
    PrintList(list, std::cout);
    
    auto vec = ToVector(list);
    assert(vec.empty());
    
    DestroyList(list);
    assert(list == nullptr);
    
    std::cout << "Empty list test passed!" << std::endl;
}

void testSingleElement() {
    std::cout << "\n=== Test: Single Element ===" << std::endl;
    
    CDLL list = nullptr;
    assert(ListInit(list));
    
    std::vector<ElemType> data = {42};
    assert(ListFill(list, data));
    assert(!IsEmpty(list));
    assert(ListLength(list) == 1);
    
    assert(list->next != list);
    assert(list->next->data == 42);
    assert(list->next->next == list);
    assert(list->prior == list->next);
    
    PrintList(list, std::cout);
    
    auto vec = ToVector(list);
    assert(vec.size() == 1);
    assert(vec[0] == 42);
    
    DestroyList(list);
    std::cout << "Single element test passed!" << std::endl;
}

void testMultipleElements() {
    std::cout << "\n=== Test: Multiple Elements ===" << std::endl;
    
    CDLL list = nullptr;
    assert(ListInit(list));
    
    std::vector<ElemType> data = {1, 2, 3, 4, 5};
    assert(ListFill(list, data));
    assert(ListLength(list) == 5);
    
    PrintList(list, std::cout);
    
    auto vec = ToVector(list);
    assert(vec.size() == 5);
    for (size_t i = 0; i < 5; ++i) {
        assert(vec[i] == static_cast<int>(i + 1));
    }
    
    CDLN *current = list->next;
    for (int i = 1; i <= 5; ++i) {
        assert(current->data == i);
        current = current->next;
    }
    assert(current == list);
    
    assert(list->prior->data == 5);
    
    DestroyList(list);
    std::cout << "Multiple elements test passed!" << std::endl;
}

void testLinkEmptyLists() {
    std::cout << "\n=== Test: Link Empty Lists ===" << std::endl;
    
    CDLL list1 = nullptr;
    CDLL list2 = nullptr;
    assert(ListInit(list1));
    assert(ListInit(list2));
    
    size_t length = 0;
    assert(ListLink(list1, list2, &length));
    assert(length == 0);
    assert(IsEmpty(list1));
    assert(IsEmpty(list2));
    
    DestroyList(list1);
    DestroyList(list2);
    std::cout << "Link empty lists test passed!" << std::endl;
}

void testLinkEmptyToNonEmpty() {
    std::cout << "\n=== Test: Link Empty to Non-Empty ===" << std::endl;
    
    CDLL list1 = nullptr;
    CDLL list2 = nullptr;
    assert(ListInit(list1));
    assert(ListInit(list2));
    
    std::vector<ElemType> data = {10, 20, 30};
    assert(ListFill(list2, data));
    
    std::cout << "Before linking:" << std::endl;
    std::cout << "List 1: ";
    PrintList(list1, std::cout);
    std::cout << "List 2: ";
    PrintList(list2, std::cout);
    
    size_t length = 0;
    assert(ListLink(list1, list2, &length));
    assert(length == 3);
    assert(ListLength(list1) == 3);
    
    std::cout << "After linking:" << std::endl;
    std::cout << "List 1: ";
    PrintList(list1, std::cout);
    std::cout << "List 2: ";
    PrintList(list2, std::cout);
    
    auto vec = ToVector(list1);
    assert(vec.size() == 3);
    assert(vec[0] == 10);
    assert(vec[1] == 20);
    assert(vec[2] == 30);
    
    DestroyList(list1);
    DestroyList(list2);
    std::cout << "Link empty to non-empty test passed!" << std::endl;
}

void testLinkNonEmptyToEmpty() {
    std::cout << "\n=== Test: Link Non-Empty to Empty ===" << std::endl;
    
    CDLL list1 = nullptr;
    CDLL list2 = nullptr;
    assert(ListInit(list1));
    assert(ListInit(list2));
    
    std::vector<ElemType> data = {5, 10, 15};
    assert(ListFill(list1, data));
    
    std::cout << "Before linking:" << std::endl;
    std::cout << "List 1: ";
    PrintList(list1, std::cout);
    std::cout << "List 2: ";
    PrintList(list2, std::cout);
    
    size_t length = 0;
    assert(ListLink(list1, list2, &length));
    assert(length == 3);
    assert(ListLength(list1) == 3);
    
    std::cout << "After linking:" << std::endl;
    std::cout << "List 1: ";
    PrintList(list1, std::cout);
    std::cout << "List 2: ";
    PrintList(list2, std::cout);
    
    auto vec = ToVector(list1);
    assert(vec.size() == 3);
    assert(vec[0] == 5);
    assert(vec[1] == 10);
    assert(vec[2] == 15);
    
    DestroyList(list1);
    DestroyList(list2);
    std::cout << "Link non-empty to empty test passed!" << std::endl;
}

void testLinkTwoNonEmptyLists() {
    std::cout << "\n=== Test: Link Two Non-Empty Lists ===" << std::endl;
    
    CDLL list1 = nullptr;
    CDLL list2 = nullptr;
    assert(ListInit(list1));
    assert(ListInit(list2));
    
    std::vector<ElemType> data1 = {1, 2, 3};
    std::vector<ElemType> data2 = {4, 5, 6};
    assert(ListFill(list1, data1));
    assert(ListFill(list2, data2));
    
    std::cout << "Before linking:" << std::endl;
    std::cout << "List 1: ";
    PrintList(list1, std::cout);
    std::cout << "List 2: ";
    PrintList(list2, std::cout);
    
    size_t length = 0;
    assert(ListLink(list1, list2, &length));
    assert(length == 6);
    assert(ListLength(list1) == 6);
    assert(IsEmpty(list2));
    
    std::cout << "After linking:" << std::endl;
    std::cout << "List 1: ";
    PrintList(list1, std::cout);
    std::cout << "List 2: ";
    PrintList(list2, std::cout);
    
    auto vec = ToVector(list1);
    assert(vec.size() == 6);
    for (size_t i = 0; i < 6; ++i) {
        assert(vec[i] == static_cast<int>(i + 1));
    }
    
    CDLN *current = list1->next;
    for (int i = 1; i <= 6; ++i) {
        assert(current->data == i);
        current = current->next;
    }
    assert(current == list1);
    
    DestroyList(list1);
    DestroyList(list2);
    std::cout << "Link two non-empty lists test passed!" << std::endl;
}

void testSelfLinkPrevention() {
    std::cout << "\n=== Test: Self-Link Prevention ===" << std::endl;
    
    CDLL list = nullptr;
    assert(ListInit(list));
    
    std::vector<ElemType> data = {1, 2, 3};
    assert(ListFill(list, data));
    
    assert(!ListLink(list, list));
    assert(ListLength(list) == 3);
    
    auto vec = ToVector(list);
    assert(vec.size() == 3);
    
    DestroyList(list);
    std::cout << "Self-link prevention test passed!" << std::endl;
}

void testNullInputs() {
    std::cout << "\n=== Test: Null Inputs ===" << std::endl;
    
    CDLL list = nullptr;
    assert(ListInit(list));
    
    CDLL nullList = nullptr;
    assert(!ListLink(list, nullList));
    assert(!ListLink(nullList, list));
    
    assert(!ListFill(nullList, nullptr, 0));
    
    assert(ListLength(nullList) == 0);
    assert(IsEmpty(nullList));
    
    DestroyList(list);
    DestroyList(nullList);
    
    std::cout << "Null inputs test passed!" << std::endl;
}

void testLargeList() {
    std::cout << "\n=== Test: Large List ===" << std::endl;
    
    CDLL list = nullptr;
    assert(ListInit(list));
    
    const size_t largeSize = 100;
    std::vector<ElemType> data(largeSize);
    for (size_t i = 0; i < largeSize; ++i) {
        data[i] = static_cast<int>(i);
    }
    
    assert(ListFill(list, data));
    assert(ListLength(list) == largeSize);
    
    PrintList(list, std::cout);
    
    auto vec = ToVector(list);
    assert(vec.size() == largeSize);
    for (size_t i = 0; i < largeSize; ++i) {
        assert(vec[i] == static_cast<int>(i));
    }
    
    DestroyList(list);
    std::cout << "Large list test passed!" << std::endl;
}

void testMultipleFills() {
    std::cout << "\n=== Test: Multiple Fills ===" << std::endl;
    
    CDLL list = nullptr;
    assert(ListInit(list));
    
    std::vector<ElemType> data1 = {1, 2};
    assert(ListFill(list, data1));
    assert(ListLength(list) == 2);
    
    std::vector<ElemType> data2 = {3, 4, 5};
    assert(ListFill(list, data2));
    assert(ListLength(list) == 5);
    
    auto vec = ToVector(list);
    assert(vec.size() == 5);
    for (size_t i = 0; i < 5; ++i) {
        assert(vec[i] == static_cast<int>(i + 1));
    }
    
    PrintList(list, std::cout);
    
    DestroyList(list);
    std::cout << "Multiple fills test passed!" << std::endl;
}

void testComplexLinking() {
    std::cout << "\n=== Test: Complex Linking ===" << std::endl;
    
    CDLL list1 = nullptr;
    CDLL list2 = nullptr;
    CDLL list3 = nullptr;
    assert(ListInit(list1));
    assert(ListInit(list2));
    assert(ListInit(list3));
    
    assert(ListFill(list1, std::vector<ElemType>{1, 2}));
    assert(ListFill(list2, std::vector<ElemType>{3, 4}));
    assert(ListFill(list3, std::vector<ElemType>{5, 6}));
    
    std::cout << "Initial lists:" << std::endl;
    std::cout << "List 1: ";
    PrintList(list1, std::cout);
    std::cout << "List 2: ";
    PrintList(list2, std::cout);
    std::cout << "List 3: ";
    PrintList(list3, std::cout);
    
    assert(ListLink(list1, list2));
    assert(ListLength(list1) == 4);
    
    std::cout << "\nAfter linking list1 and list2:" << std::endl;
    std::cout << "List 1: ";
    PrintList(list1, std::cout);
    
    assert(ListLink(list1, list3));
    assert(ListLength(list1) == 6);
    
    std::cout << "\nAfter linking list1 and list3:" << std::endl;
    std::cout << "List 1: ";
    PrintList(list1, std::cout);
    
    auto vec = ToVector(list1);
    assert(vec.size() == 6);
    for (size_t i = 0; i < 6; ++i) {
        assert(vec[i] == static_cast<int>(i + 1));
    }
    
    DestroyList(list1);
    DestroyList(list2);
    DestroyList(list3);
    std::cout << "Complex linking test passed!" << std::endl;
}

int main() {
    std::cout << "==================================================" << std::endl;
    std::cout << "CDLL (Circular Doubly Linked List) Module Tests" << std::endl;
    std::cout << "==================================================" << std::endl;
    
    testEmptyList();
    testSingleElement();
    testMultipleElements();
    testLinkEmptyLists();
    testLinkEmptyToNonEmpty();
    testLinkNonEmptyToEmpty();
    testLinkTwoNonEmptyLists();
    testSelfLinkPrevention();
    testNullInputs();
    testLargeList();
    testMultipleFills();
    testComplexLinking();
    
    std::cout << "\n==================================================" << std::endl;
    std::cout << "All tests passed successfully!" << std::endl;
    std::cout << "==================================================" << std::endl;
    
    return 0;
}

#include "../include/LinkedList.h"

#include <cassert>
#include <iostream>
#include <stdexcept>

using namespace linkedlist;

namespace {

template <typename Exception, typename Func>
void expect_exception(Func&& fn) {
    bool caught = false;
    try {
        fn();
    } catch (const Exception&) {
        caught = true;
    }
    assert(caught && "expected exception was not thrown");
}

void test_init_and_raii() {
    std::cout << "Testing ListInit and ListGuard..." << std::endl;

    LinkList list = nullptr;
    ListInit(list);
    assert(list != nullptr);
    assert(ListLength(list) == 0);

    // ListGuard takes ownership and destroys on scope exit
    {
        ListGuard guard(list);
        list = nullptr; // ownership transferred to guard
        assert(guard.get() != nullptr);
        assert(ListLength(guard.get()) == 0);
    }

    // Pointer should now be invalidated since guard destroyed it
    list = nullptr;

    // Re-initialisation of a non-null pointer should throw
    LinkList duplicate = reinterpret_cast<LinkList>(0x1);
    expect_exception<std::invalid_argument>([&]() {
        ListInit(duplicate);
    });
}

void test_length_and_basic_inserts() {
    std::cout << "Testing length and insertion positions..." << std::endl;

    LinkList list = nullptr;
    ListInit(list);

    // Insert at head using ListInsert (position 0 => after head)
    ListInsert(list, 0, 10);
    assert(ListLength(list) == 1);

    // Insert at tail using ListInsert (position == length)
    ListInsert(list, 1, 20);
    assert(ListLength(list) == 2);

    // Insert in the middle using ListInsertH (before position 2)
    ListInsertH(list, 2, 15);
    assert(ListLength(list) == 3);

    ElemType value = 0;
    GetElem(list, 1, value);
    assert(value == 10);
    GetElem(list, 2, value);
    assert(value == 15);
    GetElem(list, 3, value);
    assert(value == 20);

    // Invalid positions throw
    expect_exception<std::out_of_range>([&]() {
        ListInsert(list, 4, 99);
    });
    expect_exception<std::out_of_range>([&]() {
        ListInsertH(list, 0, 99);
    });

    ListDestroy(list);
}

void test_get_elem_and_get_node() {
    std::cout << "Testing GetElem and GetNode..." << std::endl;

    LinkList list = nullptr;
    ListInit(list);

    for (int i = 0; i < 5; ++i) {
        ListInsert(list, i, (i + 1) * 10);
    }

    ElemType value = 0;
    GetElem(list, 1, value);
    assert(value == 10);

    GetElem(list, 5, value);
    assert(value == 50);

    expect_exception<std::out_of_range>([&]() {
        ElemType dummy = 0;
        GetElem(list, 6, dummy);
    });

    LNode* third = GetNode(list, 3);
    assert(third != nullptr && third->data == 30);

    expect_exception<std::out_of_range>([&]() {
        (void)GetNode(list, 0);
    });

    ListDestroy(list);
}

void test_deletions() {
    std::cout << "Testing NodeDel and NodeDelByVal..." << std::endl;

    LinkList list = nullptr;
    ListInit(list);

    for (int i = 0; i < 4; ++i) {
        ListInsert(list, i, (i + 1) * 10); // 10, 20, 30, 40
    }

    ElemType removed = 0;

    // Delete middle element
    NodeDel(list, 2, removed);
    assert(removed == 20);
    assert(ListLength(list) == 3);

    // Delete head element
    NodeDel(list, 1, removed);
    assert(removed == 10);
    assert(ListLength(list) == 2);

    // Delete tail element
    NodeDel(list, 2, removed);
    assert(removed == 40);
    assert(ListLength(list) == 1);

    // Deletion beyond range throws
    expect_exception<std::out_of_range>([&]() {
        NodeDel(list, 5, removed);
    });

    // Value-based deletion
    bool deleted = NodeDelByVal(list, 30);
    assert(deleted);
    assert(ListLength(list) == 0);

    // Value not found returns false
    deleted = NodeDelByVal(list, 999);
    assert(!deleted);

    ListDestroy(list);
}

void test_length_on_null() {
    std::cout << "Testing error handling for null head..." << std::endl;

    LinkList list = nullptr;
    expect_exception<std::invalid_argument>([&]() {
        (void)ListLength(list);
    });
    expect_exception<std::invalid_argument>([&]() {
        ElemType dummy = 0;
        GetElem(list, 1, dummy);
    });
    expect_exception<std::invalid_argument>([&]() {
        ListInsert(list, 0, 42);
    });
}

void test_tail_insertion_via_list_insert_h() {
    std::cout << "Testing tail insertion through ListInsertH..." << std::endl;

    LinkList list = nullptr;
    ListInit(list);

    // Build list: 1, 2, 3
    for (int i = 0; i < 3; ++i) {
        ListInsert(list, i, i + 1);
    }

    // Insert before length+1 => append
    std::size_t len = ListLength(list);
    ListInsertH(list, len + 1, 99);
    assert(ListLength(list) == len + 1);

    ElemType value = 0;
    GetElem(list, len + 1, value);
    assert(value == 99);

    ListDestroy(list);
}

} // namespace

int main() {
    std::cout << "==================================================" << std::endl;
    std::cout << "Running LinkedList Core Operations Tests" << std::endl;
    std::cout << "==================================================" << std::endl;

    test_init_and_raii();
    test_length_and_basic_inserts();
    test_get_elem_and_get_node();
    test_deletions();
    test_length_on_null();
    test_tail_insertion_via_list_insert_h();

    std::cout << "==================================================" << std::endl;
    std::cout << "All tests PASSED!" << std::endl;
    std::cout << "==================================================" << std::endl;

    return 0;
}

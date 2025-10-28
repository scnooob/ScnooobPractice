/**
 * @file llist.hpp
 * @brief Circular singly linked list implementation with RAII semantics.
 *
 * This module provides a modern C++ wrapper around a circular singly linked
 * list (without a sentinel node).  It mirrors the educational goals of the
 * repository by exposing familiar "list" operations while relying on
 * automatic resource management to keep manual memory handling out of user
 * code.
 *
 * Example usage:
 * @code
 * #include "llist.hpp"
 * using practice::llist::CircularList;
 *
 * CircularList list{1, 2, 3};
 * list.insert(1, 42);            // [1, 42, 2, 3]
 * list.remove(0);                // remove the head
 * for (int value : list) {       // iterator-style traversal
 *     // ...
 * }
 * @endcode
 */
#ifndef PRACTICE_LLIST_LLIST_HPP
#define PRACTICE_LLIST_LLIST_HPP

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <optional>
#include <utility>

namespace practice::llist {

/**
 * @brief Circular singly linked list that owns its nodes.
 *
 * The list keeps the invariant that every node's @c next pointer always
 * references another node in the same list, with the last node pointing back
 * to the head.  Memory is released automatically in the destructor, making the
 * class safe to store by value and exception friendly.
 */
class CircularList {
public:
    /// Value stored by each node in the list.
    using value_type = int;

    /// Concrete node representation used for traversal helpers.
    struct Node {
        value_type value{};  ///< Stored value.
        Node* next{nullptr}; ///< Pointer to the next node in the ring.
    };

    /**
     * @name Construction and assignment
     * @{
     */
    CircularList() noexcept = default;
    explicit CircularList(std::initializer_list<value_type> values);
    CircularList(const CircularList& other);
    CircularList(CircularList&& other) noexcept;
    ~CircularList();

    CircularList& operator=(const CircularList& other);
    CircularList& operator=(CircularList&& other) noexcept;
    /// @}

    /**
     * @name Capacity queries
     * @{
     */
    [[nodiscard]] bool empty() const noexcept;
    [[nodiscard]] std::size_t size() const noexcept;
    /// @}

    /**
     * @brief Remove all nodes from the list.
     */
    void clear() noexcept;

    /**
     * @name Modifiers
     * @{
     */
    void push_front(value_type value);
    void push_back(value_type value);
    void insert(std::size_t index, value_type value);

    value_type remove(std::size_t index);
    /// @}

    /**
     * @name Element access
     * @{
     */
    value_type& at(std::size_t index);
    const value_type& at(std::size_t index) const;

    value_type& front();
    const value_type& front() const;
    value_type& back();
    const value_type& back() const;
    /// @}

    /**
     * @name Lookup helpers
     * @{
     */
    [[nodiscard]] std::optional<std::size_t> index_of(value_type value) const noexcept;
    [[nodiscard]] bool contains(value_type value) const noexcept;
    /// @}

    /**
     * @name Raw traversal helpers
     * @{
     */
    [[nodiscard]] Node* head() noexcept;
    [[nodiscard]] const Node* head() const noexcept;
    [[nodiscard]] Node* tail() noexcept;
    [[nodiscard]] const Node* tail() const noexcept;

    Node* advance(Node* node, std::size_t steps) const;
    const Node* advance(const Node* node, std::size_t steps) const;
    /// @}

    /**
     * @name Iterator support
     * @{
     */
    class Iterator;
    class ConstIterator;

    Iterator begin() noexcept;
    Iterator end() noexcept;
    ConstIterator begin() const noexcept;
    ConstIterator end() const noexcept;
    ConstIterator cbegin() const noexcept;
    ConstIterator cend() const noexcept;

    Iterator iterate_from(Node* node);
    ConstIterator iterate_from(const Node* node) const;
    /// @}

    /**
     * @brief Swap the contents of two lists.
     */
    void swap(CircularList& other) noexcept;

    friend void swap(CircularList& lhs, CircularList& rhs) noexcept { lhs.swap(rhs); }

private:
    Node* head_{nullptr};
    Node* tail_{nullptr};
    std::size_t size_{0};

    void copy_from(const CircularList& other);

    Node* node_at(std::size_t index);
    const Node* node_at(std::size_t index) const;
    void ensure_not_empty(const char* operation) const;

    Node* validate_node(Node* node);
    const Node* validate_node(const Node* node) const;
};

/**
 * @brief Forward iterator over CircularList values.
 */
class CircularList::Iterator {
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = CircularList::value_type;
    using difference_type = std::ptrdiff_t;
    using pointer = value_type*;
    using reference = value_type&;

    Iterator() noexcept = default;

    reference operator*() const;
    pointer operator->() const;
    Iterator& operator++();
    Iterator operator++(int);

    friend bool operator==(const Iterator& lhs, const Iterator& rhs) noexcept;
    friend bool operator!=(const Iterator& lhs, const Iterator& rhs) noexcept;

private:
    friend class CircularList;
    friend class ConstIterator;

    Iterator(CircularList* list, Node* node, Node* start, bool isEnd) noexcept
        : list_(list), node_(node), start_(start), end_(isEnd) {}

    CircularList* list_{nullptr};
    Node* node_{nullptr};
    Node* start_{nullptr};
    bool end_{true};
};

/**
 * @brief Constant forward iterator over CircularList values.
 */
class CircularList::ConstIterator {
public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = CircularList::value_type;
    using difference_type = std::ptrdiff_t;
    using pointer = const value_type*;
    using reference = const value_type&;

    ConstIterator() noexcept = default;
    ConstIterator(const Iterator& other) noexcept;

    reference operator*() const;
    pointer operator->() const;
    ConstIterator& operator++();
    ConstIterator operator++(int);

    friend bool operator==(const ConstIterator& lhs, const ConstIterator& rhs) noexcept;
    friend bool operator!=(const ConstIterator& lhs, const ConstIterator& rhs) noexcept;

private:
    friend class CircularList;

    ConstIterator(const CircularList* list, const Node* node, const Node* start, bool isEnd) noexcept
        : list_(list), node_(node), start_(start), end_(isEnd) {}

    const CircularList* list_{nullptr};
    const Node* node_{nullptr};
    const Node* start_{nullptr};
    bool end_{true};
};

} // namespace practice::llist

#endif // PRACTICE_LLIST_LLIST_HPP

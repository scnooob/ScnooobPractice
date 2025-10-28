#ifndef STACK_STACK_HPP
#define STACK_STACK_HPP

#include <cstddef>
#include <functional>
#include <optional>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <vector>

/**
 * @file stack.hpp
 * @brief Generic stack implementation with optional capacity management.
 *
 * The stack provides the classic LIFO (last-in, first-out) container
 * operations with strong exception safety guarantees. By default the
 * stack grows dynamically, but an optional maximum capacity can be set
 * to detect overflow scenarios deterministically.
 *
 * Complexity summary:
 *  - push: Amortized O(1)
 *  - pop: O(1)
 *  - peek: O(1)
 *  - clear: O(n)
 *  - size/empty/capacity: O(1)
 *
 * Memory usage grows linearly with the number of stored elements. The
 * stack never shrinks on pop in order to keep operations O(1), but the
 * memory can be reclaimed by calling clear() and letting the
 * implementation reuse the underlying storage for future pushes.
 */
namespace ds {

/**
 * @tparam T Value type stored inside the stack.
 *
 * The stack offers exception-safe pop/peek operations that return
 * std::optional values. Attempting to push beyond the configured
 * capacity throws std::overflow_error, while pop/peek on an empty stack
 * return std::nullopt without throwing.
 */
template <typename T>
class Stack {
public:
    using value_type = T;
    using size_type = std::size_t;

    /**
     * @brief Constructs an unbounded stack.
     */
    Stack() = default;

    /**
     * @brief Constructs a stack with an optional capacity constraint.
     * @param max_capacity Maximum number of elements the stack can hold.
     *        When std::nullopt, the stack grows without an upper bound.
     * @throws std::invalid_argument if max_capacity is zero.
     */
    explicit Stack(std::optional<size_type> max_capacity);

    Stack(const Stack&) = default;
    Stack(Stack&&) noexcept = default;
    Stack& operator=(const Stack&) = default;
    Stack& operator=(Stack&&) noexcept = default;
    ~Stack() = default;

    /**
     * @brief Pushes an element onto the stack.
     * @param value Element to be copied onto the stack.
     * @throws std::overflow_error if the stack is at capacity.
     */
    void push(const value_type& value);

    /**
     * @brief Pushes an element onto the stack via move semantics.
     * @param value Element to be moved onto the stack.
     * @throws std::overflow_error if the stack is at capacity.
     */
    void push(value_type&& value);

    /**
     * @brief Removes and returns the top element of the stack.
     * @return std::optional containing the removed element, or std::nullopt
     *         when the stack is empty.
     */
    [[nodiscard]] std::optional<value_type> pop() noexcept(std::is_nothrow_move_constructible_v<value_type>);

    /**
     * @brief Returns the top element without removing it.
     * @return std::optional containing a const reference to the top element,
     *         or std::nullopt when the stack is empty.
     */
    [[nodiscard]] std::optional<std::reference_wrapper<const value_type>> peek() const noexcept;

    /**
     * @brief Removes all elements from the stack.
     */
    void clear() noexcept;

    /**
     * @brief Returns the number of elements currently stored.
     */
    [[nodiscard]] size_type size() const noexcept;

    /**
     * @brief Checks whether the stack is empty.
     */
    [[nodiscard]] bool empty() const noexcept;

    /**
     * @brief Sets or removes the capacity constraint.
     * @param max_capacity Maximum allowable size or std::nullopt for unbounded.
     * @throws std::invalid_argument if max_capacity is zero or less than the
     *         current size.
     */
    void set_capacity(std::optional<size_type> max_capacity);

    /**
     * @brief Returns the configured capacity constraint, if any.
     */
    [[nodiscard]] std::optional<size_type> capacity() const noexcept;

private:
    void ensure_capacity_for_push();

    std::vector<value_type> storage_{};
    std::optional<size_type> max_capacity_{};
};

// Inline/template implementation

template <typename T>
Stack<T>::Stack(std::optional<size_type> max_capacity) : max_capacity_(std::move(max_capacity)) {
    if (max_capacity_ && *max_capacity_ == 0) {
        throw std::invalid_argument("Stack capacity must be greater than zero");
    }
    if (max_capacity_) {
        storage_.reserve(*max_capacity_);
    }
}

template <typename T>
void Stack<T>::push(const value_type& value) {
    ensure_capacity_for_push();
    storage_.push_back(value);
}

template <typename T>
void Stack<T>::push(value_type&& value) {
    ensure_capacity_for_push();
    storage_.push_back(std::move(value));
}

template <typename T>
std::optional<typename Stack<T>::value_type> Stack<T>::pop() noexcept(std::is_nothrow_move_constructible_v<value_type>) {
    if (storage_.empty()) {
        return std::nullopt;
    }
    value_type value = std::move(storage_.back());
    storage_.pop_back();
    return value;
}

template <typename T>
std::optional<std::reference_wrapper<const typename Stack<T>::value_type>> Stack<T>::peek() const noexcept {
    if (storage_.empty()) {
        return std::nullopt;
    }
    return std::cref(storage_.back());
}

template <typename T>
void Stack<T>::clear() noexcept {
    storage_.clear();
}

template <typename T>
typename Stack<T>::size_type Stack<T>::size() const noexcept {
    return storage_.size();
}

template <typename T>
bool Stack<T>::empty() const noexcept {
    return storage_.empty();
}

template <typename T>
void Stack<T>::set_capacity(std::optional<size_type> max_capacity) {
    if (max_capacity && *max_capacity == 0) {
        throw std::invalid_argument("Stack capacity must be greater than zero");
    }
    if (max_capacity && *max_capacity < storage_.size()) {
        throw std::invalid_argument("Stack capacity cannot be less than the current size");
    }
    max_capacity_ = std::move(max_capacity);
    if (max_capacity_ && storage_.capacity() < *max_capacity_) {
        storage_.reserve(*max_capacity_);
    }
}

template <typename T>
std::optional<typename Stack<T>::size_type> Stack<T>::capacity() const noexcept {
    return max_capacity_;
}

template <typename T>
void Stack<T>::ensure_capacity_for_push() {
    if (max_capacity_ && storage_.size() >= *max_capacity_) {
        throw std::overflow_error("Stack capacity exceeded");
    }
}

} // namespace ds

#endif // STACK_STACK_HPP

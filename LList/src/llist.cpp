/**
 * @file llist.cpp
 * @brief Implementation of the circular singly linked list.
 */

#include "../include/llist.hpp"

#include <optional>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {

std::out_of_range make_index_error(const char* operation,
                                   std::size_t index,
                                   std::size_t lower,
                                   std::size_t upper) {
    std::ostringstream os;
    os << operation << ": index " << index << " is outside [" << lower << ", " << upper << "]";
    return std::out_of_range(os.str());
}

std::invalid_argument make_invalid_node_error(const char* reason) {
    std::ostringstream os;
    os << "CircularList node error: " << reason;
    return std::invalid_argument(os.str());
}

std::logic_error make_empty_error(const char* operation) {
    std::ostringstream os;
    os << "Cannot call " << operation << " on an empty CircularList";
    return std::logic_error(os.str());
}

} // namespace

namespace practice::llist {

CircularList::CircularList(std::initializer_list<value_type> values) {
    for (auto value : values) {
        push_back(value);
    }
}

CircularList::CircularList(const CircularList& other) {
    copy_from(other);
}

CircularList::CircularList(CircularList&& other) noexcept
    : head_(std::exchange(other.head_, nullptr)),
      tail_(std::exchange(other.tail_, nullptr)),
      size_(std::exchange(other.size_, 0U)) {}

CircularList::~CircularList() {
    clear();
}

CircularList& CircularList::operator=(const CircularList& other) {
    if (this != &other) {
        CircularList temp(other);
        swap(temp);
    }
    return *this;
}

CircularList& CircularList::operator=(CircularList&& other) noexcept {
    if (this != &other) {
        clear();
        head_ = std::exchange(other.head_, nullptr);
        tail_ = std::exchange(other.tail_, nullptr);
        size_ = std::exchange(other.size_, 0U);
    }
    return *this;
}

bool CircularList::empty() const noexcept {
    return size_ == 0;
}

std::size_t CircularList::size() const noexcept {
    return size_;
}

void CircularList::clear() noexcept {
    if (!head_) {
        return;
    }

    Node* current = head_;
    for (std::size_t i = 0; i < size_; ++i) {
        Node* next = current->next;
        delete current;
        current = next;
    }

    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

void CircularList::push_front(value_type value) {
    Node* node = new Node{value, nullptr};

    if (empty()) {
        head_ = tail_ = node;
        node->next = node;
    } else {
        node->next = head_;
        tail_->next = node;
        head_ = node;
    }

    ++size_;
}

void CircularList::push_back(value_type value) {
    Node* node = new Node{value, nullptr};

    if (empty()) {
        head_ = tail_ = node;
        node->next = node;
    } else {
        node->next = head_;
        tail_->next = node;
        tail_ = node;
    }

    ++size_;
}

void CircularList::insert(std::size_t index, value_type value) {
    if (index > size_) {
        throw make_index_error("insert", index, 0, size_);
    }

    if (index == 0) {
        push_front(value);
        return;
    }

    if (index == size_) {
        push_back(value);
        return;
    }

    Node* prev = node_at(index - 1);
    Node* node = new Node{value, prev->next};
    prev->next = node;
    ++size_;
}

CircularList::value_type CircularList::remove(std::size_t index) {
    if (empty()) {
        throw std::out_of_range("remove: list is empty");
    }
    if (index >= size_) {
        throw make_index_error("remove", index, 0, size_ - 1);
    }

    Node* target = nullptr;
    value_type removed{};

    if (index == 0) {
        target = head_;
        removed = target->value;

        if (size_ == 1) {
            head_ = tail_ = nullptr;
        } else {
            head_ = head_->next;
            tail_->next = head_;
        }
    } else {
        Node* prev = node_at(index - 1);
        target = prev->next;
        removed = target->value;

        prev->next = target->next;
        if (target == tail_) {
            tail_ = prev;
        }
    }

    delete target;
    --size_;
    return removed;
}

CircularList::value_type& CircularList::at(std::size_t index) {
    if (index >= size_) {
        throw make_index_error("at", index, 0, size_ == 0 ? 0 : size_ - 1);
    }
    return node_at(index)->value;
}

const CircularList::value_type& CircularList::at(std::size_t index) const {
    if (index >= size_) {
        throw make_index_error("at", index, 0, size_ == 0 ? 0 : size_ - 1);
    }
    return node_at(index)->value;
}

CircularList::value_type& CircularList::front() {
    ensure_not_empty("front");
    return head_->value;
}

const CircularList::value_type& CircularList::front() const {
    ensure_not_empty("front");
    return head_->value;
}

CircularList::value_type& CircularList::back() {
    ensure_not_empty("back");
    return tail_->value;
}

const CircularList::value_type& CircularList::back() const {
    ensure_not_empty("back");
    return tail_->value;
}

std::optional<std::size_t> CircularList::index_of(value_type value) const noexcept {
    if (empty()) {
        return std::nullopt;
    }

    const Node* current = head_;
    for (std::size_t i = 0; i < size_; ++i) {
        if (current->value == value) {
            return i;
        }
        current = current->next;
    }

    return std::nullopt;
}

bool CircularList::contains(value_type value) const noexcept {
    return index_of(value).has_value();
}

CircularList::Node* CircularList::head() noexcept {
    return head_;
}

const CircularList::Node* CircularList::head() const noexcept {
    return head_;
}

CircularList::Node* CircularList::tail() noexcept {
    return tail_;
}

const CircularList::Node* CircularList::tail() const noexcept {
    return tail_;
}

CircularList::Node* CircularList::advance(Node* node, std::size_t steps) const {
    const Node* result = advance(static_cast<const Node*>(node), steps);
    return const_cast<Node*>(result);
}

const CircularList::Node* CircularList::advance(const Node* node, std::size_t steps) const {
    const Node* current = validate_node(node);
    if (size_ == 0) {
        return nullptr; // Unreachable due to validate_node but keeps static analyzers happy.
    }

    steps %= size_;
    if (steps == 0) {
        return current;
    }

    for (std::size_t i = 0; i < steps; ++i) {
        current = current->next;
    }
    return current;
}

CircularList::Iterator CircularList::begin() noexcept {
    if (empty()) {
        return Iterator(this, nullptr, nullptr, true);
    }
    return Iterator(this, head_, head_, false);
}

CircularList::Iterator CircularList::end() noexcept {
    return Iterator(this, nullptr, nullptr, true);
}

CircularList::ConstIterator CircularList::begin() const noexcept {
    if (empty()) {
        return ConstIterator(this, nullptr, nullptr, true);
    }
    return ConstIterator(this, head_, head_, false);
}

CircularList::ConstIterator CircularList::end() const noexcept {
    return ConstIterator(this, nullptr, nullptr, true);
}

CircularList::ConstIterator CircularList::cbegin() const noexcept {
    return begin();
}

CircularList::ConstIterator CircularList::cend() const noexcept {
    return end();
}

CircularList::Iterator CircularList::iterate_from(Node* node) {
    Node* validated = validate_node(node);
    return Iterator(this, validated, validated, false);
}

CircularList::ConstIterator CircularList::iterate_from(const Node* node) const {
    const Node* validated = validate_node(node);
    return ConstIterator(this, validated, validated, false);
}

void CircularList::swap(CircularList& other) noexcept {
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
    std::swap(size_, other.size_);
}

void CircularList::copy_from(const CircularList& other) {
    const Node* current = other.head_;
    for (std::size_t i = 0; i < other.size_; ++i) {
        push_back(current->value);
        current = current->next;
    }
}

CircularList::Node* CircularList::node_at(std::size_t index) {
    return const_cast<Node*>(std::as_const(*this).node_at(index));
}

const CircularList::Node* CircularList::node_at(std::size_t index) const {
    const Node* current = head_;
    for (std::size_t i = 0; i < index; ++i) {
        current = current->next;
    }
    return current;
}

void CircularList::ensure_not_empty(const char* operation) const {
    if (empty()) {
        throw make_empty_error(operation);
    }
}

CircularList::Node* CircularList::validate_node(Node* node) {
    return const_cast<Node*>(std::as_const(*this).validate_node(static_cast<const Node*>(node)));
}

const CircularList::Node* CircularList::validate_node(const Node* node) const {
    if (!node) {
        throw make_invalid_node_error("pointer is null");
    }
    if (empty()) {
        throw make_invalid_node_error("list is empty");
    }

    const Node* current = head_;
    for (std::size_t i = 0; i < size_; ++i) {
        if (current == node) {
            return node;
        }
        current = current->next;
    }

    throw make_invalid_node_error("node does not belong to this list");
}

// ---------------- Iterator implementation ----------------

CircularList::Iterator::reference CircularList::Iterator::operator*() const {
    if (end_ || node_ == nullptr) {
        throw std::out_of_range("Cannot dereference end iterator");
    }
    return node_->value;
}

CircularList::Iterator::pointer CircularList::Iterator::operator->() const {
    return &operator*();
}

CircularList::Iterator& CircularList::Iterator::operator++() {
    if (end_) {
        throw std::out_of_range("Cannot increment end iterator");
    }

    node_ = node_->next;
    if (node_ == start_) {
        node_ = nullptr;
        start_ = nullptr;
        end_ = true;
    }

    return *this;
}

CircularList::Iterator CircularList::Iterator::operator++(int) {
    Iterator temp = *this;
    ++(*this);
    return temp;
}

bool operator==(const CircularList::Iterator& lhs, const CircularList::Iterator& rhs) noexcept {
    return lhs.list_ == rhs.list_ && lhs.node_ == rhs.node_ && lhs.end_ == rhs.end_;
}

bool operator!=(const CircularList::Iterator& lhs, const CircularList::Iterator& rhs) noexcept {
    return !(lhs == rhs);
}

CircularList::ConstIterator::ConstIterator(const Iterator& other) noexcept
    : list_(other.list_), node_(other.node_), start_(other.start_), end_(other.end_) {}

CircularList::ConstIterator::reference CircularList::ConstIterator::operator*() const {
    if (end_ || node_ == nullptr) {
        throw std::out_of_range("Cannot dereference end iterator");
    }
    return node_->value;
}

CircularList::ConstIterator::pointer CircularList::ConstIterator::operator->() const {
    return &operator*();
}

CircularList::ConstIterator& CircularList::ConstIterator::operator++() {
    if (end_) {
        throw std::out_of_range("Cannot increment end iterator");
    }

    node_ = node_->next;
    if (node_ == start_) {
        node_ = nullptr;
        start_ = nullptr;
        end_ = true;
    }

    return *this;
}

CircularList::ConstIterator CircularList::ConstIterator::operator++(int) {
    ConstIterator temp = *this;
    ++(*this);
    return temp;
}

bool operator==(const CircularList::ConstIterator& lhs,
                const CircularList::ConstIterator& rhs) noexcept {
    return lhs.list_ == rhs.list_ && lhs.node_ == rhs.node_ && lhs.end_ == rhs.end_;
}

bool operator!=(const CircularList::ConstIterator& lhs,
                const CircularList::ConstIterator& rhs) noexcept {
    return !(lhs == rhs);
}

} // namespace practice::llist

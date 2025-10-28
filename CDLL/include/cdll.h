#ifndef CDLL_H
#define CDLL_H

#include <cstddef>
#include <iosfwd>
#include <iterator>
#include <type_traits>
#include <vector>

namespace cdll {

using ElemType = int;

struct CDLN {
    ElemType data{};
    CDLN *prior{nullptr};
    CDLN *next{nullptr};
};

using CDLL = CDLN *;

/**
 * Initialize a circular doubly linked list with a sentinel head node.
 *
 * The sentinel maintains the empty-list invariant of pointing to itself
 * in both directions and stores a diagnostic element count.
 *
 * @param head Reference to the list pointer (will be allocated and reset)
 * @return true if allocation succeeds, false otherwise
 *
 * Complexity: O(1)
 * Postcondition: head != nullptr && head->next == head && head->prior == head
 */
bool ListInit(CDLL &head);

/**
 * Fill the list with the provided sequence of elements.
 *
 * Elements are appended to the logical end of the list. Each insertion
 * maintains the circular invariants (tail->next == head and head->prior == tail).
 *
 * @param head Initialized list head
 * @param elements Pointer to the first element in the sequence
 * @param count Number of elements in the sequence
 * @return true if all insertions succeed, false if head is null, count is non-zero
 *         while elements is null, or if allocation fails
 *
 * Complexity: O(n) with n == count
 * Postcondition: The list contains the previous elements followed by the new ones
 */
bool ListFill(CDLL &head, const ElemType *elements, std::size_t count);

/**
 * Range-based helper overload for ListFill.
 *
 * Enables filling from STL containers and initializer lists while delegating
 * to the pointer/count implementation.
 */
template <typename Range>
bool ListFill(CDLL &head, const Range &values) {
    using std::data;
    using std::size;

    const auto count = size(values);
    if (count == 0U) {
        return ListFill(head, nullptr, 0U);
    }

    return ListFill(head, data(values), static_cast<std::size_t>(count));
}

/**
 * Stream the list contents to an output stream in logical order.
 *
 * Traverses from head->next until returning to head, demonstrating the
 * recommended traversal pattern for callers.
 *
 * @param head Initialized list head (may be empty)
 * @param out Output stream receiving the serialized elements
 *
 * Complexity: O(n) with n == number of stored elements
 */
void PrintList(const CDLL head, std::ostream &out);

/**
 * Concatenate two circular lists while preserving circular invariants.
 *
 * The nodes from second are linked after the tail of first. The second
 * list becomes empty (its sentinel is reset to point to itself) so callers
 * may continue reusing it.
 *
 * @param first Destination list that will contain all nodes afterwards
 * @param second Source list; nodes will be spliced into @p first
 * @param combinedLength Optional out-parameter receiving the new element count
 * @return true on success, false when inputs are null, identical, or share nodes
 *
 * Complexity: O(1)
 */
bool ListLink(CDLL &first, CDLL &second, std::size_t *combinedLength = nullptr);

/**
 * Obtain the current element count stored in the sentinel for diagnostics.
 *
 * @param head Initialized list head
 * @return Number of logical data elements
 *
 * Complexity: O(1)
 */
std::size_t ListLength(const CDLL head);

/**
 * Check whether the list is empty.
 *
 * @param head List head (may be null)
 * @return true if the list has zero data nodes
 *
 * Complexity: O(1)
 */
bool IsEmpty(const CDLL head);

/**
 * Convert the list contents into an std::vector for safe iteration.
 *
 * Traversal is bounded by the length stored in the sentinel to avoid
 * infinite loops should the structure become inconsistent.
 *
 * @param head List head (may be null or empty)
 * @return A vector copy of the stored elements
 *
 * Complexity: O(n)
 */
std::vector<ElemType> ToVector(const CDLL head);

/**
 * Release all nodes associated with the list, including the sentinel.
 *
 * @param head Reference to the list pointer (will be set to nullptr)
 *
 * Complexity: O(n)
 */
void DestroyList(CDLL &head);

} // namespace cdll

#endif // CDLL_H

#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <cstddef>
#include <stdexcept>

namespace linkedlist {

using ElemType = int;

struct LNode {
    ElemType data;
    LNode* next;
};

using LinkList = LNode*;

/**
 * @brief RAII guard that automatically destroys a list when it goes out of scope.
 *
 * The guard assumes ownership of a head-node based singly-linked list and ensures
 * that every node (including the sentinel head) is released when the guard is
 * destroyed, unless ownership is explicitly released by the caller.
 */
class ListGuard {
public:
    ListGuard() noexcept = default;
    explicit ListGuard(LinkList head) noexcept;
    ListGuard(const ListGuard&) = delete;
    ListGuard& operator=(const ListGuard&) = delete;
    ListGuard(ListGuard&& other) noexcept;
    ListGuard& operator=(ListGuard&& other) noexcept;
    ~ListGuard();

    void reset(LinkList head) noexcept;
    [[nodiscard]] LinkList get() const noexcept;
    [[nodiscard]] LinkList release() noexcept;

private:
    LinkList head_{nullptr};
};

/**
 * @brief Initialise an empty singly-linked list with a sentinel head node.
 *
 * @param L Reference to a pointer that will receive the newly allocated head node.
 * @throws std::invalid_argument If @p L already points to an existing list.
 * @throws std::bad_alloc If memory allocation for the head node fails.
 */
void ListInit(LinkList& L);

/**
 * @brief Return the number of data nodes (excluding the head sentinel).
 *
 * @param L Head pointer of the list.
 * @return Number of nodes following the head node.
 * @throws std::invalid_argument If @p L is nullptr.
 */
std::size_t ListLength(LinkList L);

/**
 * @brief Retrieve the element stored at the 1-based position @p position.
 *
 * @param L Head pointer of the list.
 * @param position 1-based position of the node whose value will be retrieved.
 * @param e Reference that will receive the node's value on success.
 * @return Always returns true on success.
 * @throws std::invalid_argument If @p L is nullptr.
 * @throws std::out_of_range If @p position is zero or greater than the list length.
 */
bool GetElem(LinkList L, std::size_t position, ElemType& e);

/**
 * @brief Locate the first node that stores value @p x.
 *
 * @param L Head pointer of the list.
 * @param x Value to locate.
 * @return Pointer to the matching node, or nullptr if the value is not present.
 * @throws std::invalid_argument If @p L is nullptr.
 */
LNode* LocateElem(LinkList L, ElemType x);

/**
 * @brief Obtain a pointer to the node at 1-based position @p position.
 *
 * @param L Head pointer of the list.
 * @param position 1-based index of the target node.
 * @return Pointer to the requested node.
 * @throws std::invalid_argument If @p L is nullptr.
 * @throws std::out_of_range If @p position is zero or greater than the list length.
 */
LNode* GetNode(LinkList L, std::size_t position);

/**
 * @brief Insert value @p x immediately after the node at 0-based logical position @p position.
 *
 * The sentinel head node is treated as position 0. Passing 0 inserts the new element as the
 * first data node. Passing ListLength(L) inserts at the tail.
 *
 * @param L Head pointer reference.
 * @param position Zero-based position after which the new node will be linked.
 * @param x Value to insert.
 * @return Always returns true on success.
 * @throws std::invalid_argument If @p L is nullptr.
 * @throws std::out_of_range If @p position is greater than the current list length.
 * @throws std::bad_alloc If allocating the new node fails.
 */
bool ListInsert(LinkList& L, std::size_t position, ElemType x);

/**
 * @brief Insert value @p x before the node located at the 1-based position @p position.
 *
 * @param L Head pointer reference.
 * @param position 1-based position before which the new node will be linked. Passing
 *        ListLength(L) + 1 appends the node at the tail.
 * @param x Value to insert.
 * @return Always returns true on success.
 * @throws std::invalid_argument If @p L is nullptr.
 * @throws std::out_of_range If @p position is zero or greater than ListLength(L) + 1.
 * @throws std::bad_alloc If allocating the new node fails.
 */
bool ListInsertH(LinkList& L, std::size_t position, ElemType x);

/**
 * @brief Delete the node at the 1-based position @p position and return its value.
 *
 * @param L Head pointer reference.
 * @param position 1-based position of the node that will be removed.
 * @param e Reference that will receive the removed value.
 * @return Always returns true on success.
 * @throws std::invalid_argument If @p L is nullptr.
 * @throws std::out_of_range If @p position is zero or greater than the current list length.
 */
bool NodeDel(LinkList& L, std::size_t position, ElemType& e);

/**
 * @brief Delete the first node that stores value @p x.
 *
 * @param L Head pointer reference.
 * @param x Value to remove.
 * @return true if a node was deleted; false if the value was not found.
 * @throws std::invalid_argument If @p L is nullptr.
 */
bool NodeDelByVal(LinkList& L, ElemType x);

/**
 * @brief Destroy a list, releasing every node including the head sentinel.
 *
 * @param L Head pointer reference that will be set to nullptr when the call finishes.
 */
void ListDestroy(LinkList& L) noexcept;

// Higher-level operations retained for compatibility with the demo program.
LinkList ListCreateH();
LinkList ListCreateT();
void ListPrint(LinkList L);
bool DelX(LinkList& L, ElemType x);
bool DelMin(LinkList& L, ElemType& minVal);
bool ListRevert(LinkList& L);
bool DelBet(LinkList& L, ElemType a, ElemType b);
bool SplitList(LinkList C, LinkList& A, LinkList& B);
bool DelRep(LinkList& L);
LinkList MergeCommonElement(LinkList A, LinkList B);
bool IntersectList(LinkList& A, LinkList B);
bool IsSubarray(LinkList A, LinkList B);

} // namespace linkedlist

#endif // LINKEDLIST_H

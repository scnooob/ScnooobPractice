#ifndef DLISTN_H
#define DLISTN_H

#include <vector>

typedef int ElemType;

typedef struct DNode{
	ElemType data;
    struct DNode *prior,*next;
    int freq;
}DNode,*DList;

/**
 * @brief Initialize a frequency-based self-organizing doubly linked list
 * 
 * Creates a circular doubly linked list with a sentinel head node.
 * The sentinel has freq=0 and is self-linked initially.
 * 
 * @param L Reference to the list pointer (will be allocated)
 * @return true if initialization succeeds, false on allocation failure
 */
bool DListInit(DList &L);

/**
 * @brief Fill the list with elements
 * 
 * Appends nodes containing the provided values to the list.
 * Each new node starts with freq=0.
 * 
 * @param L The initialized list
 * @param values Vector of values to insert
 * @return true if values were added, false if values is empty
 * @throws std::logic_error if list is not initialized
 * @throws std::bad_alloc if memory allocation fails
 */
bool ListFill(DList &L, const std::vector<ElemType> &values);

/**
 * @brief Locate an element and update frequency-based ordering
 * 
 * Self-organizing heuristic: Each access increments the node's frequency
 * and repositions it forward in the list until it reaches a node with
 * frequency >= its own. Nodes with equal frequencies maintain their
 * relative order (stable positioning).
 * 
 * @param L The list to search
 * @param x The value to locate
 * @return Pointer to the node containing x, or nullptr if not found
 * @throws std::logic_error if list is not initialized
 */
DNode *Locate(DList &L, ElemType x);

/**
 * @brief Destroy the list and free all memory
 * 
 * Deletes all nodes including the sentinel and sets L to nullptr.
 * 
 * @param L Reference to the list pointer
 */
void DestroyList(DList &L);

/**
 * @brief Convert list to vector for inspection
 * 
 * Traverses the list from first node to last, collecting values.
 * 
 * @param L The list to convert
 * @return Vector containing the list elements in order
 */
std::vector<ElemType> ToVector(DList L);

#endif //DLISTN_H

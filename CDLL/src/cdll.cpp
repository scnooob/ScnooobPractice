#include "../include/cdll.h"

#include <limits>
#include <new>
#include <ostream>
#include <vector>

namespace cdll {

namespace {

constexpr std::size_t kMaxTrackedSize = static_cast<std::size_t>(std::numeric_limits<ElemType>::max());

std::size_t normalizeLength(ElemType value) {
    return value < 0 ? 0U : static_cast<std::size_t>(value);
}

bool hasValidSentinel(const CDLL head) {
    return head && head->next && head->prior;
}

bool nodesShareStructure(const CDLL first, const CDLL second, std::size_t limit) {
    if (!first || !second) {
        return false;
    }

    CDLN *cursor = second->next;
    while (cursor != second && limit > 0) {
        if (cursor == first) {
            return true;
        }
        cursor = cursor->next;
        --limit;
    }

    return false;
}

} // namespace

std::size_t ListLength(const CDLL head) {
    if (!head) {
        return 0U;
    }
    return normalizeLength(head->data);
}

bool ListInit(CDLL &head) {
    head = new (std::nothrow) CDLN;
    if (!head) {
        return false;
    }

    head->next = head;
    head->prior = head;
    head->data = 0;

    return true;
}

bool ListFill(CDLL &head, const ElemType *elements, std::size_t count) {
    if (!head) {
        return false;
    }

    if (count == 0U) {
        return true;
    }

    if (!elements || !hasValidSentinel(head)) {
        return false;
    }

    const std::size_t currentSize = ListLength(head);
    if (currentSize > kMaxTrackedSize || count > kMaxTrackedSize || currentSize > kMaxTrackedSize - count) {
        return false;
    }

    std::vector<CDLN *> pendingNodes;
    pendingNodes.reserve(count);

    for (std::size_t i = 0; i < count; ++i) {
        CDLN *node = new (std::nothrow) CDLN;
        if (!node) {
            for (CDLN *allocated : pendingNodes) {
                delete allocated;
            }
            return false;
        }

        node->data = elements[i];
        node->prior = nullptr;
        node->next = nullptr;
        pendingNodes.push_back(node);
    }

    CDLN *tail = head->prior;
    CDLN *firstNew = pendingNodes.front();

    tail->next = firstNew;
    firstNew->prior = tail;

    for (std::size_t i = 0; i + 1 < pendingNodes.size(); ++i) {
        pendingNodes[i]->next = pendingNodes[i + 1];
        pendingNodes[i + 1]->prior = pendingNodes[i];
    }

    CDLN *lastNew = pendingNodes.back();
    lastNew->next = head;
    head->prior = lastNew;

    if (currentSize == 0U) {
        head->next = firstNew;
    }

    head->data = static_cast<ElemType>(currentSize + pendingNodes.size());

    return true;
}

void PrintList(const CDLL head, std::ostream &out) {
    if (!head) {
        out << "[null list]\n";
        return;
    }

    const std::size_t total = ListLength(head);
    if (total == 0U) {
        out << "[]\n";
        return;
    }

    CDLN *current = head->next;
    std::size_t emitted = 0U;

    out << "[";
    while (current != head && emitted < total) {
        if (emitted > 0U) {
            out << ", ";
        }
        out << current->data;
        current = current->next;
        ++emitted;
    }
    out << "]\n";

    if (emitted != total) {
        out << "[warning] traversal terminated after " << emitted
            << " elements, expected " << total << "\n";
    }
}

bool ListLink(CDLL &first, CDLL &second, std::size_t *combinedLength) {
    if (!first || !second || first == second) {
        return false;
    }

    if (!hasValidSentinel(first) || !hasValidSentinel(second)) {
        return false;
    }

    const std::size_t firstCount = ListLength(first);
    const std::size_t secondCount = ListLength(second);

    if (secondCount == 0U) {
        if (combinedLength) {
            *combinedLength = firstCount;
        }
        return true;
    }

    if (firstCount > kMaxTrackedSize || secondCount > kMaxTrackedSize || firstCount > kMaxTrackedSize - secondCount) {
        return false;
    }

    if (nodesShareStructure(first, second, secondCount) || nodesShareStructure(second, first, firstCount)) {
        return false;
    }

    if (firstCount == 0U) {
        CDLN *secondHead = second->next;
        CDLN *secondTail = second->prior;

        if (!secondHead || !secondTail) {
            return false;
        }

        first->next = secondHead;
        first->prior = secondTail;
        secondHead->prior = first;
        secondTail->next = first;
        first->data = static_cast<ElemType>(secondCount);
    } else {
        CDLN *firstTail = first->prior;
        CDLN *secondHead = second->next;
        CDLN *secondTail = second->prior;

        if (!firstTail || !secondHead || !secondTail) {
            return false;
        }

        firstTail->next = secondHead;
        secondHead->prior = firstTail;
        secondTail->next = first;
        first->prior = secondTail;
        first->data = static_cast<ElemType>(firstCount + secondCount);
    }

    second->next = second;
    second->prior = second;
    second->data = 0;

    if (combinedLength) {
        *combinedLength = ListLength(first);
    }

    return true;
}

bool IsEmpty(const CDLL head) {
    return !head || head->next == head;
}

std::vector<ElemType> ToVector(const CDLL head) {
    std::vector<ElemType> values;
    if (!head) {
        return values;
    }

    const std::size_t total = ListLength(head);
    values.reserve(total);

    CDLN *current = head->next;
    std::size_t collected = 0U;

    while (current != head && collected < total) {
        values.push_back(current->data);
        current = current->next;
        ++collected;
    }

    return values;
}

void DestroyList(CDLL &head) {
    if (!head) {
        return;
    }

    if (!head->next || !head->prior) {
        delete head;
        head = nullptr;
        return;
    }

    const std::size_t recorded = ListLength(head);
    CDLN *current = head->next;
    std::size_t remaining = recorded;

    while (current != head && remaining > 0U) {
        CDLN *toDelete = current;
        current = current->next;
        delete toDelete;
        --remaining;
    }

    std::size_t safety = recorded + 1024U;
    while (current != head && safety > 0U) {
        CDLN *toDelete = current;
        current = current->next;
        delete toDelete;
        --safety;
    }

    delete head;
    head = nullptr;
}

} // namespace cdll

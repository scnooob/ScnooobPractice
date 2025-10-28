#include "../include/dlistn.h"
#include <stdexcept>

bool DListInit(DList &L) {
    try {
        L = new DNode;
    } catch (const std::bad_alloc&) {
        return false;
    }
    L->data = 0;
    L->freq = 0;
    L->next = L;
    L->prior = L;
    return true;
}

bool ListFill(DList &L, const std::vector<ElemType> &values) {
    if (!L) {
        throw std::logic_error("List not initialized");
    }
    
    if (values.empty()) {
        return false;
    }
    
    DNode *tail = L->prior;
    
    for (const ElemType &value : values) {
        DNode *newNode = new DNode;
        newNode->data = value;
        newNode->freq = 0;
        
        newNode->prior = tail;
        newNode->next = L;
        tail->next = newNode;
        L->prior = newNode;
        
        tail = newNode;
    }
    
    return true;
}

DNode *Locate(DList &L, ElemType x) {
    if (!L) {
        throw std::logic_error("List not initialized");
    }
    
    DNode *target = L->next;
    while (target != L && target->data != x) {
        target = target->next;
    }
    
    if (target == L) {
        return nullptr;
    }
    
    target->freq++;
    
    DNode *scan = target->prior;
    while (scan != L && scan->freq < target->freq) {
        scan = scan->prior;
    }
    
    if (target->prior == scan) {
        return target;
    }
    
    target->prior->next = target->next;
    target->next->prior = target->prior;
    
    target->prior = scan;
    target->next = scan->next;
    scan->next->prior = target;
    scan->next = target;
    
    return target;
}

void DestroyList(DList &L) {
    if (!L) {
        return;
    }
    
    DNode *current = L->next;
    while (current != L) {
        DNode *temp = current;
        current = current->next;
        delete temp;
    }
    
    delete L;
    L = nullptr;
}

std::vector<ElemType> ToVector(DList L) {
    std::vector<ElemType> result;
    
    if (!L) {
        return result;
    }
    
    DNode *current = L->next;
    while (current != L) {
        result.push_back(current->data);
        current = current->next;
    }
    
    return result;
}

#include "../include/LinkedList.h"
#include <iostream>
#include <unordered_set>

namespace linkedlist {

// ============================================================================
// ListGuard implementation
// ============================================================================

ListGuard::ListGuard(LinkList head) noexcept : head_{head} {}

ListGuard::ListGuard(ListGuard&& other) noexcept : head_{other.head_} {
    other.head_ = nullptr;
}

ListGuard& ListGuard::operator=(ListGuard&& other) noexcept {
    if (this != &other) {
        ListDestroy(head_);
        head_ = other.head_;
        other.head_ = nullptr;
    }
    return *this;
}

ListGuard::~ListGuard() {
    ListDestroy(head_);
}

void ListGuard::reset(LinkList head) noexcept {
    ListDestroy(head_);
    head_ = head;
}

LinkList ListGuard::get() const noexcept {
    return head_;
}

LinkList ListGuard::release() noexcept {
    LinkList tmp = head_;
    head_ = nullptr;
    return tmp;
}

// ============================================================================
// Core foundational routines with strong exception safety
// ============================================================================

void ListInit(LinkList& L) {
    if (L != nullptr) {
        throw std::invalid_argument("ListInit: list pointer must be nullptr");
    }
    
    L = new LNode{0, nullptr};
}

void ListDestroy(LinkList& L) noexcept {
    if (!L) {
        return;
    }
    LNode* current = L;
    while (current) {
        LNode* next = current->next;
        delete current;
        current = next;
    }
    L = nullptr;
}

std::size_t ListLength(LinkList L) {
    if (!L) {
        throw std::invalid_argument("ListLength: null list head");
    }
    std::size_t len = 0;
    LNode* p = L->next;
    while (p) {
        p = p->next;
        len++;
    }
    return len;
}

bool GetElem(LinkList L, std::size_t position, ElemType& e) {
    if (!L) {
        throw std::invalid_argument("GetElem: null list head");
    }
    if (position == 0) {
        throw std::out_of_range("GetElem: position must be >= 1");
    }
    
    LNode* cur = L->next;
    std::size_t i = 1;
    
    while (cur && i < position) {
        cur = cur->next;
        i++;
    }
    
    if (!cur || i != position) {
        throw std::out_of_range("GetElem: position out of range");
    }
    
    e = cur->data;
    return true;
}

LNode* LocateElem(LinkList L, ElemType x) {
    if (!L) {
        throw std::invalid_argument("LocateElem: null list head");
    }
    LNode* p = L->next;
    while (p) {
        if (p->data == x) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

LNode* GetNode(LinkList L, std::size_t position) {
    if (!L) {
        throw std::invalid_argument("GetNode: null list head");
    }
    if (position == 0) {
        throw std::out_of_range("GetNode: position must be >= 1");
    }
    
    LNode* cur = L->next;
    std::size_t i = 1;
    
    while (cur && i < position) {
        cur = cur->next;
        i++;
    }
    
    if (!cur || i != position) {
        throw std::out_of_range("GetNode: position out of range");
    }
    
    return cur;
}

bool ListInsert(LinkList& L, std::size_t position, ElemType x) {
    if (!L) {
        throw std::invalid_argument("ListInsert: null list head");
    }
    
    LNode* p = L;
    std::size_t i = 0;
    
    while (p && i < position) {
        p = p->next;
        i++;
    }
    
    if (!p || i != position) {
        throw std::out_of_range("ListInsert: position out of range");
    }
    
    LNode* s = new LNode{x, p->next};
    p->next = s;
    
    return true;
}

bool ListInsertH(LinkList& L, std::size_t position, ElemType x) {
    if (!L) {
        throw std::invalid_argument("ListInsertH: null list head");
    }
    if (position == 0) {
        throw std::out_of_range("ListInsertH: position must be >= 1");
    }
    
    LNode* prev = L;
    std::size_t i = 0;
    
    while (prev && i < position - 1) {
        prev = prev->next;
        i++;
    }
    
    if (!prev || i != position - 1) {
        throw std::out_of_range("ListInsertH: position out of range");
    }
    
    LNode* s = new LNode{x, prev->next};
    prev->next = s;
    
    return true;
}

bool NodeDel(LinkList& L, std::size_t position, ElemType& e) {
    if (!L) {
        throw std::invalid_argument("NodeDel: null list head");
    }
    if (position == 0) {
        throw std::out_of_range("NodeDel: position must be >= 1");
    }
    
    LNode* p = L;
    std::size_t i = 0;
    
    while (p && i < position - 1) {
        p = p->next;
        i++;
    }
    
    if (!p || i != position - 1 || !p->next) {
        throw std::out_of_range("NodeDel: position out of range");
    }
    
    LNode* d = p->next;
    e = d->data;
    p->next = d->next;
    delete d;
    
    return true;
}

bool NodeDelByVal(LinkList& L, ElemType x) {
    if (!L) {
        throw std::invalid_argument("NodeDelByVal: null list head");
    }
    
    LNode* p = L;
    while (p->next) {
        if (p->next->data == x) {
            LNode* d = p->next;
            p->next = d->next;
            delete d;
            return true;
        }
        p = p->next;
    }
    return false;
}

// ============================================================================
// Higher-level operations
// ============================================================================

LinkList ListCreateH() {
    std::cout << "开始使用头插法建立链表\n";
    LinkList L = nullptr;
    
    try {
        ListInit(L);
    } catch (const std::exception& ex) {
        std::cout << "初始化失败: " << ex.what() << "\n";
        return nullptr;
    }
    
    int n;
    std::cout << "请输入元素数量:\n";
    std::cin >> n;
    
    if (std::cin.fail() || n < 0) {
        std::cout << "输入无效！\n";
        ListDestroy(L);
        return nullptr;
    }
    
    for (int j = 0; j < n; j++) {
        ElemType x;
        std::cout << "请输入元素:\n";
        std::cin >> x;
        
        if (std::cin.fail()) {
            std::cout << "输入无效！\n";
            ListDestroy(L);
            return nullptr;
        }
        
        try {
            LNode* s = new LNode{x, L->next};
            L->next = s;
        } catch (const std::bad_alloc&) {
            std::cout << "内存分配失败！\n";
            ListDestroy(L);
            return nullptr;
        }
    }
    return L;
}

LinkList ListCreateT() {
    std::cout << "开始使用尾插法建立链表\n";
    LinkList L = nullptr;
    
    try {
        ListInit(L);
    } catch (const std::exception& ex) {
        std::cout << "初始化失败: " << ex.what() << "\n";
        return nullptr;
    }
    
    int n;
    std::cout << "请输入元素数量:\n";
    std::cin >> n;
    
    if (std::cin.fail() || n < 0) {
        std::cout << "输入无效！\n";
        ListDestroy(L);
        return nullptr;
    }
    
    LNode* tail = L;
    for (int i = 0; i < n; i++) {
        ElemType x;
        std::cout << "请输入元素的值:\n";
        std::cin >> x;
        
        if (std::cin.fail()) {
            std::cout << "输入无效！\n";
            ListDestroy(L);
            return nullptr;
        }
        
        try {
            LNode* s = new LNode{x, nullptr};
            tail->next = s;
            tail = s;
        } catch (const std::bad_alloc&) {
            std::cout << "内存分配失败！\n";
            ListDestroy(L);
            return nullptr;
        }
    }
    return L;
}

void ListPrint(LinkList L) {
    if (!L || !L->next) {
        std::cout << "链表为空\n";
        return;
    }
    LNode* p = L->next;
    int cnt = 0;
    while (p) {
        std::cout << p->data << " ";
        cnt++;
        if (cnt % 10 == 0) {
            std::cout << std::endl;
        }
        p = p->next;
    }
    std::cout << std::endl;
}

bool DelX(LinkList& L, ElemType x) {
    if (!L) {
        return false;
    }
    
    bool flag = false;
    LNode* p = L;
    while (p->next) {
        if (p->next->data == x) {
            LNode* del = p->next;
            p->next = del->next;
            delete del;
            flag = true;
        } else {
            p = p->next;
        }
    }
    return flag;
}

bool DelMin(LinkList& L, ElemType& minVal) {
    if (!L || !L->next) {
        std::cout << "链表为空!\n";
        return false;
    }
    
    LNode* minPre = L;
    LNode* cur = L->next;
    minVal = cur->data;
    
    while (cur->next) {
        if (cur->next->data < minVal) {
            minVal = cur->next->data;
            minPre = cur;
        }
        cur = cur->next;
    }
    
    LNode* minNode = minPre->next;
    minPre->next = minNode->next;
    minVal = minNode->data;
    delete minNode;
    return true;
}

bool ListRevert(LinkList& L) {
    if (!L || !L->next) {
        return false;
    }
    
    LNode* prev = nullptr;
    LNode* cur = L->next;
    LNode* next = nullptr;
    
    while (cur) {
        next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    L->next = prev;
    return true;
}

bool DelBet(LinkList& L, ElemType a, ElemType b) {
    if (!L || !L->next) {
        std::cout << "链表为空!\n";
        return false;
    }
    
    LNode* cur = L->next;
    LNode* pre = L;
    
    while (cur) {
        if (cur->data < b && cur->data > a) {
            pre->next = cur->next;
            delete cur;
            cur = pre->next;
        } else {
            pre = cur;
            cur = cur->next;
        }
    }
    return true;
}

bool SplitList(LinkList C, LinkList& A, LinkList& B) {
    if (!C || !C->next) {
        std::cout << "链表为空!\n";
        return false;
    }
    
    LNode* p = C->next;
    LNode* temp;
    LNode* aTail = A;
    int t = 1;
    
    while (p) {
        if (t % 2 == 0) {
            temp = p;
            p = p->next;
            temp->next = B->next;
            B->next = temp;
        } else {
            temp = p;
            p = p->next;
            temp->next = aTail->next;
            aTail->next = temp;
            aTail = aTail->next;
        }
        t++;
    }
    std::cout << "拆分完成\n";
    return true;
}

bool DelRep(LinkList& L) {
    if (!L || !L->next) {
        std::cout << "链表为空!\n";
        return false;
    }
    
    std::unordered_set<ElemType> st;
    LNode* p = L;
    LNode* cur = L->next;
    
    while (cur) {
        if (st.count(cur->data)) {
            p->next = cur->next;
            delete cur;
            cur = p->next;
        } else {
            st.insert(cur->data);
            p = cur;
            cur = cur->next;
        }
    }
    return true;
}

LinkList MergeCommonElement(LinkList A, LinkList B) {
    if (!A || !B) {
        std::cout << "有链表不存在!\n";
        return nullptr;
    }
    
    LNode* a = A->next;
    LNode* b = B->next;
    LinkList C = nullptr;
    
    try {
        ListInit(C);
    } catch (const std::exception& ex) {
        std::cout << "初始化失败: " << ex.what() << "\n";
        return nullptr;
    }
    
    LNode* t = C;
    
    while (a && b) {
        if (a->data > b->data) {
            b = b->next;
        } else if (a->data < b->data) {
            a = a->next;
        } else {
            try {
                LNode* i = new LNode{a->data, nullptr};
                t->next = i;
                t = i;
                a = a->next;
                b = b->next;
            } catch (const std::bad_alloc&) {
                std::cout << "内存分配失败！\n";
                ListDestroy(C);
                return nullptr;
            }
        }
    }
    std::cout << "链表已生成." << std::endl;
    return C;
}

bool IntersectList(LinkList& A, LinkList B) {
    if (!A || !B) {
        std::cout << "链表不存在!\n";
        return false;
    }
    
    LNode* pre = A;
    LNode* cur = A->next;
    LNode* b = B->next;
    int len = 0;
    
    while (cur && b) {
        if (cur->data > b->data) {
            b = b->next;
        } else if (cur->data < b->data) {
            pre->next = cur->next;
            delete cur;
            cur = pre->next;
        } else {
            pre = cur;
            cur = pre->next;
            b = b->next;
            len++;
        }
    }
    
    while (cur) {
        pre->next = cur->next;
        delete cur;
        cur = pre->next;
    }
    
    std::cout << "交集计算完毕，共有" << len << "位." << std::endl;
    return true;
}

bool IsSubarray(LinkList A, LinkList B) {
    if (!A || !B) {
        std::cout << "有链表不存在!\n";
        return false;
    }
    if (!A->next || !B->next) {
        std::cout << "有链表为空!\n";
        return false;
    }
    
    std::size_t al = ListLength(A);
    std::size_t bl = ListLength(B);
    
    if (al < bl) {
        return false;
    }
    
    LNode* a = A->next;
    LNode* b = B->next;
    std::size_t p = 0;
    
    while (al - p >= bl) {
        if (a->data == b->data) {
            LNode* tempA = a;
            LNode* tempB = b;
            
            while (tempB && tempA && tempA->data == tempB->data) {
                tempA = tempA->next;
                tempB = tempB->next;
            }
            
            if (!tempB) {
                return true;
            }
            
            a = a->next;
            p++;
        } else {
            a = a->next;
            p++;
        }
    }
    return false;
}

} // namespace linkedlist

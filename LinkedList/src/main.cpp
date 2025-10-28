#include "../include/LinkedList.h"

#include <iostream>
#include <stdexcept>

using namespace linkedlist;

namespace {

void print_error(const char* action, const std::exception& ex) {
    std::cout << action << "失败: " << ex.what() << std::endl;
}

std::size_t clamp_index(int input, bool allow_zero) {
    if (allow_zero) {
        if (input < 0) {
            throw std::out_of_range("位置不能为负数");
        }
    } else {
        if (input <= 0) {
            throw std::out_of_range("位置必须从1开始");
        }
    }
    return static_cast<std::size_t>(input);
}

} // namespace

int main() {
    // 1. 头插法建立链表
    LinkList L = ListCreateH();
    if (!L) {
        std::cout << "链表初始化失败，程序退出。" << std::endl;
        return 0;
    }
    std::cout << "初始链表（头插法）:" << std::endl;
    ListPrint(L);

    // 2. 求长度
    try {
        std::cout << "链表长度: " << ListLength(L) << std::endl;
    } catch (const std::exception& ex) {
        print_error("获取长度", ex);
    }

    // 3. 插入元素
    int pos = 0;
    ElemType val = 0;
    std::cout << "测试插入: 请输入插入位置和值 (位置从0开始): ";
    if (std::cin >> pos >> val) {
        try {
            ListInsert(L, clamp_index(pos, true), val);
            std::cout << "插入后链表: ";
            ListPrint(L);
        } catch (const std::exception& ex) {
            print_error("插入", ex);
        }
    }

    // 4. 删除元素
    std::cout << "测试删除: 请输入删除位置 (位置从1开始): ";
    if (std::cin >> pos) {
        try {
            ElemType delVal = 0;
            NodeDel(L, clamp_index(pos, false), delVal);
            std::cout << "删除值为" << delVal << "，删除后链表: ";
            ListPrint(L);
        } catch (const std::exception& ex) {
            print_error("删除", ex);
        }
    }

    // 5. 查找元素
    std::cout << "测试按位置查找: 请输入位置 (位置从1开始): ";
    if (std::cin >> pos) {
        try {
            ElemType target = 0;
            GetElem(L, clamp_index(pos, false), target);
            std::cout << "第" << pos << "个元素为: " << target << std::endl;
        } catch (const std::exception& ex) {
            print_error("按位置查找", ex);
        }
    }

    // 6. 查找结点地址
    std::cout << "测试按值查找: 请输入值: ";
    if (std::cin >> val) {
        try {
            LNode* node = LocateElem(L, val);
            if (node) {
                std::cout << "找到值为" << val << "的结点，地址: " << node << std::endl;
            } else {
                std::cout << "未找到该值" << std::endl;
            }
        } catch (const std::exception& ex) {
            print_error("按值查找", ex);
        }
    }

    // 7. 删除所有某值
    std::cout << "测试删除所有指定值: 请输入要删除的值: ";
    if (std::cin >> val) {
        try {
            bool changed = DelX(L, val);
            std::cout << (changed ? "删后链表: " : "未找到对应值，链表保持不变: ");
            ListPrint(L);
        } catch (const std::exception& ex) {
            print_error("删除指定值", ex);
        }
    }

    // 8. 逆置链表
    if (!ListRevert(L)) {
        std::cout << "逆置失败（链表为空）。" << std::endl;
    } else {
        std::cout << "逆置后链表: ";
        ListPrint(L);
    }

    // 9. 删除最小值结点
    try {
        ElemType delVal = 0;
        if (DelMin(L, delVal)) {
            std::cout << "删除最小值" << delVal << "后链表: ";
            ListPrint(L);
        }
    } catch (const std::exception& ex) {
        print_error("删除最小值", ex);
    }

    // 10. 删除区间
    std::cout << "测试删除区间(a, b): 请输入a和b: ";
    int a = 0;
    int b = 0;
    if (std::cin >> a >> b) {
        try {
            DelBet(L, a, b);
            std::cout << "删除后链表: ";
            ListPrint(L);
        } catch (const std::exception& ex) {
            print_error("区间删除", ex);
        }
    }

    // 11. 删除重复元素
    try {
        if (DelRep(L)) {
            std::cout << "去重后链表: ";
            ListPrint(L);
        }
    } catch (const std::exception& ex) {
        print_error("删除重复元素", ex);
    }

    // 12. 尾插法建表测试
    LinkList LT = ListCreateT();
    if (!LT) {
        std::cout << "尾插法链表建立失败，结束演示。" << std::endl;
        ListDestroy(L);
        return 0;
    }
    std::cout << "尾插法建立链表: ";
    ListPrint(LT);

    // 13. 拆分偶数、奇数
    LinkList odd = nullptr;
    LinkList even = nullptr;
    try {
        ListInit(odd);
        ListInit(even);
        SplitList(LT, odd, even);
        std::cout << "奇数项链表: ";
        ListPrint(odd);
        std::cout << "偶数项链表（逆序）: ";
        ListPrint(even);
    } catch (const std::exception& ex) {
        print_error("拆分链表", ex);
    }

    // Clean up memory
    ListDestroy(L);
    ListDestroy(LT);
    ListDestroy(odd);
    ListDestroy(even);

    return 0;
}

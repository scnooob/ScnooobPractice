# 建立本仓库的原因
使用codefa部署在平板上的codeserver无法安装github copilot插件，为了使用ai辅助修改代码，顺便熟悉一下git的基本操作，我建立了该仓库。

## 模块概览

| 模块 | 描述 | 入口 |
| ---- | ---- | ---- |
| SeqList | 顺序表相关的练习 | `SeqList/` |
| LinkedList / DList / DListN / CDLL | 各种链表结构的练习 | 对应子目录 |
| **LList** | 循环单链表（无哨兵结点）示例，包含 RAII 封装、迭代器、测试与演示 | `LList/` |

## LList 模块使用说明

LList 模块提供了 `practice::llist::CircularList`，内部自动管理内存。

### 编译
```bash
cd LList
make
```
编译成功后生成的可执行文件位于 `LList/output/main`。

### 运行自动测试
```bash
./output/main
```
默认运行一系列断言测试，覆盖：
- 空表行为
- 头/尾插入与删除
- 中间插入与删除
- 查找成功与失败场景
- 迭代器与循环结构检查
- 拷贝/移动语义与 RAII 行为

### 运行演示
```bash
./output/main --demo
```
提供一个简单的菜单式交互，演示插入、删除、查找、遍历等操作。也可以使用 `--both` 先运行测试再进入演示。

### 头文件文档
核心 API 位于 `LList/include/llist.hpp`，每个公开方法都带有详细注释与使用示例。

欢迎根据需要扩展更多功能或添加新的练习模块。

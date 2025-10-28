# 建立本仓库的原因
使用codefa部署在平板上的codeserver无法安装github copilot插件，为了使用AI辅助修改代码，顺便熟悉一下git的基本操作，我建立了该仓库。

## Stack 模块（新增）
Stack 模块位于 `Stack/` 目录，提供一个基于 `std::vector` 的泛型栈实现，支持安全的内存管理与异常处理。

### 功能特性
- 头文件：`Stack/include/stack.hpp`
- 采用模板类 `ds::Stack<T>`，支持任意元素类型
- `push` / `pop` / `peek` / `clear` / `size` / `empty` 等常用栈操作
- 可选容量限制，超过限制时抛出 `std::overflow_error`
- 空栈下的 `pop` / `peek` 返回 `std::nullopt`，避免异常
- 提供 `set_capacity` 与 `capacity` 以便运行时管理上限

### 演示与自测
- 源文件 `Stack/src/main.cpp` 包含演示程序与自动化测试用例（基本操作、容量管理、压力测试、拷贝/移动语义等）
- 在 Stack 目录执行 `make run` 即可构建并运行测试

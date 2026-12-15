# C++ 学习与项目

记录 C++ 数据结构、STL 容器、多线程和相关项目练习的代码仓库，开发环境以 Windows + Visual Studio 2022 为主。

## 主要内容

- **高并发内存池项目**：实现 Thread Cache、Central Cache、Page Cache 三层结构，包含源码、单元测试、性能对比代码和设计图。
- **数据结构**：顺序表、链表、栈与队列、二叉搜索树、AVL 树、红黑树、B 树、哈希表、跳表、图、并查集等。
- **容器与智能指针**：模拟实现 `string`、`vector`、`list`，封装 `map/set`、`unordered_map/unordered_set`，以及智能指针练习。
- **日常练习**：以 `25_*` 命名的目录，用于记录平时学习和刷题代码。

## 运行方式

1. 大多数练手项目都带有 `.sln` 文件，使用 Visual Studio 2022 打开对应目录中的解决方案即可编译运行。
2. `高并发内存池项目` 没有单独的解决方案文件，可在 Visual Studio 中新建 C++ 控制台项目，将 `高并发内存池项目\源代码` 下的头文件和源文件加入工程，并以 `BenchMark.cpp` 中的 `main` 作为入口运行。

> 内存池代码使用 Windows 的 `VirtualAlloc` / `VirtualFree`，建议在 Windows 环境下编译。

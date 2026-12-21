# 源码与构建

[文档索引](README.md) · [项目规范](../Agent.md) · [验收清单](verification.md)

运行演示只需要 [index.html](../index.html)。修改核心算法时，先找到对应的源文件和生成脚本，再按模块说明同步内嵌代码、事件行号和 WebAssembly。

## 排序

[C11 汇总](../sort-algorithms.c) · [C++17 汇总](../sort-algorithms.cpp) · [排序模块的构建范围](implementation.md#运行和交付)

| 内容 | 脚本 |
| --- | --- |
| [排序扩展源码](../scripts/sort_modes.c.in)与双语言模式 | [构建](../scripts/build_sort_modes.py) · [回归](../scripts/check_sort_modes.mjs) |
| 简单选择的选小与选大 | [build_selection.py](../scripts/build_selection.py) |
| 折半插入、希尔排序 | [build_insertions.py](../scripts/build_insertions.py) |
| 大根堆与小根堆 | [build_heap_sort.py](../scripts/build_heap_sort.py) |
| 基数、计数排序 | [build_distribution.py](../scripts/build_distribution.py) |
| 两侧事件、原始编号和代码行回归 | [check_comparison.mjs](../scripts/check_comparison.mjs) |

## 查找回归

[查找专题测试](../scripts/check_search_modes.mjs) 直接运行离线模块和页面步骤适配器，使用 Node.js 标准库。

## 其他算法

| 模块 | 源码 | 构建与检查 |
| --- | --- | --- |
| 线性结构、矩阵、串、外部排序、部分树与图实验 | [C](../practice.c) · [C++](../practice.cpp) | [build_practice.py](../scripts/build_practice.py) · [模块说明](practice.md) |
| 顺序、分块、折半、BST、AVL 与 ASL | [C](../search.c) · [C++](../search.cpp) | [build_search.py](../scripts/build_search.py) |
| 散列表 | [C](../hash_table.c) · [C++](../hash_table.cpp) | [build_hash_table.py](../scripts/build_hash_table.py) |
| B 树与 B+ 树 | [C](../multiway.c) · [C++](../multiway.cpp) | [build_multiway.py](../scripts/build_multiway.py) |
| 红黑树 | [C](../red-black-tree.c) | [build_redblack.py](../scripts/build_redblack.py) |
| 二叉树四种遍历 | [C](../tree-algorithms.c) | [遍历与重建](tree.md) |
| 树的三种存储结构 | [C](../tree-storage.c) | [build_storage.py](../scripts/build_storage.py) |
| 图遍历与生成森林 | [C](../graph-traversal.c) | [build_graph.py](../scripts/build_graph.py) |
| 最小生成树 | [C](../minimum-spanning-tree.c) · [C++](../minimum-spanning-tree.cpp) | [build_mst.py](../scripts/build_mst.py) · [check_mst.py](../scripts/check_mst.py) |
| 最短路径 | [C](../shortest-path.c) · [C++](../shortest-path.cpp) | [build_mst.py](../scripts/build_mst.py) · [check_paths.py](../scripts/check_paths.py) |
| 树与图的 C++ 对照代码 | [C++17 汇总](../tree-graph-algorithms.cpp) | [build_cpp_views.py](../scripts/build_cpp_views.py) |

## 检查

在仓库根目录运行 [check_spec.py](../scripts/check_spec.py)。原生测试需要 Clang 和 Clang++，排序对比的事件回归需要 Node.js。

```sh
python3 scripts/check_spec.py
python3 scripts/check_spec.py --native
node scripts/check_comparison.mjs
```

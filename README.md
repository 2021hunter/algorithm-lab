# 算法实验室

一个可以离线使用的中文算法学习网页。用自己的数据逐步观察排序，或者扮演操作系统做页面置换决策。

[打开算法实验室](https://2021hunter.github.io/algorithm-lab/) · [直接体验二叉树遍历](https://2021hunter.github.io/algorithm-lab/#tree)

## 快速开始

下载仓库并解压，用 Chrome 打开 [index.html](index.html)。也可以单独下载这个 HTML 文件。页面内嵌排序所需的 WebAssembly 模块，无需启动服务或安装编译器。

## 排序演示

在左侧选择冒泡、快速、简单选择、直接插入、二路归并或堆排序。输入 2 到 64 个数字，或随机生成一组数据。点击任意步骤回看数组、变量和对应的 C 或 C++ 语句。

- 试试输入 `5, 4, 3, 2, 1`，对比两个冒泡方向的第一轮结果。
- 按空格播放或暂停，左右方向键逐步移动。切换语言时保留当前步骤。
- 代码区展示核心函数。复制或下载可获得带当前输入的完整程序。全部算法也可在 [C11 源码](sort-algorithms.c)和 [C++17 源码](sort-algorithms.cpp)中查看。树的遍历见 [tree-algorithms.c](tree-algorithms.c)。

![排序演示与分轮回放](sort-preview.png)

## 二叉树遍历

从侧栏「树与图」进入二叉树遍历。输入层序序列，用 `#` 表示空结点，观察前序、中序、后序和层序四种遍历的执行过程。

- 默认示例 `A B C # D # E`，四种序列分别为 `ABDCE`、`BDACE`、`DBECA`、`ABCDE`。
- 层序遍历会显示辅助队列的变化，出队时高亮队头，左右孩子依次入队。
- 「三序互推」标签页可由前序+中序或后序+中序重建二叉树，并输出层序结果。前序+后序不能唯一确定。

![层序遍历、步骤和代码高亮](tree-preview.png)

## 分页挑战

从侧栏进入分页挑战。缺页时点击页框，或按对应数字键决定换出哪一页。按 H 查看提示，按 Z 撤销。每关结束后，可以比较自己与 FIFO、LRU、OPT 的缺页次数。

![分页挑战与策略选择](preview.png)

## 维护与检查

开发前阅读[项目规范](Agent.md)和[文档索引](docs/README.md)。在仓库根目录运行以下命令检查文档、页面和示例代码。

```sh
python3 scripts/check_spec.py
python3 scripts/check_spec.py --native
```

第二条命令还需要 Clang 和 Clang++。有关内嵌排序模块的维护边界与浏览器测试，见[代码与交互](docs/implementation.md)和[验收清单](docs/verification.md)。

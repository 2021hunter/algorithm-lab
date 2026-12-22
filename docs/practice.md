# 演示模块维护

[文档目录](README.md) · [源码与脚本](source-map.md) · [验收清单](verification.md)

## 运行与维护

各实验共用进度、步骤记录、变量区、代码放大和播放控件。编辑输入后按 Enter 或点「应用」。换实验再返回时，恢复最近一次成功应用的输入和步骤。随机生成重新开始。选择记录或拖动进度条直接定位到对应快照。

[practice.c](../practice.c) 在 C11 中执行算法。用 `python3 scripts/build_practice.py` 将 WebAssembly、核心函数和事件行号写入 [index.html](../index.html)，同时生成 [practice.cpp](../practice.cpp)。构建需要支持 wasm32 的 Clang 和 wasm-ld，可通过 `--linker` 指定链接器。页面打开时无需编译。修改算法后重新生成，再运行 `python3 scripts/check_spec.py --native`。核心函数由 `@core` 与 `@end` 标记，`STEP` 的行号映射在[生成脚本](../scripts/build_practice.py)维护。C++17 示例用 std::array 引用传递数组，C 与 C++ 视图共用事件。

表达式树用同一次运行的事件还原两阶段快照。建树显示 `exprBuild`，先序显示 `prefix`，中序和后序显示 `exprWalk`。按输入位置标记结点，输出中的配对括号只占输出位置。用 `node scripts/check_expression_tree.mjs` 检查六种转换、步骤和源码行号。

## 输入与样例

| 模块 | 查看内容 |
| --- | --- |
| [线性结构](guides/linear.md) | 顺序表、链表、栈与队列互模拟、三种表达式求值、汉诺塔与递归对比 |
| [数组与矩阵](guides/matrices.md) | 压缩存储、快速转置、稀疏矩阵运算 |
| [串](guides/strings.md) | 码点下标、替换范围、BF 与 KMP |
| [外部排序](guides/external.md) | 工作区、初始段、归并路数与读写统计 |
| [树与集合](guides/trees.md) | 非递归遍历、森林转换、双向线索遍历、表达式树六向转换、并查集与哈夫曼编码 |
| [图](guides/graphs.md) | 存储、连通性、欧拉路径、生成树唯一性、Bellman-Ford、传递闭包、拓扑排序与关键路径 |
| [考研综合](guides/exam.md) | 二叉树统计、判定和最近公共祖先 |

排序对比直接使用已有的排序模块。其事件与原始编号映射见[排序对比与复杂度速查](implementation.md#排序对比与复杂度速查)。

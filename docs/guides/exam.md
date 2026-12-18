# 考研综合

[文档目录](../README.md) · [项目首页](../../README.md) · [打开实验室](https://2021hunter.github.io/algorithm-lab/)

## 二叉树综合

- [高度、宽度与结点数](https://2021hunter.github.io/algorithm-lab/#treeStats)按层观察队列。[完全二叉树判定](https://2021hunter.github.io/algorithm-lab/#isComplete)检查第一个空位之后还有没有结点。
- [最近公共祖先](https://2021hunter.github.io/algorithm-lab/#commonAncestor)展示两个结点各自的上移路径。[二叉树相似性](https://2021hunter.github.io/algorithm-lab/#treeSimilar)并排标出两棵树第一次不匹配的位置。

[层次统计、完全性、公共祖先和相似性手算样例](../tree.md#二叉树综合)

## 排序对比与复杂度速查

- [排序稳定性](https://2021hunter.github.io/algorithm-lab/#stability)保留原始编号。[同步与性能](https://2021hunter.github.io/algorithm-lab/#sortRace)可任选两种排序，使用相同数据同步回放，比较实际操作次数。点击算法名切换对应的代码与解释。
- [复杂度速查](https://2021hunter.github.io/algorithm-lab/#complexity)可按类别、算法名或缩写搜索，点击表内名称打开演示。

试试输入 `2, 2, 1`。冒泡排序后两个 2 的编号仍是 #1、#2，简单选择排序会把它们换成 #2、#1。再输入 `1, 2, 2`，看同一种算法在不同输入下的变化。

下图使用默认序列，红框标出简单选择排序中两个 5 的编号变化。

![相等元素的原始编号](../images/exam/stability-preview.png)

[查看同步演示的计数规则](../implementation.md#排序对比与复杂度速查)

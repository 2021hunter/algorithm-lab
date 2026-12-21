# 查找算法

[文档目录](../README.md) · [项目首页](../../README.md) · [打开实验室](https://2021hunter.github.io/algorithm-lab/)

[顺序查找](https://2021hunter.github.io/algorithm-lab/#linear) · [分块查找](https://2021hunter.github.io/algorithm-lab/#block) · [折半查找](https://2021hunter.github.io/algorithm-lab/#binary) · [二叉搜索树](https://2021hunter.github.io/algorithm-lab/#bst) · [平衡二叉树](https://2021hunter.github.io/algorithm-lab/#avl) · [红黑树](https://2021hunter.github.io/algorithm-lab/#rbtree) · [B 树](https://2021hunter.github.io/algorithm-lab/#btree) · [B+ 树](https://2021hunter.github.io/algorithm-lab/#bplus) · [散列表](https://2021hunter.github.io/algorithm-lab/#hash)

## 五个动手练习

| 入口 | 操作 | 观察 |
| --- | --- | --- |
| [散列表](../hash.md) | 默认表删除 55，查询 11，再插入 66，扩容至 23 | 查找穿过已删槽，插入复用地址 0。迁移时逐条对照新旧地址。 |
| [B+ 树](../multiway.md) | 默认 4 阶树查询区间 [24, 53] | 从 24 开始沿叶子链收集 8 项，读到 61 停止。 |
| [二叉搜索树](../search.md) | 输入 1 至 7 的升序序列，展开「BST 与 AVL 对比」 | 分别比较查找成功与失败的平均长度，拖动滑块改变成功概率。 |
| 平衡二叉树 | 选择 LR 或 RL，点击失衡和两个旋转步骤 | 观察中间结点 20 上移，核对先后两次旋转的方向。 |
| [红黑树](../red-black.md) | 选择随机练习，点击「开始练习」 | 先观察颜色和亲属关系，再选修复方式。可回到题目重试。 |

## 线性表与搜索树

自定义序列和目标，观察哨兵、分块索引、折半区间与树上的查找路径。点击「构造判定树」查看折半中点和失败间隙。二叉搜索树与 AVL 树共用输入和删除记录。试试 AVL 的「删除示例」，观察删除 9 后的连续失衡与三次旋转。点击「计算明细」对照各关键字和失败区间的平均查找长度（ASL）。详见[查找算法](../search.md)、[C 源码](../../search.c)与 [C++ 源码](../../search.cpp)。

<details>
<summary>查看示例图 · 分块查找的索引和块内比较</summary>

![分块查找的索引和块内比较](../images/search/search-preview.png)

</details>

## B 树与 B+ 树

选择 3 至 8 阶，使用同一组数据对比建树、查找和删除。默认 4 阶示例中，查找 30 时 B 树在根结点命中，B+ 树沿索引下行至叶结点。点击「删除示例」逐步查看借位、合并和缩根。详见[操作说明与两种树的对照图](../multiway.md)。

<details>
<summary>查看示例图 · B+ 树叶子链与查找路径</summary>

![B+ 树叶子链与查找路径](../images/search/bplus-preview.png)

</details>

## 散列表

选择直接定址、除留余数、数字分析或平方取中，再选择开放定址法或拉链法处理冲突。开放定址法可选线性探测、平方探测、双散列或伪随机序列。建表和查找均可逐步回放。点击「计算明细」核对成功与失败 ASL 的每一项。[查看计算规则和手算示例](../hash.md)。

<details>
<summary>查看示例图 · 散列表探测路径与两类平均查找长度</summary>

![散列表探测路径与两类平均查找长度](../images/search/hash-preview.png)

</details>

## 红黑树

选择「查找算法 → 红黑树」。点击「建树过程」逐轮回看操作，点击「查找过程」在最终树上查找目标。输入目标并点击「删除」即可追加一次删除，用「删除过程」回放定位、移除与修复。可输入 `41, 38, 31, 12, 19, 8, 删12, 查19`，或使用插入、删除示例。点击操作序列跳到某个关键字，逐步查看比较、变色、左右旋和黑高变化。打开「显示 NIL」可以检查空叶。详见[操作说明](../red-black.md)和 [C11 源码](../../red-black-tree.c)。

<details>
<summary>查看示例图 · 红黑树插入与调整</summary>

![红黑树插入与调整](../images/search/red-black-preview.png)

</details>

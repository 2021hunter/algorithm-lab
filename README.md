# 算法实验室

一个可以离线使用的中文算法学习网页。用自己的数据逐步观察排序、查找、树和图，或者扮演操作系统做页面置换决策。

[打开算法实验室](https://2021hunter.github.io/algorithm-lab/) · [二叉树遍历](https://2021hunter.github.io/algorithm-lab/#tree) · [三序互推练习](https://2021hunter.github.io/algorithm-lab/#rebuild) · [树的存储](https://2021hunter.github.io/algorithm-lab/#storage) · [红黑树](https://2021hunter.github.io/algorithm-lab/#rbtree) · [图遍历](https://2021hunter.github.io/algorithm-lab/#graph) · [最小生成树](https://2021hunter.github.io/algorithm-lab/#mst) · [最短路径](https://2021hunter.github.io/algorithm-lab/#paths)

在线版在「快捷键」弹窗底部显示全站累计访问次数（PV）。从启用统计起，打开或刷新网页计一次。切换算法和回放步骤不会重复计数。离线版不发起统计请求。计数由 [Hits](https://hits.sh/privacy/) 提供，详见[统计口径](docs/implementation.md#访问统计)。

## 快速开始

下载仓库并解压，用 Chrome 打开 [index.html](index.html)。也可以单独下载这个 HTML 文件。页面内嵌排序、查找、树和图实验所需的 WebAssembly 模块，无需启动服务或安装编译器。

排序、查找、线性结构、数组与矩阵、串、树与图的「参考代码」右上角都可以切换 C 和 C++。放大代码后也能切换，当前步骤和高亮保持同步。树与图的两种语言共用同一组演示步骤，复制时只取所选语言的核心函数。完整的 [树与图 C++17 示例](tree-graph-algorithms.cpp) 可单独编译运行。

## 考研综合

- [高度、宽度与结点数](https://2021hunter.github.io/algorithm-lab/#treeStats)按层观察队列。[完全二叉树判定](https://2021hunter.github.io/algorithm-lab/#isComplete)检查第一个空位之后还有没有结点。
- [最近公共祖先](https://2021hunter.github.io/algorithm-lab/#commonAncestor)展示两个结点各自的上移路径。[二叉树相似性](https://2021hunter.github.io/algorithm-lab/#treeSimilar)并排标出两棵树第一次不匹配的位置。
- [排序稳定性](https://2021hunter.github.io/algorithm-lab/#stability)保留原始编号。[同步与性能](https://2021hunter.github.io/algorithm-lab/#sortRace)可任选两种排序，使用相同数据同步回放，比较实际操作次数。点击算法名切换对应的代码与解释。
- [复杂度速查](https://2021hunter.github.io/algorithm-lab/#complexity)可按类别、算法名或缩写搜索，点击表内名称打开演示。

![相等元素的原始编号](stability-preview.png)

## 线性结构

- [链栈](https://2021hunter.github.io/algorithm-lab/#linkedStack)和[链式队列](https://2021hunter.github.io/algorithm-lab/#linkedQueue)使用同一组操作。跟踪 top、front 和 rear，比较后进先出与先进先出。
- [双端队列](https://2021hunter.github.io/algorithm-lab/#deque) 可在普通、输入受限、输出受限间切换。对照队头到队尾的顺序与循环数组下标。
- [出栈序列判断](https://2021hunter.github.io/algorithm-lab/#stackOrder) 输入两组序列，查看辅助栈如何逐项匹配目标，或在哪一步无法继续。
- [顺序表](https://2021hunter.github.io/algorithm-lab/#seqList) 逐步观察容量翻倍、复制和元素搬移。
- [双链表](https://2021hunter.github.io/algorithm-lab/#doubleList)、[循环单链表](https://2021hunter.github.io/algorithm-lab/#circleList)、[循环双链表](https://2021hunter.github.io/algorithm-lab/#doubleCircle) 可用同一串操作对照前驱、后继和首尾连接。
- [静态链表](https://2021hunter.github.io/algorithm-lab/#cursorList) 同时查看数据链和备用链，观察游标如何分配与回收。
- [共享栈](https://2021hunter.github.io/algorithm-lab/#sharedStack) 左栈向右、右栈向左增长，共用一块数组。观察栈满时一个栈出栈，另一个栈复用刚释放的空位。
- [单链表操作](https://2021hunter.github.io/algorithm-lab/#linkedList) 按位插删、按值查找、按位取值和反转，观察指针如何改接。
- 链表进阶提供[原地逆置](https://2021hunter.github.io/algorithm-lab/#reverseList)、[有序合并](https://2021hunter.github.io/algorithm-lab/#mergeLists)、[查找中点](https://2021hunter.github.io/algorithm-lab/#listMiddle)和[判环与入口](https://2021hunter.github.io/algorithm-lab/#listCycle)。观察快慢指针相遇后如何找到入口。
- [循环队列](https://2021hunter.github.io/algorithm-lab/#queue) 可修改数组长度，演示入队、出队、读队头、判空、判满和回绕。
- [后缀表达式求值](https://2021hunter.github.io/algorithm-lab/#evaluate) 输入 `12 3 4 + * 5 -`，观察两个操作数如何出栈，最后得到 79。

- [括号匹配](https://2021hunter.github.io/algorithm-lab/#brackets) 输入 `([)]`，观察为什么当前右括号不能跳过栈顶。
- [中缀转后缀](https://2021hunter.github.io/algorithm-lab/#postfix) 输入 `12*(3+4)-5`，跟踪运算符栈，核对输出 `12 3 4 + * 5 -`。

## 数组与矩阵

- [二维数组](https://2021hunter.github.io/algorithm-lab/#array2D) 切换行优先、列优先，输入首地址和元素字节数，点击任意元素查看地址推导。
- [对称矩阵](https://2021hunter.github.io/algorithm-lab/#symmetric)、[三角矩阵](https://2021hunter.github.io/algorithm-lab/#triangle)、[三对角矩阵](https://2021hunter.github.io/algorithm-lab/#tridiagonal) 联动显示矩阵、压缩数组及下标公式。
- [稀疏矩阵加法](https://2021hunter.github.io/algorithm-lab/#sparseAdd)按坐标归并三元组，[稀疏矩阵乘法](https://2021hunter.github.io/algorithm-lab/#sparseMul)利用行起点按列累加。用分号分行，逗号分列。
- 用同一份稀疏矩阵对照[三元组](https://2021hunter.github.io/algorithm-lab/#triples)和[十字链表](https://2021hunter.github.io/algorithm-lab/#crossList)，在[快速转置](https://2021hunter.github.io/algorithm-lab/#fastTranspose)中逐列核对计数、起点与写入位置。

## 树、集合、串匹配与有向图

- [非递归遍历](https://2021hunter.github.io/algorithm-lab/#iterativeTree) 在先序、中序和后序间切换，观察辅助栈与最近访问的结点。
- [树与森林转换](https://2021hunter.github.io/algorithm-lab/#forest) 从单树或多棵树生成孩子兄弟二叉树，切换方向可以逐步还原。
- [森林遍历](https://2021hunter.github.io/algorithm-lab/#forestWalk) 并排对照森林及其二叉树的先序和中序访问过程。
- [线索二叉树](https://2021hunter.github.io/algorithm-lab/#threaded) 选择前序、中序或后序，观察线索建立，再沿线遍历。
- [并查集](https://2021hunter.github.io/algorithm-lab/#unionFind) 对比朴素合并、按大小合并与路径压缩，逐步检查双亲数组。
- [哈夫曼树与编码](https://2021hunter.github.io/algorithm-lab/#huffman) 每轮合并两棵树，累计 WPL，逐个字符编码再解码。
- 串的基本操作包括[截取子串](https://2021hunter.github.io/algorithm-lab/#substring)、[连接](https://2021hunter.github.io/algorithm-lab/#concat)和[替换](https://2021hunter.github.io/algorithm-lab/#replace)。用 `aaaaa` 查找 `aa` 并替换为 `X`，观察为什么得到 `XXa`。
- [串的模式匹配](https://2021hunter.github.io/algorithm-lab/#kmp) 比较 BF、KMP 和改进 KMP，逐项计算 next 和 nextval。
- [拓扑排序](https://2021hunter.github.io/algorithm-lab/#topo) 在同一张图上比较入度法、DFS、逆拓扑，观察多个起点与有环输入。
- [关键路径](https://2021hunter.github.io/algorithm-lab/#critical) 正向计算 ve，逆向计算 vl，核对每项活动的余量与多条关键路径。

详见[示例、预览与输入说明](docs/practice.md)。可单独下载 [C 源码](practice.c) 和 [C++ 源码](practice.cpp)。

## 排序演示

在左侧选择冒泡、快速、简单选择、直接插入、[折半插入](https://2021hunter.github.io/algorithm-lab/#binaryInsertionSort)、[希尔排序](https://2021hunter.github.io/algorithm-lab/#shellSort)、基数排序、计数排序、二路归并或堆排序。输入 2 到 64 个数字，或随机生成一组数据。点击任意步骤回看数组、变量和对应的 C 或 C++ 语句。

- 冒泡排序可[选大](https://2021hunter.github.io/algorithm-lab/#bubbleSort)或[选小](https://2021hunter.github.io/algorithm-lab/#bubbleBack)。输入 `5, 4, 3, 2, 1`，观察最大值向右、最小值向左移动。
- 简单选择排序可[选小](https://2021hunter.github.io/algorithm-lab/#selectionSort)或[选大](https://2021hunter.github.io/algorithm-lab/#selectionMax)。紫色标出当前候选项，扫描一轮后最多交换一次。两种策略最终均为升序。
- 选择折半插入排序，观察查找区间、中点和插入位置。相等时向右查找，保持相等元素的先后次序。
- 选择希尔排序，按下标颜色识别分组，深色下标标出当前组。默认 12 项的增量依次为 6、3、1，每个增量算一轮。
- 基数排序可在[低位优先 LSD](https://2021hunter.github.io/algorithm-lab/#radixSort)和[高位优先 MSD](https://2021hunter.github.io/algorithm-lab/#radixMSD)之间切换。LSD 从个位开始，每轮对整个数组分配、收集。MSD 从最高位开始，同样用[十个数位桶](radix-msd-preview.png)展示分配与收集。每个数位算一轮。默认示例第 26 步按百位收集完毕，框出下一轮需处理的三组。十位轮内依次处理百位的 0、3、4 号桶。第 43 步，436 按十位进入 3 号桶，随后排到 457 前面。
- [计数排序](https://2021hunter.github.io/algorithm-lab/#countingSort) 展示频次、累计计数、逆序放置和写回。两种算法均接受 2–64 个整数，可输入负数和重复值。计数排序要求最大值与最小值之差不超过 255。悬停查看原下标，可核对相等元素的顺序。
- 外部排序从[置换选择](https://2021hunter.github.io/algorithm-lab/#external)生成初始归并段，切到[败者树归并](https://2021hunter.github.io/algorithm-lab/#loserTree)继续合并。还可以对照[最佳归并树](https://2021hunter.github.io/algorithm-lab/#optimalMerge)与[多趟归并](https://2021hunter.github.io/algorithm-lab/#multiPass)。默认三路示例在归并阶段分别读写 44 和 58 条记录，试着改为四路观察差异。详见[示例与限制](docs/practice.md)。
- [二路归并排序](https://2021hunter.github.io/algorithm-lab/#mergeSort) 用一棵树展示递归过程。先向下分割，再从左右子节点取数，逐个写回父节点。试着跳到默认序列第 7 步，观察 18 从右段写入 A[0]。
- 在堆排序中切换[大根堆（升序）](https://2021hunter.github.io/algorithm-lab/#heapSort)和[小根堆（降序）](https://2021hunter.github.io/algorithm-lab/#minHeapSort)。试试输入 `1, 4, 3, 2`，观察堆顶与堆尾交换，再看孩子如何上移填补空位。
- 按空格播放或暂停，左右方向键逐步移动。切换语言时保留当前步骤。
- 代码区展示核心函数。复制或下载可获得带当前输入的完整程序。全部算法也可在 [C11 源码](sort-algorithms.c)和 [C++17 源码](sort-algorithms.cpp)中查看。树的遍历见 [tree-algorithms.c](tree-algorithms.c)。

![排序演示与分轮回放](sort-preview.png)

## 查找算法

[顺序查找](https://2021hunter.github.io/algorithm-lab/#linear) · [分块查找](https://2021hunter.github.io/algorithm-lab/#block) · [折半查找](https://2021hunter.github.io/algorithm-lab/#binary) · [二叉搜索树](https://2021hunter.github.io/algorithm-lab/#bst) · [平衡二叉树](https://2021hunter.github.io/algorithm-lab/#avl) · [红黑树](https://2021hunter.github.io/algorithm-lab/#rbtree) · [B 树](https://2021hunter.github.io/algorithm-lab/#btree) · [B+ 树](https://2021hunter.github.io/algorithm-lab/#bplus) · [散列表](https://2021hunter.github.io/algorithm-lab/#hash)

自定义序列和目标，观察哨兵、分块索引、折半区间与树上的查找路径。点击「构造判定树」查看折半中点和失败间隙。二叉搜索树与 AVL 树共用输入和删除记录。试试 AVL 的「删除示例」，观察删除 9 后的连续失衡与三次旋转。点击「计算明细」对照各关键字和失败区间的平均查找长度（ASL）。详见[查找算法](docs/search.md)、[C 源码](search.c)与 [C++ 源码](search.cpp)。

![分块查找的索引和块内比较](search-preview.png)

### B 树与 B+ 树

选择 3 至 8 阶，使用同一组数据对比建树、查找和删除。默认 4 阶示例中，查找 30 时 B 树在根结点命中，B+ 树沿索引下行至叶结点。点击「删除示例」逐步查看借位、合并和缩根。详见[操作说明与两种树的对照图](docs/multiway.md)。

![B+ 树叶子链与查找路径](bplus-preview.png)

### 散列表

选择直接定址、除留余数、数字分析或平方取中，再选择开放定址法或拉链法处理冲突。开放定址法可选线性探测、平方探测、双散列或伪随机序列。建表和查找均可逐步回放。点击「计算明细」核对成功与失败 ASL 的每一项。[查看计算规则和手算示例](docs/hash.md)。

![散列表探测路径与两类平均查找长度](hash-preview.png)

## 二叉树遍历

从侧栏「树与图」进入二叉树遍历。用逗号分隔层序序列，用 `#` 表示空结点，观察前序、中序、后序和层序四种遍历的执行过程。

- 直接输入结点数或点击加减号调整数量，再按「随机生成」换一棵树。支持 1–62 个不重复的字母或数字，空位不计入。
- 默认示例 `A, B, C, #, D, #, E`，四种序列分别为 `A, B, D, C, E`、`B, D, A, C, E`、`D, B, E, C, A`、`A, B, C, D, E`。
- 两个页面的「最大层数」默认留空。随机生成时可填 1–6，根为第 1 层。例如 3 层最多放 7 个结点，8 个结点至少需要 4 层。点框内的 × 可取消限制。
- 遍历和三序互推默认显示全树。拖动「树图宽度」或点加减号可放大、缩小。放大后左右拖动图形查看细节，点「适应宽度」恢复全图，保留当前步骤。
- 层序遍历会显示辅助队列的变化，出队时高亮队头，左右孩子依次入队。
- 「三序互推」标签页可由前序+中序或后序+中序重建二叉树，并输出层序结果。前序+后序不能唯一确定。

![层序遍历、步骤和代码高亮](tree-preview.png)

## 三序互推

选择「前序 + 中序 → 后序」或「后序 + 中序 → 前序」。可以输入两组序列后点击「开始推导」，也可以设置 1–62 个结点后点击「随机生成」。题目从第一步开始，切换方向可用同一棵树反向练习。

先看根如何划分中序区间，再看子树逐个连接。重建完成后，目标序列会随着访问逐项写出。点击记录、拖动进度条或用方向键回看任意一步。点击「查看结果」可直接跳到末步，再用「带入遍历演示」复核。

![三序互推中的左右子树划分](rebuild-preview.png)

## 树的存储

从「树与图 → 树的存储」进入，在同一棵有序树上切换双亲表示法、孩子表示法和孩子兄弟表示法。支持自定义输入、随机生成、调整结点数和限制最大层数。

试试 `A, B(A), C(A), D(A), E(B), F(B), G(D)`。点击 F，再切换三种表示法，观察双亲下标、孩子链表和右兄弟指针的变化。点击「算法说明」查看结构定义，参考代码区同步高亮 [C](tree-storage.c) 或 [C++](tree-graph-algorithms.cpp) 核心函数。

![树的存储与右兄弟指针](storage-preview.png)

## 红黑树

选择「查找算法 → 红黑树」。点击「建树过程」逐轮回看操作，点击「查找过程」在最终树上查找目标。输入目标并点击「删除」即可追加一次删除，用「删除过程」回放定位、移除与修复。可输入 `41, 38, 31, 12, 19, 8, 删12, 查19`，或使用插入、删除示例。点击操作序列跳到某个关键字，逐步查看比较、变色、左右旋和黑高变化。打开「显示 NIL」可以检查空叶。详见[操作说明](docs/red-black.md)和 [C11 源码](red-black-tree.c)。

![红黑树插入与调整](red-black-preview.png)

## 图的存储

在「树与图 → 图的存储」中，用同一组边对照[邻接矩阵](https://2021hunter.github.io/algorithm-lab/#adjMatrix)、[邻接表](https://2021hunter.github.io/algorithm-lab/#adjList)、[十字链表](https://2021hunter.github.io/algorithm-lab/#orthogonal)和[邻接多重表](https://2021hunter.github.io/algorithm-lab/#multiList)。每条边单独演示一轮。试着点击默认图的 C，再切换表示法，观察它的邻接点如何从矩阵中的一行变成一条链。详见[图的存储与遍历](docs/graph.md)。

## 图分析

- 在[带权邻接矩阵](https://2021hunter.github.io/algorithm-lab/#weightedMatrix)和[带权邻接表](https://2021hunter.github.io/algorithm-lab/#weightedList)之间切换，查看零权边 AC 与负权边 CD 如何存储。
- [BFS 最短路径](https://2021hunter.github.io/algorithm-lab/#bfsPath)按边数求距离。先从 A 到 F，再选 G 观察不可达的情况。
- 用同一组边对比[无向连通分量](https://2021hunter.github.io/algorithm-lab/#components)和[强连通分量](https://2021hunter.github.io/algorithm-lab/#scc)，查看有向图中哪些顶点能互相到达。
- [环路检测](https://2021hunter.github.io/algorithm-lab/#cycle)会标出找到的第一个环。[关节点与桥](https://2021hunter.github.io/algorithm-lab/#cuts)展示如何通过 DFS 树判断哪些点和边会影响连通性。
- [逆拓扑排序](https://2021hunter.github.io/algorithm-lab/#reverseTopo)从零出度顶点开始，逐轮移除入边并更新前驱。

详见[图的存储、遍历和分析](docs/graph.md)。

## 图遍历与生成树

选择「树与图 → 图遍历」，在原图左上角切换无向图和有向图，再对比广度优先与深度优先。无向图中 `AB` 可双向通行，有向图中 `AB` 表示 A → B。可自行输入边，或选好顶点数、首个起点和起点数后随机生成。出现多棵树时，点击「遍历起点」中的字母即可跳转。左侧观察原图，右侧查看树边是如何逐条加入的。试试在默认图中比较顶点 E 的双亲。详见[图遍历与生成树](docs/graph.md)与 [C11 源码](graph-traversal.c)。

![多起点图的遍历与生成森林](graph-preview.png)

## 最小生成树

选择「树与图 → 最小生成树」，在同一张带权无向图上切换 Prim 和 Kruskal。输入 `AB:6, AC:1, BC:5` 表示三条带权边，也可以随机生成连通图。默认示例中，切到 Kruskal 第 11 步，观察为什么权值为 4 的 CF 会被跳过。两种算法最后的总权值都是 14。详见[演示说明](docs/mst.md)、[C 源码](minimum-spanning-tree.c)和 [C++ 源码](minimum-spanning-tree.cpp)。

![Kruskal 跳过会形成环的边](mst-preview.png)

## 最短路径

选择「树与图 → 最短路径」。Dijkstra 从指定源点计算最短距离，Floyd 逐轮更新所有顶点之间的距离。可以切换带权有向图和无向图，点击距离查看具体路径。试试默认图中从 A 到 F 的距离，再反向查询 F 到 A。详见[演示说明](docs/paths.md)、[C 源码](shortest-path.c)和 [C++ 源码](shortest-path.cpp)。

![Floyd 比较当前路径与经 E 的路径](floyd-preview.png)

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

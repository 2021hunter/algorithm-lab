# 图

[文档目录](../README.md) · [项目首页](../../README.md) · [打开实验室](https://2021hunter.github.io/algorithm-lab/)

[图遍历](https://2021hunter.github.io/algorithm-lab/#graph) · [最小生成树](https://2021hunter.github.io/algorithm-lab/#mst) · [最短路径](https://2021hunter.github.io/algorithm-lab/#paths)

## 图的存储

在「树与图 → 图的存储」中，用同一组边对照[邻接矩阵](https://2021hunter.github.io/algorithm-lab/#adjMatrix)、[邻接表](https://2021hunter.github.io/algorithm-lab/#adjList)、[十字链表](https://2021hunter.github.io/algorithm-lab/#orthogonal)和[邻接多重表](https://2021hunter.github.io/algorithm-lab/#multiList)。每条边单独演示一轮。试着点击默认图的 C，再切换表示法，观察它的邻接点如何从矩阵中的一行变成一条链。详见[图的存储与遍历](../graph.md)。

`#graphStorage` 默认进入邻接矩阵。稀疏矩阵的十字链表仍使用 `#crossList`。

每轮先读取一条边。矩阵逐格写入，邻接表依次生成结点、记录后继、更新表头。共享结点只生成一次，分别接入两条链。每次写入都保留独立快照，未接入的结点不能提前出现在链中。初始化和收尾不计入轮次。切换结构时按边定位，切换语言时保持原步骤。

## 图遍历与生成树

选择「树与图 → 图遍历」，在原图左上角切换无向图和有向图，再对比广度优先与深度优先。无向图中 `AB` 可双向通行，有向图中 `AB` 表示 A → B。可自行输入边，或选好顶点数、首个起点和起点数后随机生成。出现多棵树时，点击「遍历起点」中的字母即可跳转。左侧观察原图，右侧查看树边是如何逐条加入的。试试在默认图中比较顶点 E 的双亲。详见[图遍历与生成树](../graph.md)与 [C11 源码](../../graph-traversal.c)。

<details>
<summary>查看示例图 · 多起点图的遍历与生成森林</summary>

![多起点图的遍历与生成森林](../images/graphs/graph-preview.png)

</details>

## 图分析

- 在[带权邻接矩阵](https://2021hunter.github.io/algorithm-lab/#weightedMatrix)和[带权邻接表](https://2021hunter.github.io/algorithm-lab/#weightedList)之间切换，查看零权边 AC 与负权边 CD 如何存储。
- [BFS 最短路径](https://2021hunter.github.io/algorithm-lab/#bfsPath)按边数求距离。先从 A 到 F，再选 G 观察不可达的情况。
- 用同一组边对比[无向连通分量](https://2021hunter.github.io/algorithm-lab/#components)和[强连通分量](https://2021hunter.github.io/algorithm-lab/#scc)，查看有向图中哪些顶点能互相到达。
- [环路检测](https://2021hunter.github.io/algorithm-lab/#cycle)会标出找到的第一个环。[关节点与桥](https://2021hunter.github.io/algorithm-lab/#cuts)展示如何通过 DFS 树判断哪些点和边会影响连通性。
- [逆拓扑排序](https://2021hunter.github.io/algorithm-lab/#reverseTopo)从零出度顶点开始，逐轮移除入边并更新前驱。

[图分析示例](../graph.md)共用 1 至 12 个顶点的输入规则。带权存储按边分轮。BFS 按出队顶点分轮，无向连通分量按 DFS 起点分轮，强连通分量、判环及关节点与桥按初次访问顶点分轮。初始化和收尾独立显示。只在无权简单图上执行连通性和最少边数分析。

详见[图的存储、遍历和分析](../graph.md)。

### 欧拉路径与回路

[欧拉路径与回路](https://2021hunter.github.io/algorithm-lab/#euler)要求每条边恰好使用一次，允许重复经过顶点。支持 1–12 个顶点的有向、无向简单图，忽略孤立顶点。无边时约定输出单点回路。

无向图允许 0 或 2 个奇度顶点。有向图要求各点出入度相等，或者仅起点多出一条、终点多入一条。走到无边可用时退栈，倒序读取退栈结果。试着输入 `AB, BC, CA, DE, EF, FD`，六个顶点的度都符合要求，但一次遍历只能覆盖一个分量。

## 最小生成树

选择「树与图 → 最小生成树」，在同一张带权无向图上切换 Prim 和 Kruskal。输入 `AB:6, AC:1, BC:5` 表示三条带权边，也可以随机生成连通图。默认示例中，切到 Kruskal 第 11 步，观察为什么权值为 4 的 CF 会被跳过。两种算法最后的总权值都是 14。详见[演示说明](../mst.md)、[C 源码](../../minimum-spanning-tree.c)和 [C++ 源码](../../minimum-spanning-tree.cpp)。

<details>
<summary>查看示例图 · Kruskal 跳过会形成环的边</summary>

![Kruskal 跳过会形成环的边](../images/graphs/mst-preview.png)

</details>

### 最小生成树唯一性

[唯一性判断](https://2021hunter.github.io/algorithm-lab/#mstUnique)从 Kruskal 选出的树开始。每轮加入一条非树边，回溯两端点间的树上路径，找出路径最大边。默认图可以用 CD 替换 BD，总权值仍为 8。把 CD 权值改为 4 再试，所有替换都会增加总权值，最小生成树唯一。不连通时只报告森林权值。

## 最短路径

选择「树与图 → 最短路径」。Dijkstra 从指定源点计算最短距离，Floyd 逐轮更新所有顶点之间的距离。可以切换带权有向图和无向图，点击距离查看具体路径。试试默认图中从 A 到 F 的距离，再反向查询 F 到 A。详见[演示说明](../paths.md)、[C 源码](../../shortest-path.c)和 [C++ 源码](../../shortest-path.cpp)。

<details>
<summary>查看示例图 · Floyd 比较当前路径与经 E 的路径</summary>

![Floyd 比较当前路径与经 E 的路径](../images/graphs/floyd-preview.png)

</details>

### Bellman-Ford

[单源最短路径](https://2021hunter.github.io/algorithm-lab/#bellmanFord)支持 −999 至 999 的有向边权。每轮按输入顺序松弛边，至多进行 V−1 轮。默认图从 A 到 F 的距离是 8，沿前驱回溯得到路径 A → C → B → D → E → F。

输入 5 个顶点和 `AB:1, BC:-2, CB:1, CD:3`。从 A 出发，B、C、D 受负环影响，距离为 −∞。E 不可达，距离为 ∞。改从 D 出发，负环不再可达，只有 D 的距离为 0。

## 有向图应用

### 传递闭包

[Warshall 算法](https://2021hunter.github.io/algorithm-lab/#closure)每轮允许经过一个新顶点。橙色标出两段已知关系，蓝色标出新关系。用 3 个顶点和 `AB, BC` 试验，经过 B 后 A 可达 C。传递闭包要求路径至少有一条边，自反传递闭包允许零长度路径，故可达对数分别为 3 和 6。

### 拓扑排序与关键路径

- [拓扑排序](https://2021hunter.github.io/algorithm-lab/#topo) 在同一张图上比较入度法、DFS、逆拓扑，观察多个起点与有环输入。
- [关键路径](https://2021hunter.github.io/algorithm-lab/#critical) 正向计算 ve，逆向计算 vl，核对每项活动的余量与多条关键路径。

### 拓扑排序

输入 3 个顶点，分别测试 `AB, BC`、`AB, AC`、`AB, BA`。三种模式都应依次给出唯一、不唯一、有环无解。入度法与逆拓扑记录第一次出现多个候选的位置，完整输出后再判定。DFS 检查相邻顶点间的直接边，若缺少该边就可以交换这两个相邻顶点。

进入「树与图 → 拓扑排序」或 `#topo`。顶点数 1–12，按 A–L 编号，边用 `AC, AD, BD, CE, DE, DF` 等形式表示，允许孤立顶点。入度法依次输出零入度点，逆拓扑法从零出度点开始，可用 `#reverseTopo` 直接打开。每轮输出一个可选顶点，并检查所有入边。DFS 使用三种访问状态，退出时从后向前填写序列。默认图的入度法输出 ABCDEF，DFS 输出 BADFCE，两者均满足每条边的起点在终点前。用 `AB, BC, CA` 验证环检测。队列耗尽后未输出的顶点可能包含环的后继，DFS 则可指出环上的顶点。

<details>
<summary>查看示例图 · 拓扑排序与入度更新</summary>

![拓扑排序与入度更新](../images/graphs/topo-preview.png)

</details>

### 关键路径

进入「树与图 → 关键路径」或 `#critical`。顶点数 1–12，至少一条活动边，持续时间 0–999。按拓扑序计算最早时间 ve，逆序计算最迟时间 vl。统一按所有源点同时开始、所有汇点均完成计算工期。活动 u → v 的 e = ve[u]，l = vl[v] − 持续时间，余量为 l − e。绿色边对应零余量活动。最后列出所有从起点到终点、至少包含一项活动的关键路径。图有环时停止计算。

默认图总工期 9，关键路径为 A → B → D → F 和 A → C → E → F，C → D 余量为 2。检查多起点、多个终点、零工期、负时长、重复边和环。

<details>
<summary>查看示例图 · 工期、活动余量和两条关键路径</summary>

![工期、活动余量和两条关键路径](../images/graphs/critical-preview.png)

</details>

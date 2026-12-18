# 算法实验室文档

先读[项目规范](../Agent.md)。下表给出每类改动的阅读与验收路径。

| 我要修改 | 先看 | 最少复核 |
| --- | --- | --- |
| 主题、侧栏、布局、适配或下拉框 | [界面与布局](interface.md) | 桌面、窄屏、长内容、键盘与焦点 |
| 新增排序、改变比较顺序或轮次 | [代码与交互](implementation.md) | 两种语言同输入逐步核对，编译导出程序 |
| 编辑器、记录、变量、代码展示或下载 | [代码与交互](implementation.md)、[界面与布局](interface.md) | 回放定位、切换语言、放大、复制和下载 |
| 外部排序、线索二叉树、并查集、哈夫曼树、线性结构、数组与矩阵、串操作与匹配、拓扑排序、关键路径 | [演示规范与样例](practice.md) | 冻结与解冻、败者树、最佳归并树、多趟归并、线索、双亲数组、顺序表扩容、链表指针与游标、地址推导、压缩存储、快速转置、链栈与链式队列、双端队列、出栈序列判断、队列回绕、共享栈空间复用、后缀求值、括号配对、运算符出栈、预处理、时间表、环、多个合法结果、双语代码与回放 |
| 考研综合 | [二叉树综合](tree.md#二叉树综合)、[排序对比与复杂度速查](implementation.md#排序对比与复杂度速查) | 层序统计与结构判定、双路同步、原始编号、复杂度口径与演示入口 |
| 分页挑战 | [代码与交互](implementation.md)、[界面与布局](interface.md) | 预装状态、自动命中、策略、撤销和结算 |
| 查找算法 | [查找算法](search.md)、[界面与布局](interface.md) | 哨兵、分块索引、折半判定树、搜索树删除与再平衡、五种查找的 ASL |
| 二叉树遍历、三序互推与森林 | [树与遍历](tree.md)、[界面与布局](interface.md) | 递归和非递归遍历、森林与二叉树互转、辅助栈与队列状态、随机出题、两种方向的推导回放与错误输入 |
| 树的存储 | [树的存储](storage.md)、[界面与布局](interface.md) | 多叉树输入、双亲下标、孩子链和右兄弟指针 |
| 散列表 | [散列表与 ASL](hash.md)、[界面与布局](interface.md) | 地址计算、开放定址、拉链、失败样本与平均查找长度 |
| B 树与 B+ 树 | [多路查找树](multiway.md)、[界面与布局](interface.md) | 阶数、路径、分裂、借位、合并、缩根、最大值索引与叶子链 |
| 红黑树 | [红黑树](red-black.md)、[界面与布局](interface.md) | 插入、删除、查找、黑高、旋转与代码同步 |
| 图的存储 | [图的四种表示法](graph.md)、[演示规范](practice.md) | 矩阵、邻接表、十字链表、邻接多重表与按边回放 |
| 图分析 | [图分析与手算样例](graph.md)、[交互规范](interface.md) | 带权存储、BFS 距离、连通分量、强连通分量、判环、关节点、桥与逆拓扑 |
| 图遍历 | [图遍历与生成树](graph.md)、[界面与布局](interface.md) | 有向图与无向图切换、队列、递归栈、两种生成树、孤立顶点和森林 |
| 最小生成树 | [Prim 与 Kruskal](mst.md)、[界面与布局](interface.md) | 代价更新、并查集判环、最小总权值、非连通图和代码同步 |
| 最短路径 | [带权图与最短路径](paths.md)、[界面与布局](interface.md) | 方向、前驱、距离矩阵、负权环与路径还原 |
| 修改规范、检查或准备交付 | [验收清单](verification.md) | 文档链接、离线入口及本次改动涉及的场景 |

## 项目文件

| 文件 | 用途 |
| --- | --- |
| [AGENTS.md](../AGENTS.md) | 项目级代理入口，指向统一规则 |
| [Agent.md](../Agent.md) | 全项目共同遵守的规则和完成条件 |
| [index.html](../index.html) | 自包含网页，含排序、查找、二叉树、树的存储、红黑树、图遍历、内嵌模块和分页挑战 |
| [scripts/build_distribution.py](../scripts/build_distribution.py) / [低位优先](../radix-sort-preview.png) / [高位优先](../radix-msd-preview.png) / [计数排序](../counting-sort-preview.png) | 整数排序离线模块、十个数位桶、同一数位的分组和轮末结果、累计计数及稳定输出 |
| [scripts/build_insertions.py](../scripts/build_insertions.py) | 从两种语言的汇总源码生成折半插入与希尔排序的独立程序、事件表和离线模块 |
| [scripts/build_heap_sort.py](../scripts/build_heap_sort.py) / [堆排序预览](../heap-preview.png) | 大根堆、小根堆的程序与离线模块生成，树与数组同步回放 |
| [折半插入预览](../binary-insertion-preview.png) / [希尔排序预览](../shell-sort-preview.png) | 查找区间、中点、增量序列和同组下标 |
| [sort-algorithms.c](../sort-algorithms.c) / [sort-algorithms.cpp](../sort-algorithms.cpp) | 全部排序的独立示例程序，含两个冒泡方向 |
| [tree-graph-algorithms.cpp](../tree-graph-algorithms.cpp) / [scripts/build_cpp_views.py](../scripts/build_cpp_views.py) | 树和图的 C++17 核心函数、原生测试及代码视图生成 |
| [C11](../search.c) / [C++17](../search.cpp) / [构建](../scripts/build_search.py) | 五种查找及 ASL、判定树、搜索树插入和删除、离线模块和对照测试 |
| [判定树](../decision-preview.png) / [ASL 明细](../search-asl-preview.png) | 折半查找的失败路径、间隙与平均比较次数 |
| [BST 删除](../bst-delete-preview.png) / [AVL 删除](../avl-delete-preview.png) | 中序后继和删除后的连续失衡 |
| [分块查找预览](../search-preview.png) / [AVL 预览](../avl-preview.png) | 索引定位与旋转前的失衡状态 |
| [tree-algorithms.c](../tree-algorithms.c) | 二叉树四种遍历的独立示例程序 |
| [tree-storage.c](../tree-storage.c) / [scripts/build_storage.py](../scripts/build_storage.py) | 三种存储结构、原生测试及离线模块生成 |
| [hash_table.c](../hash_table.c) / [hash_table.cpp](../hash_table.cpp) / [scripts/build_hash_table.py](../scripts/build_hash_table.py) | 散列表、ASL、原生测试与离线模块生成 |
| [开放定址预览](../hash-preview.png) / [拉链预览](../hash-chain-preview.png) | 散列表查找与统计 |
| [multiway.c](../multiway.c) / [multiway.cpp](../multiway.cpp) / [scripts/build_multiway.py](../scripts/build_multiway.py) | 两种多路查找树的算法、结构验证、离线模块与双语视图生成 |
| [B 树预览](../btree-preview.png) / [B+ 树预览](../bplus-preview.png) | 对比查找 30 时的路径与命中位置 |
| [red-black-tree.c](../red-black-tree.c) / [scripts/build_redblack.py](../scripts/build_redblack.py) | 红黑树的 C11 算法、性质检查和离线模块生成 |
| [graph-traversal.c](../graph-traversal.c) / [scripts/build_graph.py](../scripts/build_graph.py) | 图遍历、生成森林与离线构建 |
| [C11](../minimum-spanning-tree.c) / [C++17](../minimum-spanning-tree.cpp) / [构建](../scripts/build_mst.py) / [测试](../scripts/check_mst.py) | 最小生成森林的算法、离线模块和穷举对照 |
| [mst-preview.png](../mst-preview.png) | Kruskal 判环与选边示例 |
| [C11](../shortest-path.c) / [C++17](../shortest-path.cpp) / [构建](../scripts/build_mst.py) / [测试](../scripts/check_paths.py) | Dijkstra 与 Floyd 的离线模块、教学代码与最短路径对照 |
| [Dijkstra 预览](../dijkstra-preview.png) / [Floyd 预览](../floyd-preview.png) | 单源距离表与各顶点间距离矩阵 |
| [graph-preview.png](../graph-preview.png) | 多个遍历起点与生成森林 |
| [建树预览](../red-black-preview.png) / [查找预览](../rb-lookup-preview.png) / [删除预览](../rb-delete-preview.png) | 红黑树双红冲突、空叶、查找路径与删除修复 |
| [storage-preview.png](../storage-preview.png) | 孩子兄弟表示法的视觉对照图 |
| [带权矩阵](../weighted-matrix-preview.png) / [带权邻接表](../weighted-list-preview.png) | 零权、负权与无边 |
| [BFS 最短路径](../bfs-path-preview.png) | 源点、终点、前驱与不可达顶点 |
| [连通分量](../components-preview.png) / [强连通分量](../scc-preview.png) | 同一张图的两种划分 |
| [判环](../cycle-preview.png) / [关节点与桥](../cuts-preview.png) | 闭合路径和连通性 |
| [逆拓扑](../reverse-topo-preview.png) | 零出度队列与逆拓扑序列 |
| [邻接矩阵](../graph-matrix-preview.png) | 无向边的对称写入 |
| [邻接表](../adj-list-preview.png) | 两个端点分别头插 |
| [十字链表](../orthogonal-preview.png) | 通过弧尾和弧头分别查看出链、入链 |
| [邻接多重表](../multi-list-preview.png) | 根据端点选择后继指针 |
| [非递归后序](../iterative-tree-preview.png) | 检查栈顶、右孩子和 last |
| [森林转二叉树](../forest-preview.png) | 对照首孩子、兄弟和不同树的根 |
| [还原森林](../restore-forest-preview.png) | 从根的右链还原多棵树 |
| [森林中序](../forest-walk-preview.png) | 两种结构的访问顺序与栈快照 |
| [链栈](../linked-stack-preview.png) | 新结点的 next 指向旧栈顶 |
| [链式队列](../linked-queue-preview.png) | 最后一项摘下后需要复位 rear |
| [双端队列](../deque-preview.png) | 逻辑顺序与回绕后的数组下标 |
| [出栈序列判断](../stack-order-preview.png) | 无法匹配时的栈顶与目标 |
| [循环双链表](../double-circle-preview.png) | 核对前驱、后继与头结点 |
| [对称矩阵](../matrix-preview.png) | 核对镜像位置、压缩下标和地址 |
| [链表有序合并](../merge-lists-preview.png) | 同值优先取 A，核对结点身份和尾指针 |
| [判环与入口](../list-cycle-preview.png) | 从相遇点与表头同步出发 |
| [串替换](../string-replace-preview.png) | 核对本轮匹配范围与已写入的替换串 |
| [稀疏矩阵乘法](../sparse-mul-preview.png) | 核对参与乘法的两项、累加器和输出 |
| [快速转置](../fast-transpose-preview.png) | 核对列计数、行起点与输出三元组 |
| [层次统计](../tree-stats-preview.png) / [相似性](../tree-similar-preview.png) | 队列边界、实际层宽和首个结构差异 |
| [稳定性](../stability-preview.png) / [同步与性能](../sort-race-preview.png) | 重复项的原始位置和两侧累计操作次数 |
| [复杂度速查](../complexity-preview.png) | 关键词、分组和计算条件 |
| [scripts/check_comparison.mjs](../scripts/check_comparison.mjs) | 用 Node.js 核对内嵌排序模块的事件、编号和源码行 |
| [侧栏分组预览](../sidebar-preview.png) | 收起排序和查找分组，展开树与图，标记当前实验所在分组 |
| [sort-preview.png](../sort-preview.png) / [tree-preview.png](../tree-preview.png) / [rebuild-preview.png](../rebuild-preview.png) / [tree-width-preview.png](../tree-width-preview.png) / [preview.png](../preview.png) | 排序菜单、层序遍历、三序互推、大树宽度与独立分页画面的视觉对照图 |
| [scripts/check_spec.py](../scripts/check_spec.py) | 本地检查入口和可选原生编译测试 |

项目内的相对链接应在解压、复制目录或切换设备后继续有效。维护时从本目录中的实现与文档取材，避免引用个人电脑的绝对路径或临时构建目录。

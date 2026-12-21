# 算法实验室文档

[项目首页](../README.md) · [在线实验室](https://2021hunter.github.io/algorithm-lab/) · [离线入口](../index.html)

## 学习指南

从左列进入对应主题，查看可直接运行的示例、输入规则与分步截图。

| 主题 | 推荐练习 |
| --- | --- |
| [线性结构](guides/linear.md) | 追踪链表和栈队列互模拟、对照三种表达式求值、观察汉诺塔和递归栈 |
| [数组与矩阵](guides/matrices.md) | 推导压缩地址、转置三元组、按行累加非零乘积 |
| [串](guides/strings.md) | 从替换中的重叠匹配过渡到 BF、KMP 与 nextval |
| [树与集合](guides/trees.md) | 三序互推、双向线索遍历、表达式树、森林转换、并查集和哈夫曼编码 |
| [图](guides/graphs.md) | 存储与遍历、欧拉路径、最小生成树、最短路径、传递闭包、拓扑排序与关键路径 |
| [查找算法](guides/search.md) | 比较查找长度，跟踪搜索树调整和散列冲突 |
| [内部排序](guides/sorting.md) | 对比轮次、分组、堆调整以及稳定性 |
| [外部排序](guides/external.md) | 从置换选择到多路归并，计算读写次数 |
| [考研综合](guides/exam.md) | 计算树高和层宽、寻找公共祖先、同步对比两种排序 |
| [分页挑战](guides/paging.md) | 自己选择换出页，与 FIFO、LRU、OPT 对照 |

## 算法实现与手算样例

- **查找**　[顺序、分块、折半、BST 与 AVL](search.md) · [红黑树](red-black.md) · [B 树与 B+ 树](multiway.md) · [散列表](hash.md)
- **树与集合**　[遍历与综合题](tree.md) · [树的存储](storage.md)
- **图**　[图的存储、遍历与分析](graph.md) · [最小生成树](mst.md) · [最短路径](paths.md)
- **排序**　[排序规格](implementation.md#排序规格) · [外部排序](implementation.md#外部排序) · [排序对比与复杂度速查](implementation.md#排序对比与复杂度速查)

## 项目维护

| 工作 | 参考文档 |
| --- | --- |
| 理解项目约定 | [协作入口](../AGENTS.md) · [项目规范](../Agent.md) |
| 调整样式、布局或菜单 | [界面与布局](interface.md) |
| 修改输入、回放、语言或导出 | [代码与交互](implementation.md) · [演示模块维护](practice.md) |
| 查找 C/C++ 文件和生成脚本 | [源码与构建](source-map.md) |
| 运行检查和复核页面 | [验收清单](verification.md) |

## 新增内容放在哪里

同一主题的示例和截图放在对应指南中，算法约定与测试条件写入相关的实现文档和验收清单。只有新增独立主题时才扩展上面的目录。

预览图保存在 `docs/images/<主题>/`，沿用指南的英文文件名作为主题目录名。通用界面截图放在 `docs/images/interface/`。请在解释对应步骤的段落用相对路径引用图片，首页只保留一个入门示例。新增文档须在本页建立入口。

# 算法实验室

[在线使用](https://2021hunter.github.io/algorithm-lab/) · [学习指南](docs/README.md) · [复杂度速查](https://2021hunter.github.io/algorithm-lab/#complexity) · [源码与构建](docs/source-map.md)

输入自己的数据，逐步观察算法如何改变数组、指针、树和图。每一步都有操作说明，参考代码可在 C 和 C++ 之间切换。

## 第一次使用

1. 打开[排序稳定性对比](https://2021hunter.github.io/algorithm-lab/#stability)，保留默认序列 `5, 3, 5, 2, 8, 3, 1, 6`。
2. 按空格播放或暂停，用左右方向键单步移动。观察两个 5 的原始编号 `#1` 和 `#3` 在冒泡排序和简单选择排序中如何变化。
3. 点击步骤记录回看一次交换，再点击算法名，查看对应的代码和解释。

![排序对比中两个相等元素的原始编号](docs/images/exam/stability-preview.png)

## 按主题学习

| 主题 | 指南 |
| --- | --- |
| 排序与查找 | [内部排序](docs/guides/sorting.md) · [外部排序](docs/guides/external.md) · [查找算法](docs/guides/search.md) |
| 线性结构与存储 | [线性表、栈和队列](docs/guides/linear.md) · [数组与矩阵](docs/guides/matrices.md) · [串](docs/guides/strings.md) |
| 树与图 | [树与集合](docs/guides/trees.md) · [图](docs/guides/graphs.md) |
| 综合练习 | [考研综合](docs/guides/exam.md) · [操作系统分页挑战](docs/guides/paging.md) |

## 离线使用

下载仓库并解压，或单独保存 [index.html](index.html)，用 Chrome 打开即可。算法模块已嵌入页面，无需安装编译器或启动服务。只有在线版会请求[访问统计](docs/implementation.md#访问统计)。

## 参与维护

请先阅读[项目规范](Agent.md)和[文档索引](docs/README.md)。在仓库根目录执行 `python3 scripts/check_spec.py`。修改算法、源码或内嵌模块后，再运行 `python3 scripts/check_spec.py --native`，并按[验收清单](docs/verification.md)检查交互。

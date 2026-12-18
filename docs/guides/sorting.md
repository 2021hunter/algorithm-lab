# 内部排序

[文档目录](../README.md) · [项目首页](../../README.md) · [打开实验室](https://2021hunter.github.io/algorithm-lab/)

在左侧选择冒泡、[快速排序](https://2021hunter.github.io/algorithm-lab/#quickSort)、简单选择、[直接插入](https://2021hunter.github.io/algorithm-lab/#insertionSort)、[折半插入](https://2021hunter.github.io/algorithm-lab/#binaryInsertionSort)、[希尔排序](https://2021hunter.github.io/algorithm-lab/#shellSort)、基数排序、计数排序、二路归并或堆排序。输入 2 到 64 个数字，或随机生成一组数据。点击任意步骤回看数组、变量和对应的 C 或 C++ 语句。

## 比较与插入

- 冒泡排序可[选大](https://2021hunter.github.io/algorithm-lab/#bubbleSort)或[选小](https://2021hunter.github.io/algorithm-lab/#bubbleBack)。输入 `5, 4, 3, 2, 1`，观察最大值向右、最小值向左移动。
- 简单选择排序可[选小](https://2021hunter.github.io/algorithm-lab/#selectionSort)或[选大](https://2021hunter.github.io/algorithm-lab/#selectionMax)。紫色标出当前候选项，扫描一轮后最多交换一次。两种策略最终均为升序。
- 选择折半插入排序，观察查找区间、中点和插入位置。相等时向右查找，保持相等元素的先后次序。
- 选择希尔排序，按下标颜色识别分组，深色下标标出当前组。默认 12 项的增量依次为 6、3、1，每个增量算一轮。

## 分配与计数

- 基数排序可在[低位优先 LSD](https://2021hunter.github.io/algorithm-lab/#radixSort)和[高位优先 MSD](https://2021hunter.github.io/algorithm-lab/#radixMSD)之间切换。LSD 从个位开始，每轮对整个数组分配、收集。MSD 从最高位开始，同样用[十个数位桶](../images/sorting/radix-msd-preview.png)展示分配与收集。每个数位算一轮。默认示例第 26 步按百位收集完毕，框出下一轮需处理的三组。十位轮内依次处理百位的 0、3、4 号桶。第 43 步，436 按十位进入 3 号桶，随后排到 457 前面。
- [计数排序](https://2021hunter.github.io/algorithm-lab/#countingSort) 展示频次、累计计数、逆序放置和写回。两种算法均接受 2–64 个整数，可输入负数和重复值。计数排序要求最大值与最小值之差不超过 255。悬停查看原下标，可核对相等元素的顺序。

[低位优先的分配过程](../images/sorting/radix-sort-preview.png) · [累计计数表](../images/sorting/counting-sort-preview.png)

## 归并与堆

- [二路归并排序](https://2021hunter.github.io/algorithm-lab/#mergeSort) 用一棵树展示递归过程。先向下分割，再从左右子节点取数，逐个写回父节点。试着跳到默认序列第 7 步，观察 18 从右段写入 A[0]。
- 在堆排序中切换[大根堆（升序）](https://2021hunter.github.io/algorithm-lab/#heapSort)和[小根堆（降序）](https://2021hunter.github.io/algorithm-lab/#minHeapSort)。试试输入 `1, 4, 3, 2`，观察堆顶与堆尾交换，再看孩子如何上移填补空位。

## 回放与源码

- 按空格播放或暂停，左右方向键逐步移动。切换语言时保留当前步骤。
- 代码区展示核心函数。复制或下载可获得带当前输入的完整程序。全部算法也可在 [C11 源码](../../sort-algorithms.c)和 [C++17 源码](../../sort-algorithms.cpp)中查看。

![排序演示与分轮回放](../images/sorting/sort-preview.png)

[排序规格与轮次](../implementation.md#排序规格) · [外部排序](external.md)

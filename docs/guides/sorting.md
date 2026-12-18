# 内部排序

[文档目录](../README.md) · [项目首页](../../README.md) · [打开实验室](https://2021hunter.github.io/algorithm-lab/)

在左侧选择冒泡、[快速排序](https://2021hunter.github.io/algorithm-lab/#quickSort)、简单选择、[直接插入](https://2021hunter.github.io/algorithm-lab/#insertionSort)、[折半插入](https://2021hunter.github.io/algorithm-lab/#binaryInsertionSort)、[希尔排序](https://2021hunter.github.io/algorithm-lab/#shellSort)、基数排序、计数排序、二路归并或堆排序。输入 2 到 64 个数字，或随机生成一组数据。点击任意步骤回看数组、变量和对应的 C 或 C++ 语句。

## 比较与插入

- 冒泡排序可[选大](https://2021hunter.github.io/algorithm-lab/#bubbleSort)或[选小](https://2021hunter.github.io/algorithm-lab/#bubbleBack)。输入 `5, 4, 3, 2, 1`，观察最大值向右、最小值向左移动。
- 简单选择排序可[选小](https://2021hunter.github.io/algorithm-lab/#selectionSort)或[选大](https://2021hunter.github.io/algorithm-lab/#selectionMax)。紫色标出当前候选项，扫描一轮后最多交换一次。两种策略最终均为升序。

### 直接插入与折半插入

点击输入框左侧的「默认序列」或下拉箭头，可按完整数字选择示例。两种插入排序共用选择，切换算法后可以对照同一组数据的比较与写入次数。默认序列中有两个 49，折半查找遇到相等元素时继续向右，后来的 49 会插在原来的 49 之后。

| 选择 | 初始序列 |
| --- | --- |
| 默认序列 | `49, 38, 65, 97, 76, 13, 27, 49` |
| 序列 1 | `4, 32, 40, 90, 80, 46, 21, 69` |
| 序列 2 | `1, 32, 46, 40, 80, 69, 90, 94` |
| 序列 3 | `2, 40, 21, 46, 69, 94, 90, 80` |
| 序列 4 | `90, 69, 80, 46, 21, 32, 94, 40` |

### 希尔排序

下列四组示例均按 `5 → 3 → 1` 排序。每个增量算一轮，同色下标属于同一组，深色下标标出当前组。默认序列的第一轮中，下标 5 与 10 相距 5，比较后 04 移到下标 5。第二轮它又移到下标 2，最后移到下标 1。

| 选择 | 初始序列 |
| --- | --- |
| 默认序列 | `49, 38, 65, 97, 76, 13, 27, 49, 55, 04` |
| 序列 1 | `13, 24, 7, 1, 8, 9, 11, 56, 34, 51, 2, 77` |
| 序列 2 | `8, 3, 9, 11, 2, 1, 4, 7, 5, 10, 6` |
| 序列 3 | `50, 26, 38, 80, 70, 90, 8, 30, 40, 20` |

手动更改数组、调整长度或随机生成后，增量从 ⌊n/2⌋ 开始逐轮减半取整。重新选取示例即可恢复固定增量。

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

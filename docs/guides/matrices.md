# 数组与矩阵

[文档目录](../README.md) · [项目首页](../../README.md) · [打开实验室](https://2021hunter.github.io/algorithm-lab/)

- [二维数组](https://2021hunter.github.io/algorithm-lab/#array2D) 切换行优先、列优先，输入首地址和元素字节数，点击任意元素查看地址推导。
- [对称矩阵](https://2021hunter.github.io/algorithm-lab/#symmetric)、[三角矩阵](https://2021hunter.github.io/algorithm-lab/#triangle)、[三对角矩阵](https://2021hunter.github.io/algorithm-lab/#tridiagonal) 联动显示矩阵、压缩数组及下标公式。
- [稀疏矩阵加法](https://2021hunter.github.io/algorithm-lab/#sparseAdd)按坐标归并三元组，[稀疏矩阵乘法](https://2021hunter.github.io/algorithm-lab/#sparseMul)利用行起点按列累加。用分号分行，逗号分列。
- 用同一份稀疏矩阵对照[三元组](https://2021hunter.github.io/algorithm-lab/#triples)和[十字链表](https://2021hunter.github.io/algorithm-lab/#crossList)，在[快速转置](https://2021hunter.github.io/algorithm-lab/#fastTranspose)中逐列核对计数、起点与写入位置。

## 输入与存储

按行输入完整矩阵，每个数为 −999 至 999 的整数。尺寸示例为 `4×5`，方阵可填 `4`。每个维度为 1 至 8，三角矩阵至少 2 阶。行列从 1 开始，存储下标从 0 开始。点击矩阵元素定位到相关步骤，点击存储数组可反查对应位置。模拟地址为首地址加上下标乘以元素字节数。

| 实验 | 核对方法 |
| --- | --- |
| 二维数组 `#array2D` | m 行 n 列的行优先下标为 (i−1)n+j−1，列优先为 (j−1)m+i−1 |
| 对称矩阵 `#symmetric` | 以输入的下三角生成对称矩阵。切换按行保存上、下三角，观察镜像元素共用地址 |
| 三角矩阵 `#triangle` | 保留选中的三角区，另一半统一取常量。常量下标为 n(n+1)/2 |
| 三对角矩阵 `#tridiagonal` | 带内下标为 2i+j−3，带外为 0，总计 3n−2 格 |
| 三元组 `#triples` | 按行扫描，将非零元的行、列和值写入表中 |
| 十字链表 `#crossList` | 逐个建立结点，先接入行链，再接入列链。结点编号取原矩阵中从 1 开始的行优先位置 |
| 快速转置 `#fastTranspose` | 从已生成的三元组开始，按列统计 num，求各目标行的 cpot，逐项写入并移动游标。默认起点为 0、1、2、4、4 |

![镜像元素与地址](../images/matrices/matrix-preview.png)

![逐项写入目标三元组](../images/matrices/fast-transpose-preview.png)

### 稀疏矩阵运算

用分号分行、逗号分列，例如 `1,0,2;0,3,0`。两张表各维度从输入推断，均为 1 至 8。三元组按行号、列号升序排列，压缩输入不计入演示轮次。

- 加法 `#sparseAdd` 要求同型，按坐标归并，每处理一个坐标记一轮。默认 A(1,3) 与 B(1,3) 的 3 和 −3 抵消，结果只有 5 个非零元。
- 乘法 `#sparseMul` 要求 A 的列数等于 B 的行数。按 A 的行分轮，每个 A(i,t) 只与 B 第 t 行的非零元相乘。默认 C(1,1) = 1 × 3 + 2 × 2 = 7。行末按列写入非零结果。

![按列累加非零乘积](../images/matrices/sparse-mul-preview.png)

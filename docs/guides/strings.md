# 串

[文档目录](../README.md) · [项目首页](../../README.md) · [打开实验室](https://2021hunter.github.io/algorithm-lab/)

- 串的基本操作包括[截取子串](https://2021hunter.github.io/algorithm-lab/#substring)、[连接](https://2021hunter.github.io/algorithm-lab/#concat)和[替换](https://2021hunter.github.io/algorithm-lab/#replace)。用 `aaaaa` 查找 `aa` 并替换为 `X`，观察为什么得到 `XXa`。
- [串的模式匹配](https://2021hunter.github.io/algorithm-lab/#kmp) 比较 BF、KMP 和改进 KMP，逐项计算 next 和 nextval。

## 串的基本操作

每个输入至多 64 个 Unicode 码点，位序从 1 开始，保留首尾空格。字符格以 ␣ 表示空格。

- 截取 `#substring` 每轮复制一个码点。起点允许等于串长加一，此时长度只能为 0。默认从「数据结构与算法」第 3 位取 4 项，得到「结构与算」。
- 连接 `#concat` 先复制 S，再复制 T。每次写入为一轮，允许任一串为空。
- 替换 `#replace` 每轮从一个起点尝试匹配，成功跳过整个匹配段，失败只复制起点字符。T 不能为空，V 为空表示删除。最多输出 255 个码点。默认把 `ABABACABA` 中的 `ABA` 替换为 `XY`，得到 `XYBACXY`。

![命中后写入替换串](../images/strings/string-replace-preview.png)

## 串的模式匹配

进入「串 → 模式匹配」或 `#kmp`。主串 1–64 个字符，模式串 1–24 个字符，区分大小写，按 Unicode 码点比较。下标从 1 起，0 表示没有找到。每轮对应一个对齐位置。比较次数只统计搜索阶段。

用 `ABABABCAB` 查找 `ABABC`，三种模式均在第 3 位命中。BF 比较 11 次，KMP 和改进 KMP 均比较 8 次。预处理表 next 为 `0, 1, 1, 2, 3`，nextval 为 `0, 1, 0, 1, 3`。用 `AAAAB` 查找 `AAAB` 可观察失配时的回退。另测模式串长于主串、中文字符、单字符和无匹配。

![模式串和两张跳转表](../images/strings/kmp-preview.png)

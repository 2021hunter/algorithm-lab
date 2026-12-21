# 线性结构

[文档目录](../README.md) · [项目首页](../../README.md) · [打开实验室](https://2021hunter.github.io/algorithm-lab/)

[表与链表](#表与链表) · [栈与队列](#栈与队列) · [表达式](#表达式与括号) · [递归](#递归与迭代) · [操作格式与手算示例](#操作格式与手算示例)

## 表与链表

- [顺序表](https://2021hunter.github.io/algorithm-lab/#seqList) 逐步观察容量翻倍、复制和元素搬移。
- [双链表](https://2021hunter.github.io/algorithm-lab/#doubleList)、[循环单链表](https://2021hunter.github.io/algorithm-lab/#circleList)、[循环双链表](https://2021hunter.github.io/algorithm-lab/#doubleCircle) 可用同一串操作对照前驱、后继和首尾连接。
- [静态链表](https://2021hunter.github.io/algorithm-lab/#cursorList) 同时查看数据链和备用链，观察游标如何分配与回收。
- [单链表操作](https://2021hunter.github.io/algorithm-lab/#linkedList) 按位插删、按值查找、按位取值和反转，观察指针如何改接。
- 链表进阶提供[原地逆置](https://2021hunter.github.io/algorithm-lab/#reverseList)、[有序合并](https://2021hunter.github.io/algorithm-lab/#mergeLists)、[查找中点](https://2021hunter.github.io/algorithm-lab/#listMiddle)和[判环与入口](https://2021hunter.github.io/algorithm-lab/#listCycle)。观察快慢指针相遇后如何找到入口。

## 栈与队列

- [顺序栈](https://2021hunter.github.io/algorithm-lab/#seqStack)从 top = −1 开始。观察入栈前先增加下标，出栈时先读取再减小下标。
- 用同一组操作对照[双栈模拟队列](https://2021hunter.github.io/algorithm-lab/#stackQueue)和[双队列模拟栈](https://2021hunter.github.io/algorithm-lab/#queueStack)，跟踪每次元素转移。见[操作示例](#顺序栈与栈队列互模拟)。
- [链栈](https://2021hunter.github.io/algorithm-lab/#linkedStack)和[链式队列](https://2021hunter.github.io/algorithm-lab/#linkedQueue)使用同一组操作。跟踪 top、front 和 rear，比较后进先出与先进先出。
- [双端队列](https://2021hunter.github.io/algorithm-lab/#deque) 可在普通、输入受限、输出受限间切换。对照队头到队尾的顺序与循环数组下标。
- [出栈序列判断](https://2021hunter.github.io/algorithm-lab/#stackOrder) 输入两组序列，查看辅助栈如何逐项匹配目标，或在哪一步无法继续。
- [共享栈](https://2021hunter.github.io/algorithm-lab/#sharedStack) 左栈向右、右栈向左增长，共用一块数组。观察栈满时一个栈出栈，另一个栈复用刚释放的空位。
- [循环队列](https://2021hunter.github.io/algorithm-lab/#queue) 可修改数组长度，演示入队、出队、读队头、判空、判满和回绕。

## 表达式与括号

- [前缀表达式求值](https://2021hunter.github.io/algorithm-lab/#prefixEval)和[中缀表达式直接求值](https://2021hunter.github.io/algorithm-lab/#infixEval)采用与后缀式相同的默认算式。对照[三种求值过程](#三种表达式求值)。
- [括号匹配](https://2021hunter.github.io/algorithm-lab/#brackets) 输入 `([)]`，观察为什么当前右括号不能跳过栈顶。
- [中缀转后缀](https://2021hunter.github.io/algorithm-lab/#postfix) 输入 `12*(3+4)-5`，跟踪运算符栈，核对输出 `12 3 4 + * 5 -`。
- [后缀表达式求值](https://2021hunter.github.io/algorithm-lab/#evaluate) 输入 `12 3 4 + * 5 -`，观察两个操作数如何出栈，最后得到 79。

## 递归与迭代

[汉诺塔](https://2021hunter.github.io/algorithm-lab/#hanoi)支持 1 至 8 个圆盘。盘 1 最小。H(n, A, B, C) 表示把 n 个盘从 A 经 B 移到 C。先把上方 n−1 个盘移至 B，再把盘 n 移至 C，最后把 B 上的盘移至 C。默认 3 盘共 7 次移动，第 4 次将盘 3 从 A 移到 C。点击下方的移动记录可以跳到对应盘面，调用与返回另有步骤。

[递归与非递归对比](https://2021hunter.github.io/algorithm-lab/#recursion)每步在两侧各推进一个事件，先结束的一侧保留最终结果。切换「递归 / 迭代」查看相应代码行。阶乘允许 n 为 0 至 12，0! = 1。斐波那契允许 n 为 0 至 10，F(0) = 0，F(1) = 1。试试 F(5)，两侧结果均为 5，递归调用 15 次，迭代执行 5 轮。调用次数与循环次数是两种不同的统计量。

## 操作格式与手算示例

顺序表、各类链表、链栈、链式队列、双端队列、循环队列和共享栈按操作分轮。用英文或中文逗号分隔，最多 64 条操作，元素值为 −999 至 999 的整数。点击操作按钮会把操作追加到末尾并跳至新一轮，点击图中操作条可回到任意一轮。

### 顺序表和链表对照

在下列五个入口输入相同的初始元素 `10,20,30,40` 和操作 `插2:15, 删3, 插4:35, 查30, 取2, 反转`。位序从 1 开始，最多 16 个初始元素。最后的元素顺序应为 40、35、30、15、10。

| 入口 | 观察内容 |
| --- | --- |
| 顺序表 `#seqList` | 数组下标从 0 开始，初始容量至少为 4。满表插入时用预分配缓冲区模拟容量翻倍，先逐项复制，再从尾部向右搬移 |
| 双链表 `#doubleList` | 观察插入、摘除和反转时 prior、next 的改写 |
| 循环单链表 `#circleList` | 以 H 为结束标志，空表时 H 指向自身 |
| 循环双链表 `#doubleCircle` | 尾结点的后继与首个数据结点的前驱均为 H，反转后检查两个方向 |
| 静态链表 `#cursorList` | 游标 0 为头结点，空游标为 −1。可用数据单元数取 8 与初始长度的较大值，删除后回收到备用链首 |

<details>
<summary>查看示例图 · 循环双链表指针</summary>

![循环双链表指针](../images/linear/double-circle-preview.png)

</details>

### 链表进阶

「线性结构 → 链表进阶」每条链允许 0 至 16 个结点，值为 −999 到 999 的整数。输入用逗号分隔，留空表示空表。编号从 1 开始，指针操作不改变编号。

| 模式 | 观察与核对 |
| --- | --- |
| 原地逆置 `#reverseList` | 每轮保存 next，改写 cur 的后继，再更新 prev 和 cur。输入 12,25,7，依次得到 12、25→12、7→25→12。 |
| 有序合并 `#mergeLists` | 两表均非递减。每轮比较两个首元结点，相等先取 A。余链整体接入。默认样例中 3 对应的 A2 先于 B2。 |
| 查找中点 `#listMiddle` | 每轮慢指针一步，快指针两步。默认 8 个结点，偏左为 #4，偏右为 #5。 |
| 判环与入口 `#listCycle` | 尾接位置 0 表示无环。默认在 #6 相遇，慢指针回到 #1，随后两指针每轮各走一步，在 #3 再次相遇。 |

<details>
<summary>查看示例图 · 合并时保留结点编号</summary>

![合并时保留结点编号](../images/linear/merge-lists-preview.png)

</details>

<details>
<summary>查看示例图 · 从表头和相遇点寻找入口</summary>

![从表头和相遇点寻找入口](../images/linear/list-cycle-preview.png)

</details>

### 单链表操作

进入 `#linkedList`。初始元素可留空，最多 16 个。带头结点，位序从 1 开始。输入 `插2:15, 查30, 取2, 删3, 反转`，依次观察前驱定位、按值查找首个匹配项、按位取值、摘下结点和头插法反转。位序越界时跳过当前操作。图中 # 编号表示结点身份，位序随插删和反转改变。C 使用真实指针和预分配的结点池，保留摘下的结点。构建时把 LINK 标记映射为快照和核心函数行号。

<details>
<summary>查看示例图 · 头插法反转单链表</summary>

![头插法反转单链表](../images/linear/linked-list-preview.png)

</details>

### 顺序栈与栈队列互模拟

容量为 1 至 12，最多 64 条操作，数值范围 −999 至 999。输入 `入10, 入20, 入30, 读, 出, 入40, 出`，容量设为 3。读操作保留元素，出操作移除元素。点击操作条回到对应轮次，用「追加操作」在末尾增加一轮。溢出或空结构取值会记录拒绝原因，后续操作仍会执行。

| 结构 | 读取和两次移除 | 观察重点 |
| --- | --- | --- |
| 顺序栈 | 30、30、40 | top 指向有效栈顶。另可输入「清空」「判空」「判满」。 |
| 双栈模拟队列 | 10、10、20 | 输出栈为空才整批倒栈。40 留在输入栈，等待已有队头出队。两个栈共用逻辑容量。 |
| 双队列模拟栈 | 30、30、40 | 先转移队头直到只剩一项。只读时将该项补到备用队尾，再交换两个队列的职责。 |

### 链栈与链式队列

进入 `#linkedStack` 或 `#linkedQueue`。使用相同的操作序列 `入10, 入20, 读, 出, 出, 入30, 入40, 出, 读`。读只返回栈顶或队头，空结构的读、出操作跳过并说明原因。结点池按入栈或入队顺序分配编号，摘下的结点保留以便回放。

- 链栈不带头结点。先将新结点的 next 指向旧栈顶，再更新 top。弹出时先保存数据，再将 top 移到后继。默认最后读到 30。
- 链式队列保留头结点 H。front 始终指向 H，入队时先接入 rear 的后继，再移动 rear。删除最后一项后，rear 必须重新指向 H。默认最后读到 40。

<details>
<summary>查看示例图 · 新结点指向原栈顶</summary>

![新结点指向原栈顶](../images/linear/linked-stack-preview.png)

</details>

<details>
<summary>查看示例图 · 摘下最后一项时的队尾</summary>

![摘下最后一项时的队尾](../images/linear/linked-queue-preview.png)

</details>

### 双端队列

进入 `#deque`。容量 m 取 1 至 12，以 len 区分空满，m 个槽位都可使用。front 指向队头，非空时队尾下标为 (front + len − 1) % m。头入使用 (front + m − 1) % m，尾入使用 (front + len) % m。头出使 front 向后移动一格，尾出直接缩减长度。

输入 `尾入10, 尾入20, 头入5, 尾出, 头读, 尾读`。普通模式允许两端入队和出队，输入受限仅允许尾入，输出受限仅允许头出。两端均可读取。切换模式从头重放同一串操作，被限制的操作保留在记录中，队列不变。

<details>
<summary>查看示例图 · 双端队列的逻辑与物理顺序</summary>

![双端队列的逻辑与物理顺序](../images/linear/deque-preview.png)

</details>

### 出栈序列判断

进入 `#stackOrder`。入栈序列和目标序列各为 1 至 64 个互异整数，取值 −999 至 999，两组元素应相同。每轮尝试弹出一个目标值，栈顶与目标相同就弹出，否则只可继续压入。每个元素至多压入、弹出各一次，时间和辅助空间均为 O(n)。

用 `1,2,3` 作为输入，目标 `2,3,1` 可以实现。目标 `3,1,2` 在 3 弹出后要求弹出 1，但 2 在栈顶且没有剩余输入，因此不合法。点击已尝试的目标可回到该轮起点。

<details>
<summary>查看示例图 · 检查无法弹出的目标</summary>

![检查无法弹出的目标](../images/linear/stack-order-preview.png)

</details>

### 循环队列

进入 `#queue`。数组长度 m 为 2 至 10，保留一格，容量为 m−1。front 指向队头，rear 指向下一写入位置。两者相等表示队空，`(rear + 1) % m == front` 表示队满。输入 `入10, 入20, 出, 读`，比较出队与只读队头。入队先写入再移动 rear，出队后原槽位按逻辑空位显示。

<details>
<summary>查看示例图 · 循环队列的指针和数组</summary>

![循环队列的指针和数组](../images/linear/queue-preview.png)

</details>

### 共享栈

进入 `#sharedStack`。两个后进先出的栈共用长度为 m 的数组，m 可取 1 至 12。左栈初始 `top[0] = -1`，右栈初始 `top[1] = m`。入栈先将选中一侧的栈顶向内移动一格，再写入值。出栈先读取栈顶，再将指针向外移动。读栈顶只取值。共享空间有 `top[1] - top[0] - 1` 个空位，两个栈顶相邻时不能再写入。任一栈都可独占整个数组。

可输入 `左入10, 右入-3, 左读, 右出`，也可在追加操作栏选择一侧后点击入栈、出栈或读栈顶。栈空时读取或弹出会跳过本轮。随机生成的序列会填满数组，演示一次失败的入栈，再释放并复用一个单元。

<details>
<summary>查看示例图 · 右栈弹出 70，释放下标 3</summary>

![右栈弹出 70，释放下标 3](../images/linear/shared-stack-preview.png)

</details>

### 三种表达式求值

| 表示 | 默认算式 | 计算顺序 |
| --- | --- | --- |
| 前缀 | `- * 12 + 3 4 / 6 2` | 从右往左扫描，先弹左操作数。 |
| 中缀 | `12 * (3 + 4) - 6 / 2` | 数值、运算符分栈。括号内优先，同级从左往右计算。 |
| 后缀 | `12 3 4 + * 6 2 / -` | 从左往右扫描，先弹右操作数。 |

三者结果均为 81。前缀和后缀用空格或逗号分隔各项。中缀支持带符号整数和圆括号，取括号内结果的相反数可写作 `0-(2+3)`。每式最多 64 项。整数除法向零截断，除数为零、32 位有符号整数溢出和语法错误均有提示。

### 后缀表达式求值

进入 `#evaluate`。用空格或逗号分隔 1 至 64 项，接受 32 位有符号整数和二元四则运算符。先弹出右操作数 b，再弹出左操作数 a，计算后压回。除法向零截断。除零、溢出、操作数不足或结束时栈内有多余元素均给出错误说明。

<details>
<summary>查看示例图 · 后缀表达式的数值栈</summary>

![后缀表达式的数值栈](../images/linear/evaluate-preview.png)

</details>

在左侧选择「括号匹配」或「中缀转后缀」。每轮读取一项，最后的清栈或检查单列为「收尾」。输入和栈下标从 0 开始，空栈时 `top = -1`。两种算法的时间和辅助空间均为 O(n)。

### 括号匹配

`#brackets` 接收 1–64 个圆括号、方括号或花括号，忽略空白。栈存左括号的下标。遇到右括号时只检查栈顶，成功后弹栈并记录配对下标。失配时保留现场。随机样例包含完整和缺少闭合符号的输入。

<details>
<summary>查看示例图 · 检查栈顶与当前右括号</summary>

![检查栈顶与当前右括号](../images/linear/brackets-preview.png)

</details>

### 中缀转后缀

`#postfix` 接受单字母变量、1–9 位非负整数、圆括号和二元 `+ - * /`，最多 64 项。连续数字构成一个操作数，空白分隔的两个数字不会合并。操作数编码为 `-(i+1)`，以便显示原始文本。栈内存放运算符和左括号。遇到右括号就逐项弹出直至丢弃左括号。同级运算按左结合处理。转换仅改变表示形式，不计算表达式的值。语法错误会中止转换。

在[表达式树与前缀式](https://2021hunter.github.io/algorithm-lab/#prefix)中用相同输入对照根、左、右的输出顺序。

合法表达式会显示完整的表达式树。叶结点是操作数，内部结点是运算符，括号只影响结构。按左子树、右子树、根的顺序遍历，得到的序列就是后缀式。默认样例的根为 `+`，左孩子为 `A`，右孩子为 `/`。点击任意结点可定位输出该项的步骤。

离线模块用后缀输出位置作为结点编号，遇到运算符时先取右孩子再取左孩子，用中序遍历对应回原式下标。这样相同字符出现多次也能单独定位。树只辅助观察，不增加转换步骤。输入有语法错误时保留原来的错误回放，不展示整树。

<details>
<summary>查看示例图 · 中缀转后缀与表达式树</summary>

![中缀转后缀与表达式树](../images/linear/postfix-preview.png)

</details>

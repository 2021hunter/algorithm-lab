/* 二叉树遍历教学示例（王道《数据结构》写法）
   存储：层序数组 A[1..n]，A[2i] 为左孩子，A[2i+1] 为右孩子。
   编译：cc -std=c11 -Wall -Wextra -pedantic tree-algorithms.c -o tree */
#include <stdio.h>
#include <stdbool.h>

#define MAXN 128

typedef char ElemType;

/* 王道教材使用二叉链表；这里为便于对照页面，用层序数组表示同一棵树。
   结点 i 的左孩子为 2i，右孩子为 2i+1，A[0] 闲置。 */
static ElemType A[MAXN];
static int N;

static bool valid(int i) { return i >= 1 && i <= N && A[i] != '#'; }

/* 前序遍历：根 → 左 → 右 */
void PreOrder(int i) {
  if (!valid(i)) return;
  printf("%c", A[i]);
  PreOrder(2 * i);
  PreOrder(2 * i + 1);
}

/* 中序遍历：左 → 根 → 右 */
void InOrder(int i) {
  if (!valid(i)) return;
  InOrder(2 * i);
  printf("%c", A[i]);
  InOrder(2 * i + 1);
}

/* 后序遍历：左 → 右 → 根 */
void PostOrder(int i) {
  if (!valid(i)) return;
  PostOrder(2 * i);
  PostOrder(2 * i + 1);
  printf("%c", A[i]);
}

/* 层序遍历：用循环队列实现广度优先 */
void LevelOrder(void) {
  int queue[MAXN], front = 0, rear = 0;
  if (N < 1) return;
  queue[rear++] = 1;                 /* 根入队 */
  while (front != rear) {
    int i = queue[front++];          /* 队头出队 */
    printf("%c", A[i]);
    if (valid(2 * i))     queue[rear++] = 2 * i;
    if (valid(2 * i + 1)) queue[rear++] = 2 * i + 1;
  }
}

/* 由层序数组建立示例树：A B C # D # E */
static void load(const char *s) {
  N = 0;
  while (*s && N < MAXN - 1) {
    while (*s == ' ') s++;
    if (!*s) break;
    A[++N] = *s++;
  }
}

int main(void) {
  load("A B C # D # E");
  printf("层序存储  ");
  for (int i = 1; i <= N; i++) printf("%c ", A[i]);
  putchar('\n');

  printf("PreOrder   ");  PreOrder(1);     putchar('\n');
  printf("InOrder    ");  InOrder(1);      putchar('\n');
  printf("PostOrder  ");  PostOrder(1);    putchar('\n');
  printf("LevelOrder ");  LevelOrder();    putchar('\n');

  /* 单结点 */
  load("A");
  printf("\n单结点\n");
  printf("PreOrder   ");  PreOrder(1);     putchar('\n');
  printf("LevelOrder ");  LevelOrder();    putchar('\n');

  /* 满二叉树 */
  load("A B C D E F G");
  printf("\n满二叉树\n");
  printf("PreOrder   ");  PreOrder(1);     putchar('\n');
  printf("InOrder    ");  InOrder(1);      putchar('\n');
  printf("PostOrder  ");  PostOrder(1);    putchar('\n');
  printf("LevelOrder ");  LevelOrder();    putchar('\n');
  return 0;
}

/* 有序树的三种存储方式。调用方保证标签唯一、双亲先于孩子，且不超过 MaxSize。 */
#include <stddef.h>
#define MaxSize 62
typedef char ElemType;

#ifdef __wasm__
extern void report(int owner, int line);
#define TRACE(owner) report((owner), __LINE__)
#else
#define TRACE(owner) ((void)0)
#endif

#define TRACE_ROOT(i) do { if (p == -1) TRACE(i); } while (0)

// @types parent
typedef struct {
  ElemType data;
  int parent;
} PTNode;
typedef struct {
  PTNode nodes[MaxSize];
  int n;
} PTree;

// @core parent
void AppendParent(PTree *T, ElemType x, int p) {
  int i = T->n++;
  T->nodes[i].data = x;
  T->nodes[i].parent = p;
  TRACE(i);
}
// @end

// @types child
typedef struct CTNode {
  int child;
  struct CTNode *next;
} CTNode;
typedef struct {
  ElemType data;
  CTNode *firstchild;
} CTBox;
typedef struct {
  CTBox nodes[MaxSize];
  CTNode links[MaxSize - 1];
  int n;
} CTree;

// @core child
void AppendChild(CTree *T, ElemType x, int p) {
  int i = T->n++;
  T->nodes[i] = (CTBox){x, NULL};
  TRACE_ROOT(i);
  if (p == -1) return;
  CTNode *q = &T->links[i - 1];
  *q = (CTNode){i, NULL};
  CTNode *last = T->nodes[p].firstchild;
  if (last == NULL) {
    T->nodes[p].firstchild = q;
    TRACE(p);
  } else {
    while (last->next) last = last->next;
    last->next = q;
    TRACE(last->child);
  }
}
// @end

// @types sibling
typedef struct CSNode {
  ElemType data;
  struct CSNode *firstchild, *nextsibling;
} CSNode, *CSTree;

// @core sibling
void AppendSibling(CSNode nodes[], int i, ElemType x, int p) {
  CSTree q = &nodes[i];
  *q = (CSNode){x, NULL, NULL};
  TRACE_ROOT(i);
  if (p == -1) return;
  CSTree last = nodes[p].firstchild;
  if (last == NULL) {
    nodes[p].firstchild = q;
    TRACE(p);
  } else {
    while (last->nextsibling)
      last = last->nextsibling;
    last->nextsibling = q;
    TRACE((int)(last - nodes));
  }
}
// @end

/* 用下标向界面提供指针目标。-1 表示空，根的 parent 也为 -1。 */
static PTree pt;
static CTree ct;
static CSNode cs[MaxSize];

void reset(void) {
  pt.n = ct.n = 0;
}

void append(int kind, int i, int x, int p) {
  if (kind == 0) AppendParent(&pt, (char)x, p);
  else if (kind == 1) AppendChild(&ct, (char)x, p);
  else AppendSibling(cs, i, (char)x, p);
}

int field(int kind, int i, int column) {
  if (kind == 0) return pt.nodes[i].parent;
  if (kind == 1) {
    CTNode *q = ct.nodes[i].firstchild;
    while (q && column-- > 0) q = q->next;
    return q ? q->child : -1;
  }
  CSTree ptr = column ? cs[i].nextsibling : cs[i].firstchild;
  return ptr ? (int)(ptr - cs) : -1;
}

#ifndef __wasm__
#include <assert.h>
#include <stdio.h>
int main(void) {
  const int p[] = {-1, 0, 0, 0, 1, 1, 3, 1};
  const int first[] = {1, 4, -1, 6, -1, -1, -1, -1};
  const int next[] = {-1, 2, 3, -1, 5, 7, -1, -1};
  reset();
  for (int i = 0; i < 8; ++i)
    for (int k = 0; k < 3; ++k) append(k, i, 'A' + i, p[i]);
  for (int i = 0; i < 8; ++i) {
    assert(field(0, i, 0) == p[i]);
    assert(field(2, i, 0) == first[i]);
    assert(field(2, i, 1) == next[i]);
    int j = 0;
    for (int child = first[i]; child >= 0; child = next[child])
      assert(field(1, i, j++) == child);
    assert(field(1, i, j) == -1);
  }
  for (int kind = 0; kind < 3; ++kind) {
    reset();
    for (int i = 0; i < MaxSize; ++i)
      append(kind, i, 'a', i ? 0 : -1);
    if (kind == 0) assert(field(0, MaxSize - 1, 0) == 0);
    if (kind == 1) assert(field(1, 0, MaxSize - 2) == MaxSize - 1);
    if (kind == 2) assert(field(2, MaxSize - 2, 1) == MaxSize - 1);
  }
  puts("OK: tree storage");
  return 0;
}
#endif

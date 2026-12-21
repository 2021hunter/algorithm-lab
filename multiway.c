// m 阶 B 树与 B+ 树。B+ 树每个孩子对应一个最大值索引。
#include <stdbool.h>
#include <stddef.h>

enum { MaxOrder = 8, MaxOps = 62, MaxNodes = 3 * MaxOps + 2 };
typedef struct Node {
  int n, key[MaxOrder + 1];
  struct Node *child[MaxOrder + 2], *parent, *next;
  bool leaf;
} Node;
static Node pool[MaxNodes], *root;
static int m, used;
static bool plus;

#ifdef __wasm__
static void snapshot(int line, Node *p, int i, Node *q, int value);
#define TRACE(event,p,i,q,v) snapshot(__LINE__,p,i,q,v)
#else
#define TRACE(...) ((void)0)
#endif

static Node *New(bool leaf) {
  Node *p = &pool[used++];
  p->n = 0;
  p->leaf = leaf;
  p->parent = p->next = NULL;
  for (int i = 0; i < MaxOrder + 2; ++i) p->child[i] = NULL;
  return p;
}

static int Slot(Node *p) {
  int i = 0;
  while (p->parent->child[i] != p) ++i;
  return i;
}

static void Link(Node *p, int i, Node *q) {
  p->child[i] = q;
  if (q) q->parent = p;
}

// B 树随关键字移动右孩子，B+ 树移动同下标的孩子。
static void Put(Node *p, int i, int key, Node *q) {
  int d = plus ? 0 : 1;
  for (int j = p->n; j > i; --j) {
    p->key[j] = p->key[j - 1];
    p->child[j + d] = p->child[j - 1 + d];
  }
  p->key[i] = key;
  Link(p, i + d, q);
  ++p->n;
}

static void Erase(Node *p, int i) {
  int d = plus ? 0 : 1;
  --p->n;
  for (int j = i; j < p->n; ++j) {
    p->key[j] = p->key[j + 1];
    p->child[j + d] = p->child[j + 1 + d];
  }
  p->child[p->n + d] = NULL;
}

// @core bFind
Node *BSearch(int key, int *pos) {
  Node *p = root;
  while (p) {
    int i = 0;
    TRACE(VISIT,p,-1,NULL,key);
    while (i < p->n) {
      TRACE(CMP,p,i,NULL,p->key[i]);
      if (key <= p->key[i]) break;
      ++i;
    }
    *pos = i;
    if (i < p->n && key == p->key[i]) {
      TRACE(HIT,p,i,NULL,key);
      return p;
    }
    if (p->leaf) break;
    TRACE(DOWN,p,i,p->child[i],key);
    p = p->child[i];
  }
  TRACE(MISS,p,-1,NULL,key);
  return NULL;
}
// @end

// @core bInsert
void BInsert(int key) {
  Node *p = root;
  if (!p) root = p = New(true);
  for (;;) {
    int i = 0;
    while (i < p->n && key > p->key[i]) ++i;
    if (i < p->n && key == p->key[i]) {
      TRACE(DUP,p,i,NULL,key);
      return;
    }
    if (p->leaf) {
      Put(p, i, key, NULL);
      TRACE(ADD,p,i,NULL,key);
      break;
    }
    TRACE(DOWN,p,i,p->child[i],key);
    p = p->child[i];
  }
  while (p->n == m) {
    int mid = (m - 1) / 2;
    int up = p->key[mid];
    TRACE(FULL,p,mid,NULL,up);
    Node *r = New(p->leaf);
    Link(r, 0, p->child[mid + 1]);
    for (int j = mid + 1; j < m; ++j)
      Put(r, r->n, p->key[j], p->child[j + 1]);
    p->n = mid;
    if (!p->parent) {
      root = New(false);
      Link(root, 0, p);
    }
    int i = Slot(p);
    p = p->parent;
    Put(p, i, up, r);
    TRACE(SPLIT,p,i,r,up);
  }
}
// @end

// @core bDelete
void BDelete(int key) {
  int i = 0, min = (m - 1) / 2;
  Node *p = BSearch(key, &i);
  if (!p) return;
  if (!p->leaf) {
    Node *r = p->child[i + 1];
    while (!r->leaf) r = r->child[0];
    TRACE(NEXT,r,0,p,r->key[0]);
    p->key[i] = r->key[0];
    p = r;
    i = 0;
  }
  Erase(p, i);
  TRACE(REMOVE,p,-1,NULL,key);
  while (p != root && p->n < min) {
    Node *a = p->parent;
    int j = Slot(p);
    Node *l = j > 0 ? a->child[j - 1] : NULL;
    Node *r = j < a->n ? a->child[j + 1] : NULL;
    TRACE(SHORT,p,-1,a,min);
    if (l && l->n > min) {
      Put(p, 0, a->key[j - 1], p->child[0]);
      Link(p, 0, l->child[l->n]);
      a->key[j - 1] = l->key[--l->n];
      TRACE(LEFT,p,0,l,p->key[0]);
      return;
    }
    if (r && r->n > min) {
      Put(p, p->n, a->key[j], r->child[0]);
      a->key[j] = r->key[0];
      Link(r, 0, r->child[1]);
      Erase(r, 0);
      TRACE(RIGHT,p,p->n-1,r,p->key[p->n-1]);
      return;
    }
    if (l) { r = p; p = l; --j; }
    Put(p, p->n, a->key[j], r->child[0]);
    for (int k = 0; k < r->n; ++k)
      Put(p, p->n, r->key[k], r->child[k + 1]);
    Erase(a, j);
    TRACE(MERGE,p,-1,a,j);
    p = a;
  }
  if (!root->n) {
    root = root->leaf ? NULL : root->child[0];
    if (root) root->parent = NULL;
    TRACE(SHRINK,root,-1,NULL,key);
  }
}
// @end

static int matches[MaxOps];

// @core plusRange
int PlusRange(int low, int high) {
  Node *p = root;
  int i = 0, n = 0;
  while (p) {
    i = 0;
    TRACE(ENTER,p,-1,NULL,low);
    while (i < p->n) {
      TRACE(LOWER,p,i,NULL,p->key[i]);
      if (p->key[i] >= low) break;
      ++i;
    }
    if (i == p->n) {
      TRACE(BEYOND,p,-1,NULL,low);
      return 0;
    }
    if (p->leaf) break;
    TRACE(DOWN,p,i,p->child[i],low);
    p = p->child[i];
  }
  while (p) {
    for (; i < p->n; ++i) {
      TRACE(UPPER,p,i,NULL,p->key[i]);
      if (p->key[i] > high) {
        TRACE(STOP,p,i,NULL,n);
        return n;
      }
      matches[n++] = p->key[i];
      TRACE(ACCEPT,p,i,NULL,p->key[i]);
    }
    i = 0;
    if (!p->next) break;
    TRACE(FOLLOW,p,-1,p->next,n);
    p = p->next;
    TRACE(ARRIVE,p,-1,NULL,n);
  }
  TRACE(FINISH,p,-1,NULL,n);
  return n;
}
// @end

// @core plusFind
Node *PlusSearch(int key, int *pos) {
  Node *p = root;
  while (p) {
    int i = 0;
    TRACE(VISIT,p,-1,NULL,key);
    while (i < p->n) {
      TRACE(CMP,p,i,NULL,p->key[i]);
      if (key <= p->key[i]) break;
      ++i;
    }
    if (i == p->n) break;
    if (p->leaf) {
      if (key != p->key[i]) break;
      *pos = i;
      TRACE(HIT,p,i,NULL,key);
      return p;
    }
    TRACE(DOWN,p,i,p->child[i],key);
    p = p->child[i];  // 索引相等也要下行
  }
  TRACE(MISS,p,-1,NULL,key);
  return NULL;
}
// @end

static int MaxKey(Node *p) { return p->key[p->n - 1]; }

// @core refresh
void Refresh(Node *p) {
  while (p->parent) {
    int i = Slot(p), max = MaxKey(p);
    p = p->parent;
    if (p->key[i] == max) break;
    p->key[i] = max;
    TRACE(INDEX,p,i,NULL,max);
  }
}
// @end

// @core plusInsert
void PlusInsert(int key) {
  Node *p = root;
  if (!p) root = p = New(true);
  while (!p->leaf) {
    int i = 0;
    while (i + 1 < p->n && key > p->key[i]) ++i;
    TRACE(DOWN,p,i,p->child[i],key);
    p = p->child[i];
  }
  int i = 0;
  while (i < p->n && key > p->key[i]) ++i;
  if (i < p->n && key == p->key[i]) {
    TRACE(DUP,p,i,NULL,key);
    return;
  }
  Put(p, i, key, NULL);
  TRACE(ADD,p,i,NULL,key);
  while (p->n > m) {
    int cut = (m + 1) / 2;
    TRACE(FULL,p,cut,NULL,p->key[cut]);
    Node *r = New(p->leaf);
    for (int j = cut; j < p->n; ++j)
      Put(r, r->n, p->key[j], p->child[j]);
    p->n = cut;
    if (p->leaf) {
      r->next = p->next;
      p->next = r;
    }
    if (!p->parent) {
      root = New(false);
      Put(root, 0, MaxKey(p), p);
    }
    int j = Slot(p);
    p->parent->key[j] = MaxKey(p);
    p = p->parent;
    Put(p, j + 1, MaxKey(r), r);
    TRACE(SPLIT,p,j+1,r,MaxKey(r));
  }
  Refresh(p);
}
// @end

// @core plusDelete
void PlusDelete(int key) {
  int i = 0, min = (m + 1) / 2;
  Node *p = PlusSearch(key, &i);
  if (!p) return;
  Erase(p, i);
  TRACE(REMOVE,p,-1,NULL,key);
  while (p != root && p->n < min) {
    Node *a = p->parent;
    int j = Slot(p);
    Node *l = j > 0 ? a->child[j - 1] : NULL;
    Node *r = j + 1 < a->n ? a->child[j + 1] : NULL;
    TRACE(SHORT,p,-1,a,min);
    if (l && l->n > min) {
      int k = l->n - 1;
      Put(p, 0, l->key[k], l->child[k]);
      Erase(l, k);
      TRACE(LEFT,p,0,l,p->key[0]);
      Refresh(l);
      break;
    }
    if (r && r->n > min) {
      Put(p, p->n, r->key[0], r->child[0]);
      Erase(r, 0);
      TRACE(RIGHT,p,p->n-1,r,p->key[p->n-1]);
      break;
    }
    if (l) { r = p; p = l; --j; }
    for (int k = 0; k < r->n; ++k)
      Put(p, p->n, r->key[k], r->child[k]);
    if (p->leaf) p->next = r->next;
    a->key[j] = MaxKey(p);
    Erase(a, j + 1);
    TRACE(MERGE,p,-1,a,j);
    p = a;
  }
  if (root->n == 0 || (!root->leaf && root->n == 1)) {
    root = root->leaf ? NULL : root->child[0];
    if (root) root->parent = NULL;
    TRACE(SHRINK,root,-1,NULL,key);
  } else {
    Refresh(p);
  }
}
// @end

void reset(int order, int kind) {
  root = NULL;
  used = 0;
  m = order;
  plus = kind != 0;
}

int run(int op, int key) {
  int pos = 0;
  if (op == 2)
    return (plus ? PlusSearch(key, &pos) : BSearch(key, &pos)) != NULL;
  if (op == 0) {
    if (plus) PlusInsert(key);
    else BInsert(key);
  } else {
    if (plus) PlusDelete(key);
    else BDelete(key);
  }
  return 0;
}

#ifdef __wasm__
// 先序保存结点 ID、双亲、叶标记、右邻、关键字数和全部关键字。
static int frame[MaxNodes * (MaxOrder + 6)], length;
extern void report(int line, int id, int i, int other, int value, int *data, int n);
static int id(Node *p) { return p ? (int)(p - pool) + 1 : 0; }
static void pack(Node *p) {
  frame[length++] = id(p);
  frame[length++] = id(p->parent);
  frame[length++] = p->leaf;
  frame[length++] = id(p->next);
  frame[length++] = p->n;
  for (int i = 0; i < p->n; ++i) frame[length++] = p->key[i];
  if (!p->leaf)
    for (int i = 0; i < p->n + !plus; ++i) pack(p->child[i]);
}
static void snapshot(int line, Node *p, int i, Node *q, int value) {
  length = 0;
  if (root) pack(root);
  report(line, id(p), i, id(q), value, frame, length);
}
#else
#include <assert.h>
#include <stdio.h>

static int ordered[MaxOps], size, level;
static Node *previous;
static void verify(Node *p, Node *parent, int depth) {
  assert(p && p->parent == parent);
  assert(p->n <= m - !plus);
  assert(p->n >= (parent ? (m + 1) / 2 - !plus : 1 + (plus && !p->leaf)));
  for (int i = 1; i < p->n; ++i) assert(p->key[i-1] < p->key[i]);
  if (p->leaf) {
    if (level == 0) level = depth;
    assert(level == depth);
    if (plus && previous) assert(previous->next == p);
    previous = p;
  }
  for (int i = 0; i < p->n; ++i) {
    if (!p->leaf) {
      verify(p->child[i], p, depth + 1);
      if (plus) assert(ordered[size - 1] == p->key[i]);
    }
    if (p->leaf || !plus) ordered[size++] = p->key[i];
  }
  if (!p->leaf && !plus) verify(p->child[p->n], p, depth + 1);
}

static unsigned seed = 27;
static int pick(int limit) {
  seed = seed * 1664525u + 1013904223u;
  return (int)((seed >> 8) % (unsigned)limit);
}
int main(void) {
  for (int kind = 0; kind < 2; ++kind)
    for (int order = 3; order <= MaxOrder; ++order)
      for (int trial = 0; trial < 200; ++trial) {
        reset(order, kind);
        int a[MaxOps];
        bool present[MaxOps] = {false};
        for (int i = 0; i < MaxOps; ++i) {
          int j = trial == 0 ? i : pick(i + 1);
          if (j != i) a[i] = a[j];
          a[j] = i;
        }
        for (int k = 0; k < 2 * MaxOps; ++k) {
          int left = 2 * MaxOps - k;
          int j = k < MaxOps ? k : pick(left);
          int x = a[j];
          if (k >= MaxOps) a[j] = a[left - 1];
          int op = k >= MaxOps;
          run(op, x - 31);
          run(op, x - 31);  // 重复插入或重复删除
          present[x] = !op;
          size = level = 0;
          previous = NULL;
          if (root) verify(root, NULL, 1);
          assert(!previous || !previous->next);
          int n = 0;
          for (int i = 0; i < MaxOps; ++i)
            if (present[i]) assert(ordered[n++] == i - 31);
          assert(n == size && used <= MaxNodes);
          assert(run(2, x - 31) == !op);
          int probe = pick(MaxOps);
          assert(run(2, probe - 31) == present[probe]);
          if (kind) {
            int low = probe - 31, high = low + k % 17, total = 0;
            int result = PlusRange(low, high);
            for (int v = 0; v < size; ++v)
              if (ordered[v] >= low && ordered[v] <= high)
                assert(matches[total++] == ordered[v]);
            assert(result == total);
          }
        }
        assert(!root);
      }
  puts("OK: B / B+ orders 3..8, 2400 insert-delete sequences, lookups and leaf chains");
  return 0;
}
#endif

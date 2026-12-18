// 表中有效数据下标为 1..n。0 保留给顺序查找的哨兵。
#include <stddef.h>
enum { Limit = 31, Nil = -10000 };
typedef struct { int maxKey, first, last; } Index;
typedef struct Node {
  int key, height;
  struct Node *left, *right;
} Node;

#ifdef __wasm__
static void trace(int line, int x, int y, int z);
#define TRACE(tag,x,y,z) trace(__LINE__, x, y, z)
#else
#define TRACE(...) ((void)0)
#endif

// @core linear
int Search_Seq(int A[], int n, int key) {
  A[0] = key;  // 哨兵
  TRACE(SENTINEL, n, 0, 0);
  int i = n;
  TRACE(SCAN, i, 0, 0);
  while (A[i] != key) {
    --i;
    TRACE(SCAN, i, 0, 0);
  }
  TRACE(RESULT, i, 0, 0);
  return i;  // 0 表示未找到
}
// @end

// @core block
int Search_Block(const int A[], const Index B[], int m, int key) {
  int j = 0;
  TRACE(INDEX, j, 0, 0);
  while (j < m && B[j].maxKey < key) {
    ++j;
    TRACE(INDEX, j, 0, 0);
  }
  if (j < m) {
    for (int i = B[j].first; i <= B[j].last; ++i) {
      TRACE(PROBE, i, j, 0);
      if (A[i] == key) {
        TRACE(HIT, i, j, 0);
        return i;
      }
    }
  }
  TRACE(MISS, 0, j, 0);
  return 0;
}
// @end

// @core binary
int Binary_Search(const int A[], int n, int key) {
  int low = 1, high = n;
  TRACE(RANGE, low, high, 0);
  while (low <= high) {
    int mid = low + (high - low) / 2;
    TRACE(MID, low, high, mid);
    if (A[mid] == key) {
      TRACE(FOUND, low, high, mid);
      return mid;
    }
    if (A[mid] > key) {
      high = mid - 1;
      TRACE(LOWER, low, high, mid);
    } else {
      low = mid + 1;
      TRACE(UPPER, low, high, mid);
    }
  }
  TRACE(EMPTY, low, high, 0);
  return 0;
}
// @end

static Node pool[Limit];
static int used;
static Node *NewNode(int key) {
  Node *p = &pool[used++];
  p->key = key;
  p->height = 1;
  p->left = p->right = NULL;
  return p;
}

// @core bst
void BST_Insert(Node **T, int key) {
  if (!*T) {
    *T = NewNode(key);
    TRACE(INSERT, key, Nil, 0);
    return;
  }
  Node *p = *T;
  TRACE(BUILD, p->key, key, 0);
  if (key < p->key)
    BST_Insert(&p->left, key);
  else if (key > p->key)
    BST_Insert(&p->right, key);
  else {
    TRACE(DUP, p->key, key, 0);
    return;  // 关键字已存在
  }
}
// @end

// @core avl
int Height(Node *p) {
  return p ? p->height : 0;
}

void Update(Node *p) {
  int l = Height(p->left), r = Height(p->right);
  p->height = 1 + (l > r ? l : r);
}

void RotateLeft(Node **T) {
  Node *p = *T, *q = p->right;
  p->right = q->left;
  q->left = p;
  Update(p);
  Update(q);
  *T = q;
  TRACE(LEFT, p->key, q->key, 0);
}

void RotateRight(Node **T) {
  Node *p = *T, *q = p->left;
  p->left = q->right;
  q->right = p;
  Update(p);
  Update(q);
  *T = q;
  TRACE(RIGHT, p->key, q->key, 0);
}

void AVL_Insert(Node **T, int key) {
  if (!*T) {
    *T = NewNode(key);
    TRACE(INSERT, key, Nil, 0);
    return;
  }
  Node *p = *T;
  TRACE(BUILD, p->key, key, 0);
  if (key < p->key)
    AVL_Insert(&p->left, key);
  else if (key > p->key)
    AVL_Insert(&p->right, key);
  else {
    TRACE(DUP, p->key, key, 0);
    return;
  }

  Update(p);
  int bf = Height(p->left) - Height(p->right);
  TRACE(BALANCE, p->key, bf > 1 ? p->left->key : bf < -1 ? p->right->key : Nil, bf);
  if (bf > 1) {
    if (key > p->left->key)
      RotateLeft(&p->left);   // LR
    RotateRight(T);           // LL 或 LR
  } else if (bf < -1) {
    if (key < p->right->key)
      RotateRight(&p->right); // RL
    RotateLeft(T);            // RR 或 RL
  }
}
// @end

// @core decision
void BuildDecision(int low, int high, int parent,
                   int parentOf[], int gapOf[]) {
  if (low > high) {
    gapOf[high] = parent;  // 第 high 个间隙
    TRACE(GAP, low, high, parent);
    return;
  }
  int mid = low + (high - low) / 2;
  parentOf[mid] = parent;
  TRACE(SPLIT, low, high, parent);
  BuildDecision(low, mid - 1, mid, parentOf, gapOf);
  BuildDecision(mid + 1, high, mid, parentOf, gapOf);
}
// @end

// @core restore
void Restore(Node **T) {
  Node *p = *T;
  Update(p);
  int bf = Height(p->left) - Height(p->right);
  TRACE(RECHECK, p->key, bf > 1 ? p->left->key : bf < -1 ? p->right->key : Nil, bf);
  if (bf > 1) {
    Node *q = p->left;
    if (Height(q->left) < Height(q->right))
      RotateLeft(&p->left);   // LR
    RotateRight(T);
  } else if (bf < -1) {
    Node *q = p->right;
    if (Height(q->right) < Height(q->left))
      RotateRight(&p->right); // RL
    RotateLeft(T);
  }
}
// @end

// @core erase
void DeleteMin(Node **T, Node *target, int avl) {
  Node *p = *T;
  TRACE(NEXTKEY, p->key, target->key, 0);
  if (p->left) {
    DeleteMin(&p->left, target, avl);
    if (avl) Restore(T);
  } else {
    TRACE(SUCCESSOR, p->key, target->key, 0);
    target->key = p->key;
    *T = p->right;
    TRACE(REPLACE, p->key, p->right ? p->right->key : Nil, 0);
  }
}

int Delete(Node **T, int key, int avl) {
  Node *p = *T;
  if (!p) {
    TRACE(NOTFOUND, Nil, key, 0);
    return 0;
  }
  TRACE(LOCATE, p->key, key, 0);
  if (key < p->key) {
    if (!Delete(&p->left, key, avl)) return 0;
  } else if (key > p->key) {
    if (!Delete(&p->right, key, avl)) return 0;
  } else if (p->left && p->right) {
    TRACE(TWO, p->key, p->right->key, 0);
    DeleteMin(&p->right, p, avl);
  } else {
    TRACE(CHILD, p->key, p->left ? p->left->key : p->right ? p->right->key : Nil, 0);
    *T = p->left ? p->left : p->right;
    TRACE(UNLINK, p->key, *T ? (*T)->key : Nil, 0);
    return 1;
  }
  if (avl) Restore(T);
  return 1;
}
// @end

// @core lookup
Node *BST_Search(Node *T, int key) {
  while (T) {
    TRACE(VISIT, T->key, key, 0);
    if (key == T->key) {
      TRACE(MATCH, T->key, key, 0);
      return T;
    }
    if (key < T->key)
      T = T->left;
    else
      T = T->right;
  }
  TRACE(ABSENT, Nil, key, 0);
  return NULL;
}
// @end

// 下列代码用于建索引、输入整理和演示。查找本身不会更动有效数据。
static int data[Limit + 1];
static Index blocks[Limit];
static int makeIndex(int n, int size) {
  int m = 0, previous = Nil;
  for (int i = 1; i <= n; i += size) {
    Index *b = &blocks[m++];
    b->first = i;
    b->last = i + size - 1 < n ? i + size - 1 : n;
    b->maxKey = data[i];
    for (int k = i; k <= b->last; ++k) {
      if (data[k] < previous) return -1;
      if (data[k] > b->maxKey) b->maxKey = data[k];
    }
    previous = b->maxKey;
  }
  return m;
}

void arrange(int n, int size) {
  // 用于显式整理或随机样例。按值分组，块内恢复输入次序。
  int pos[Limit + 1];
  for (int i = 1; i <= n; ++i) {
    int v = data[i], j = i;
    while (j > 1 && data[j - 1] > v) {
      data[j] = data[j - 1];
      pos[j] = pos[j - 1];
      --j;
    }
    data[j] = v;
    pos[j] = i;
  }
  for (int i = 1; i <= n; ++i) {
    int first = i - (i - 1) % size;
    int v = data[i], id = pos[i], j = i;
    while (j > first && pos[j - 1] > id) {
      data[j] = data[j - 1];
      pos[j] = pos[j - 1];
      --j;
    }
    data[j] = v;
    pos[j] = id;
  }
}

// 第 i 行保存第 i 个不同关键字、命中长度及其左侧间隙的失败长度。
// 最后一行只保存最大关键字右侧的间隙。空指针不计比较。
typedef struct { int key, hit, miss; } Sample;
static Sample stats[Limit + 1];
static int distinct;
static void treeStats(Node *p, int depth) {
  if (!p) {
    stats[distinct].miss = depth;
    return;
  }
  treeStats(p->left, depth + 1);
  stats[distinct].key = p->key;
  stats[distinct++].hit = depth + 1;
  treeStats(p->right, depth + 1);
}

// 二倍刻度。偶数表示命中，奇数表示开区间，即使相邻整数之间没有整数。
static int lengthOf(int mode, int n, int m, int query) {
  int len = 0;
  if (mode == 0) {
    int i = n;
    while (i && 2 * data[i] != query) --i;
    return n - i + 1;
  }
  if (mode == 1) {
    for (int j = 0; j < m; ++j) {
      ++len;
      if (2 * blocks[j].maxKey < query) continue;
      for (int i = blocks[j].first; i <= blocks[j].last; ++i) {
        ++len;
        if (2 * data[i] == query) break;
      }
      break;
    }
    return len;
  }
  int lo = 1, hi = n;
  while (lo <= hi) {
    int mid = lo + (hi - lo) / 2;
    ++len;
    if (2 * data[mid] == query) break;
    if (2 * data[mid] > query) hi = mid - 1;
    else lo = mid + 1;
  }
  return len;
}

static void tableStats(int mode, int n, int m) {
  distinct = 0;
  for (int i = 1; i <= n; ++i) {
    int j = 0;
    while (j < distinct && stats[j].key < data[i]) ++j;
    if (j < distinct && stats[j].key == data[i]) continue;
    for (int k = distinct; k > j; --k) stats[k].key = stats[k - 1].key;
    stats[j].key = data[i];
    ++distinct;
  }
  for (int j = 0; j < distinct; ++j) {
    stats[j].hit = lengthOf(mode, n, m, 2 * stats[j].key);
    stats[j].miss = lengthOf(mode, n, m, 2 * stats[j].key - 1);
  }
  stats[distinct].miss = lengthOf(mode, n, m, 2 * stats[distinct - 1].key + 1);
}

#ifdef __wasm__
static Node *root;
static int removals[Limit];
int *deletions(void) { return removals; }
Sample *samples(void) { return stats; }
int sampleCount(void) { return distinct; }
static int rows[(2 * Limit + 1) * 4], count, turn;
extern void report(int line, int x, int y, int z, int turn, int *rows, int count);
static int snapshot(Node *p, int parent, int depth) {
  int *r = rows + count;
  count += 4;
  r[0] = p ? p->key : Nil;
  r[1] = parent;
  r[2] = 0;
  r[3] = depth;
  if (!p) return 0;
  int l = snapshot(p->left, p->key, depth + 1);
  int h = snapshot(p->right, p->key, depth + 1);
  r[2] = l - h;
  return 1 + (l > h ? l : h);
}

static void trace(int line, int x, int y, int z) {
  count = 0;
  if (used) {
    snapshot(root, Nil, 0);
    distinct = 0;
    treeStats(root, 0);
  }
  report(line, x, y, z, turn, rows, count);
}

int *values(void) { return data + 1; }
Index *indexTable(void) { return blocks; }

int run(int mode, int n, int key, int size, int ndel) {
  root = NULL;
  used = turn = 0;
  if (mode == 0) tableStats(mode, n, 0);
  if (mode == 0) return Search_Seq(data, n, key);
  if (mode == 1) {
    int m = makeIndex(n, size);
    if (m < 0) return -1;
    tableStats(mode, n, m);
    return Search_Block(data, blocks, m, key);
  }
  if (mode == 2) {
    for (int i = 2; i <= n; ++i)
      if (data[i] < data[i - 1]) return -1;
    tableStats(mode, n, 0);
    int parentOf[Limit + 1], gapOf[Limit + 1];
    BuildDecision(1, n, 0, parentOf, gapOf);
    return Binary_Search(data, n, key);
  }
  for (turn = 1; turn <= n; ++turn) {
    if (mode == 3) BST_Insert(&root, data[turn]);
    else AVL_Insert(&root, data[turn]);
  }
  for (int i = 0; i < ndel; ++i) {
    turn = -1 - i;
    Delete(&root, removals[i], mode == 4);
  }
  turn = 0;
  return BST_Search(root, key) != NULL;
}
#else
#include <assert.h>
#include <stdio.h>

static int verify(Node *p, int low, int high, int avl) {
  if (!p) return 0;
  assert(low < p->key && p->key < high);
  int l = verify(p->left, low, p->key, avl);
  int r = verify(p->right, p->key, high, avl);
  int height = 1 + (l > r ? l : r);
  if (avl) {
    assert(l - r >= -1 && l - r <= 1);
    assert(p->height == height);
  }
  return height;
}

int main(void) {
  unsigned seed = 42;
  for (int t = 0; t < 1024; ++t) {
    int n = 1 + t % Limit;
    for (int i = 1; i <= n; ++i) {
      seed = seed * 1664525u + 1013904223u;
      data[i] = t < Limit ? i : (int)(seed >> 16) % 35 - 17;
    }
    for (int avl = 0; avl <= 1; ++avl) {
      Node *root = NULL;
      used = 0;
      for (int i = 1; i <= n; ++i) {
        if (avl) AVL_Insert(&root, data[i]);
        else BST_Insert(&root, data[i]);
        verify(root, Nil, -Nil, avl);
      }
      for (int k = -18; k <= 32; ++k) {
        int last = 0;
        for (int i = 1; i <= n; ++i)
          if (data[i] == k) last = i;
        assert(Search_Seq(data, n, k) == last);
        Node *p = BST_Search(root, k);
        assert(last ? p && p->key == k : !p);
      }
      for (int i = 1; i <= n; ++i) {
        distinct = 0;
        treeStats(root, 0);
        int before = distinct;
        int exists = BST_Search(root, data[i]) != NULL;
        assert(Delete(&root, data[i], avl) == exists);
        verify(root, Nil, -Nil, avl);
        distinct = 0;
        treeStats(root, 0);
        assert(distinct == before - exists && !BST_Search(root, data[i]));
        for (int k = 0; k < distinct; ++k) {
          assert(!k || stats[k - 1].key < stats[k].key);
          Node *q = root;
          int d = 0;
          while (q && q->key != stats[k].key) {
            ++d;
            q = stats[k].key < q->key ? q->left : q->right;
          }
          assert(q && stats[k].hit == d + 1);
        }
      }
      assert(!root && stats[0].miss == 0);
    }
    int parents[Limit+1], gaps[Limit+1];
    BuildDecision(1, n, 0, parents, gaps);
    for (int j = 0; j <= n; ++j) {
      int p = gaps[j], count = 0;
      while (p) {
        assert(p >= 1 && p <= n && ++count <= n);
        p = parents[p];
      }
      assert(count > 0);
    }
    tableStats(0, n, 0);
    assert(stats[0].miss == n+1);
    for (int j = 0; j < distinct; ++j)
      assert(stats[j].hit == n - Search_Seq(data, n, stats[j].key) + 1);
    int size = 1 + t % 9;
    arrange(n, size);
    int m = makeIndex(n, size);
    assert(m > 0);
    tableStats(1, n, m);
    assert(stats[distinct].miss == m);
    for (int j = 0; j < distinct; ++j) {
      int i = Search_Block(data, blocks, m, stats[j].key);
      assert(i && stats[j].hit == (i - 1) / size + 2 + (i - 1) % size);
    }
    for (int k = -18; k <= 32; ++k) {
      int i = Search_Block(data, blocks, m, k);
      assert(i ? data[i] == k : Search_Seq(data, n, k) == 0);
    }
    arrange(n, 1);
    tableStats(2, n, 0);
    if (distinct == n) {
      for (int j = 0; j <= n; ++j) {
        int d = 0;
        for (int p = gaps[j]; p; p = parents[p]) ++d;
        assert(stats[j].miss == d);
      }
    }
    for (int k = -18; k <= 32; ++k) {
      int i = Binary_Search(data, n, k);
      assert(i ? data[i] == k : Search_Seq(data, n, k) == 0);
    }
  }
  data[1] = 1; data[2] = 2; data[3] = 3;
  assert(makeIndex(3, 2) == 2);
  tableStats(1, 3, 2);
  assert(stats[0].hit == 2 && stats[1].hit == 3 && stats[2].hit == 3);
  assert(stats[0].miss == 3 && stats[1].miss == 3 && stats[2].miss == 3 && stats[3].miss == 2);
  puts("OK: deletion, decision tree and ASL");
  puts("OK: sequential, indexed, binary, BST and AVL on 1024 sequences");
  return 0;
}
#endif

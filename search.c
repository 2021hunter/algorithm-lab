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

#ifdef __wasm__
static Node *root;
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
  if (root) snapshot(root, Nil, 0);
  report(line, x, y, z, turn, rows, count);
}

int *values(void) { return data + 1; }
Index *indexTable(void) { return blocks; }

int run(int mode, int n, int key, int size) {
  root = NULL;
  used = turn = 0;
  if (mode == 0) return Search_Seq(data, n, key);
  if (mode == 1) {
    int m = makeIndex(n, size);
    if (m < 0) return -1;
    return Search_Block(data, blocks, m, key);
  }
  if (mode == 2) {
    for (int i = 2; i <= n; ++i)
      if (data[i] < data[i - 1]) return -1;
    return Binary_Search(data, n, key);
  }
  for (turn = 1; turn <= n; ++turn) {
    if (mode == 3) BST_Insert(&root, data[turn]);
    else AVL_Insert(&root, data[turn]);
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
    }
    int size = 1 + t % 9;
    arrange(n, size);
    int m = makeIndex(n, size);
    assert(m > 0);
    for (int k = -18; k <= 32; ++k) {
      int i = Search_Block(data, blocks, m, k);
      assert(i ? data[i] == k : Search_Seq(data, n, k) == 0);
    }
    arrange(n, 1);
    for (int k = -18; k <= 32; ++k) {
      int i = Binary_Search(data, n, k);
      assert(i ? data[i] == k : Search_Seq(data, n, k) == 0);
    }
  }
  puts("OK: sequential, indexed, binary, BST and AVL on 1024 sequences");
  return 0;
}
#endif

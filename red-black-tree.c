/* 红黑树，0 为左，1 为右。所有空孩子指向同一个黑色 NIL。 */
#include <stddef.h>
#define LIMIT 62
#define EMPTY (-10000)
enum { BLACK, RED };
typedef struct Node {
  int key, color;
  struct Node *parent, *child[2];
} Node;
static Node sentinel, *const NIL = &sentinel;
static Node *root, pool[LIMIT];
static int used;

#ifdef __wasm__
static void snapshot(int line, Node *a, Node *b, Node *c, Node *d);
#define TRACE(event,a,b,c,d) snapshot(__LINE__,a,b,c,d)
#else
#include <assert.h>
#include <stdio.h>
#define TRACE(event,a,b,c,d) ((void)0)
#endif

// @core rotate
void Rotate(Node *x, int dir) {
  Node *y = x->child[!dir];
  x->child[!dir] = y->child[dir];
  if (y->child[dir] != NIL)
    y->child[dir]->parent = x;
  y->parent = x->parent;
  if (x == root) root = y;
  else {
    Node *p = x->parent;
    p->child[x == p->child[1]] = y;
  }
  y->child[dir] = x;
  x->parent = y;
}
// @end

// @core insert
void Insert(int key) {
  Node *p = NIL, *x = root;
  while (x != NIL) {
    p = x;
    TRACE(compare,x,NIL,NIL,NIL);
    if (key == x->key) {
      TRACE(duplicate,x,NIL,NIL,NIL);
      return;
    }
    x = x->child[key > x->key];
  }
  x = &pool[used++];
  *x = (Node){key, RED, p, {NIL, NIL}};
  if (p == NIL) {
    root = x;
    TRACE(insert,x,p,NIL,NIL);
  } else {
    p->child[key > p->key] = x;
    TRACE(insert,x,p,NIL,NIL);
  }
  while (x->parent->color == RED) {
    p = x->parent;
    Node *g = p->parent;
    int d = (p == g->child[1]);
    Node *u = g->child[!d];
    TRACE(conflict,x,p,u,g);
    if (u->color == RED) {
      p->color = u->color = BLACK;
      g->color = RED;
      TRACE(uncleRed,x,p,u,g);
      x = g;
    } else {
      if (x == p->child[!d]) {
        Rotate(p, d);
        TRACE(bend,p,x,u,g);
        x = p;
        p = x->parent;
      }
      p->color = BLACK;
      g->color = RED;
      TRACE(line,x,p,u,g);
      Rotate(g, !d);
      TRACE(straight,g,p,u,x);
    }
  }
  if (root->color == RED) {
    root->color = BLACK;
    TRACE(rootBlack,root,NIL,NIL,NIL);
  }
  TRACE(insertDone,root,NIL,NIL,NIL);
}
// @end

// @core find
Node *Find(int key) {
  Node *x = root;
  TRACE(locate,x,NIL,NIL,NIL);
  while (x != NIL) {
    TRACE(compare,x,NIL,NIL,NIL);
    if (key == x->key) {
      TRACE(found,x,NIL,NIL,NIL);
      return x;
    }
    x = x->child[key > x->key];
  }
  TRACE(miss,NIL,NIL,NIL,NIL);
  return NIL;
}
// @end

// @core fix
void FixDelete(Node *x) {
  while (x != root && x->color == BLACK) {
    Node *p = x->parent;
    int d = (x == p->child[1]);
    Node *w = p->child[!d];
    TRACE(deficit,x,p,w,NIL);
    if (w->color == RED) {
      w->color = BLACK;
      p->color = RED;
      TRACE(redSibling,x,p,w,NIL);
      Rotate(p, d);
      TRACE(turnSibling,p,w,x,NIL);
      w = p->child[!d];
    }
    if (w->child[0]->color == BLACK &&
        w->child[1]->color == BLACK) {
      w->color = RED;
      TRACE(pushBlack,x,p,w,NIL);
      x = p;
    } else {
      if (w->child[!d]->color == BLACK) {
        Node *near = w->child[d];
        near->color = BLACK;
        w->color = RED;
        TRACE(nearRed,x,p,w,near);
        Rotate(w, !d);
        TRACE(turnNear,w,near,x,p);
        w = p->child[!d];
      }
      w->color = p->color;
      p->color = BLACK;
      w->child[!d]->color = BLACK;
      TRACE(farRed,x,p,w,w->child[!d]);
      Rotate(p, d);
      TRACE(turnFar,p,w,x,NIL);
      x = root;
    }
  }
  if (x->color == RED) {
    x->color = BLACK;
    TRACE(absorb,x,NIL,NIL,NIL);
  }
}
// @end

// @core delete
void Delete(int key) {
  Node *z = Find(key);
  if (z == NIL) return;
  Node *y = z;
  if (z->child[0] != NIL && z->child[1] != NIL) {
    y = z->child[1];
    TRACE(right,y,z,NIL,NIL);
    while (y->child[0] != NIL) {
      y = y->child[0];
      TRACE(minimum,y,z,NIL,NIL);
    }
    TRACE(successor,y,z,NIL,NIL);
  }
  Node *x = y->child[y->child[0] == NIL];
  Node *p = y->parent;
  x->parent = p;
  if (y != z) z->key = y->key;
  if (y == root) {
    root = x;
    TRACE(remove,x,p,y,NIL);
  } else {
    p->child[y == p->child[1]] = x;
    TRACE(remove,x,p,y,NIL);
  }
  if (y->color == BLACK)
    FixDelete(x);
  TRACE(deleteDone,root,NIL,NIL,NIL);
}
// @end

/* 校验双亲关系、搜索顺序、红红冲突和各路径黑高，按中序输出布局。 */
static int frame[2 * LIMIT + 1][4], count;
static int inspect(Node *x, Node *parent, int depth, int low, int high) {
  if (x == NIL) {
    int *row = frame[count++];
    row[0] = EMPTY;
    row[1] = parent->key;
    row[2] = BLACK;
    row[3] = depth;
    return 1;
  }
  int l = inspect(x->child[0], x, depth+1, low, x->key);
  int *row = frame[count++];
  row[0] = x->key;
  row[1] = parent->key;
  row[2] = x->color;
  row[3] = depth;
  int r = inspect(x->child[1], x, depth+1, x->key, high);
  if (x->parent != parent || x->key <= low || x->key >= high ||
      (x->color == RED && parent->color == RED) || l < 0 || l != r)
    return -1;
  return l + (x->color == BLACK);
}

static int height(void) {
  count = 0;
  int h = inspect(root, NIL, 0, EMPTY, -EMPTY);
  return h < 0 || root->color != BLACK || NIL->color != BLACK ? -1 : h - 1;
}

void reset(void) {
  root = NIL;
  *NIL = (Node){EMPTY, BLACK, NIL, {NIL, NIL}};
  used = 0;
}

int run(int op, int key) {
  if (key <= EMPTY || key >= -EMPTY || op < 0 || op > 2) return -2;
  if (op == 0) {
    if (used >= LIMIT) return -2;
    Insert(key);
  } else if (op == 1) Delete(key);
  else Find(key);
  return height();
}

#ifdef __wasm__
extern void report(int line, int a, int b, int c, int d, int color,
                   int bh, int n, int rows[][4]);
static void snapshot(int line, Node *a, Node *b, Node *c, Node *d) {
  int bh = height();
  report(line, a->key, b->key, c->key, d->key, c->color, bh, count, frame);
}
#else
static unsigned seed = 19;
static unsigned sample(void) {
  seed = seed * 1664525u + 1013904223u;
  return seed;
}
int main(void) {
  int demo[] = {41,38,31,12,19,8};
  reset();
  for (int i = 0; i < 6; i++) assert(run(0, demo[i]) >= 0);
  assert(root->key == 38 && height() == 2);
  for (int i = 5; i >= 0; i--) assert(run(1, demo[i]) >= 0);
  assert(root == NIL && height() == 0);
  for (int trial = 0; trial < 1000; trial++) {
    reset();
    int values[LIMIT];
    for (int i = 0; i < LIMIT; i++) {
      int j = (int)(sample() % (i+1));
      if (j != i) values[i] = values[j];
      values[j] = i - 31;
    }
    for (int i = 0; i < LIMIT; i++) {
      assert(run(0, values[i]) >= 0 && count == 2*i+3);
      assert(Find(values[i]) != NIL);
    }
    for (int i = LIMIT; i; i--) {
      int j = (int)(sample() % i);
      int key = values[j];
      values[j] = values[i-1];
      assert(run(1, key) >= 0 && count == 2*i-1);
      assert(Find(key) == NIL);
    }
  }
  reset();
  assert(run(1, 0) == 0 && run(2, 0) == 0);
  assert(run(0, -9999) == 1 && run(0, -9999) == 1 && count == 3);
  assert(run(0, 9999) == 1 && run(0, 10000) == -2);
  puts("OK: red-black tree insert, delete, find and black heights");
  return 0;
}
#endif

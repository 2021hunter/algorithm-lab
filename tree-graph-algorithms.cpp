// 树与图的 C++17 参考实现。页面只展示标有 @core 的函数。
#include <array>
#include <cassert>
#include <iostream>
#include <queue>
#include <string>
#include <string_view>

namespace graph {
constexpr int MaxV = 12;
struct MGraph {
  int vexnum;
  int edge[MaxV][MaxV]{};
};
bool visited[MaxV];
int parent[MaxV], depth[MaxV];
std::string order;
void visit(int v) { order += static_cast<char>('A' + v); }

// @core bfs
void BFS(const MGraph& G, int v) {
  std::queue<int> Q;

  parent[v] = -1;
  depth[v] = 0;
  visited[v] = true;
  visit(v);
  Q.push(v);
  while (!Q.empty()) {
    v = Q.front(); Q.pop();
    for (int w = 0; w < G.vexnum; ++w) {
      if (!G.edge[v][w]) continue;
      if (visited[w]) {
        continue;  // 已访问，不重复入队
      }
      visited[w] = true;
      visit(w);
      depth[w] = depth[v] + 1;
      parent[w] = v;  // 首次发现，记录树边
      Q.push(w);
    }
  }
}

void BFSTraverse(const MGraph& G, int start) {
  for (int v = 0; v < G.vexnum; ++v)
    visited[v] = false;
  BFS(G, start);
  for (int v = 0; v < G.vexnum; ++v)
    if (!visited[v]) BFS(G, v);
}
// @end

// @core dfs
void DFS(const MGraph& G, int v, int p) {
  depth[v] = p < 0 ? 0 : depth[p] + 1;
  visited[v] = true;
  visit(v);
  parent[v] = p;  // 根的双亲为 -1
  for (int w = 0; w < G.vexnum; ++w) {
    if (!G.edge[v][w]) continue;
    if (visited[w]) {
      continue;  // 已访问，避免沿环重复递归
    }
    DFS(G, w, v);
  }
  return;
}

void DFSTraverse(const MGraph& G, int start) {
  for (int v = 0; v < G.vexnum; ++v)
    visited[v] = false;
  DFS(G, start, -1);
  for (int v = 0; v < G.vexnum; ++v)
    if (!visited[v]) DFS(G, v, -1);
}
// @end

}  // namespace graph

namespace binary {
struct Node {
  char data;
  Node *lchild = nullptr, *rchild = nullptr;
};
using BiTree = Node*;
std::string order;
void visit(BiTree t) { order += t->data; }
std::array<Node, 128> pool{};
int used = 0;
BiTree NewNode(char value) {
  auto &node = pool.at(used++);
  node = Node{value};
  return &node;
}

// @core pre
void PreOrder(BiTree T) {
  if (T != nullptr) {
    visit(T);              /* 访问根结点 */
    PreOrder(T->lchild);   /* 递归遍历左子树 */
    PreOrder(T->rchild);   /* 递归遍历右子树 */
  }
}
// @end

// @core in
void InOrder(BiTree T) {
  if (T != nullptr) {
    InOrder(T->lchild);    /* 递归遍历左子树 */
    visit(T);              /* 访问根结点 */
    InOrder(T->rchild);    /* 递归遍历右子树 */
  }
}
// @end

// @core post
void PostOrder(BiTree T) {
  if (T != nullptr) {
    PostOrder(T->lchild);  /* 递归遍历左子树 */
    PostOrder(T->rchild);  /* 递归遍历右子树 */
    visit(T);              /* 访问根结点 */
  }
}
// @end

// @core level
void LevelOrder(BiTree T) {
  std::queue<BiTree> Q;
  if (T == nullptr) return;
  Q.push(T);                /* 根结点入队 */
  while (!Q.empty()) {
    auto p = Q.front(); Q.pop();
    visit(p);               /* 访问出队结点 */
    if (p->lchild != nullptr)
      Q.push(p->lchild);
    if (p->rchild != nullptr)
      Q.push(p->rchild);
  }
}
// @end

namespace pre {
// @core build_pre
BiTree Build(std::string_view P, std::string_view I) {
  if (I.empty() || I.size() != P.size()) return nullptr;
  char root = P.front();
  // 中序序列中根的位置等于左子树的结点数。
  const auto k = I.find(root);
  if (k == std::string_view::npos) return nullptr;
  auto T = NewNode(root);
  T->lchild = Build(P.substr(1, k), I.substr(0, k));
  T->rchild = Build(P.substr(k + 1), I.substr(k + 1));
  return T;
}
// @end

}  // namespace pre

namespace post {
// @core build_post
BiTree Build(std::string_view S, std::string_view I) {
  if (I.empty() || I.size() != S.size()) return nullptr;
  char root = S.back();
  const auto n = I.size();
  const auto k = I.find(root);
  if (k == std::string_view::npos) return nullptr;
  auto T = NewNode(root);
  T->lchild = Build(S.substr(0, k), I.substr(0, k));
  T->rchild = Build(S.substr(k, n - k - 1), I.substr(k + 1));
  return T;
}
// @end

}  // namespace post

}  // namespace binary

namespace storage {
constexpr int MaxSize = 62;
using ElemType = char;
typedef struct {
  ElemType data;
  int parent;
} PTNode;
typedef struct {
  PTNode nodes[MaxSize];
  int n;
} PTree;

// @core parent
void AppendParent(PTree& T, ElemType x, int p) {
  int i = T.n++;
  T.nodes[i].data = x;
  T.nodes[i].parent = p;
}
// @end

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
void AppendChild(CTree& T, ElemType x, int p) {
  int i = T.n++;
  T.nodes[i] = CTBox{x, nullptr};
  if (p == -1) return;
  auto *q = &T.links[i - 1];
  *q = CTNode{i, nullptr};
  CTNode *last = T.nodes[p].firstchild;
  if (last == nullptr) {
    T.nodes[p].firstchild = q;
  } else {
    while (last->next) last = last->next;
    last->next = q;
  }
}
// @end

typedef struct CSNode {
  ElemType data;
  struct CSNode *firstchild, *nextsibling;
} CSNode, *CSTree;

// @core sibling
void AppendSibling(CSNode nodes[], int i, ElemType x, int p) {
  auto *q = &nodes[i];
  *q = CSNode{x, nullptr, nullptr};
  if (p == -1) return;
  CSTree last = nodes[p].firstchild;
  if (last == nullptr) {
    nodes[p].firstchild = q;
  } else {
    while (last->nextsibling)
      last = last->nextsibling;
    last->nextsibling = q;
  }
}
// @end

}  // namespace storage

namespace rb {
enum { BLACK, RED };
struct Node {
  int key, color;
  Node *parent, *child[2];
};
Node sentinel{0, BLACK, &sentinel, {&sentinel, &sentinel}};
Node *const NIL = &sentinel;
Node *root = NIL;
std::array<Node, 62> pool{};
int used = 0;

// @core rb_rotate
void Rotate(Node *x, bool dir) {
  auto *y = x->child[!dir];
  x->child[!dir] = y->child[dir];
  if (y->child[dir] != NIL)
    y->child[dir]->parent = x;
  y->parent = x->parent;
  if (x == root) root = y;
  else {
    auto *p = x->parent;
    p->child[x == p->child[1]] = y;
  }
  y->child[dir] = x;
  x->parent = y;
}
// @end

// @core rb_insert
void Insert(int key) {
  auto *p = NIL, *x = root;
  while (x != NIL) {
    p = x;
    if (key == x->key) {
      return;
    }
    x = x->child[key > x->key];
  }
  x = &pool.at(used++);
  *x = Node{key, RED, p, {NIL, NIL}};
  if (p == NIL) {
    root = x;
  } else {
    p->child[key > p->key] = x;
  }
  while (x->parent->color == RED) {
    p = x->parent;
    auto *g = p->parent;
    bool d = (p == g->child[1]);
    auto *u = g->child[!d];
    if (u->color == RED) {
      p->color = u->color = BLACK;
      g->color = RED;
      x = g;
    } else {
      if (x == p->child[!d]) {
        Rotate(p, d);
        x = p;
        p = x->parent;
      }
      p->color = BLACK;
      g->color = RED;
      Rotate(g, !d);
    }
  }
  if (root->color == RED) {
    root->color = BLACK;
  }
}
// @end

// @core rb_find
Node *Find(int key) {
  auto *x = root;
  while (x != NIL) {
    if (key == x->key) {
      return x;
    }
    x = x->child[key > x->key];
  }
  return NIL;
}
// @end

// @core rb_fix
void FixDelete(Node *x) {
  while (x != root && x->color == BLACK) {
    auto *p = x->parent;
    bool d = (x == p->child[1]);
    auto *w = p->child[!d];
    if (w->color == RED) {
      w->color = BLACK;
      p->color = RED;
      Rotate(p, d);
      w = p->child[!d];
    }
    if (w->child[0]->color == BLACK &&
        w->child[1]->color == BLACK) {
      w->color = RED;
      x = p;
    } else {
      if (w->child[!d]->color == BLACK) {
        auto *near = w->child[d];
        near->color = BLACK;
        w->color = RED;
        Rotate(w, !d);
        w = p->child[!d];
      }
      w->color = p->color;
      p->color = BLACK;
      w->child[!d]->color = BLACK;
      Rotate(p, d);
      x = root;
    }
  }
  if (x->color == RED) {
    x->color = BLACK;
  }
}
// @end

// @core rb_delete
void Delete(int key) {
  auto *z = Find(key);
  if (z == NIL) return;
  auto *y = z;
  if (z->child[0] != NIL && z->child[1] != NIL) {
    y = z->child[1];
    while (y->child[0] != NIL) {
      y = y->child[0];
    }
  }
  auto *x = y->child[y->child[0] == NIL];
  auto *p = y->parent;
  x->parent = p;
  if (y != z) z->key = y->key;
  if (y == root) {
    root = x;
  } else {
    p->child[y == p->child[1]] = x;
  }
  if (y->color == BLACK)
    FixDelete(x);
}
// @end

}  // namespace rb

// 示例和回归检查。页面不会把测试、类型定义或 main 放进代码栏。
static void checkGraph() {
  using namespace graph;
  MGraph G{8};
  for (std::string_view e : {"AB","AC","BD","BE","CD","CF","DG","DH","EG","FH"}) {
    int a = e[0]-'A', b = e[1]-'A';
    G.edge[a][b] = G.edge[b][a] = 1;
  }
  BFSTraverse(G, 0);
  assert(order == "ABCDEFGH" && parent[4] == 1 && depth[7] == 3);
  order.clear();
  DFSTraverse(G, 0);
  assert(order == "ABDCFHGE" && parent[4] == 6 && depth[4] == 4);
  MGraph directed{4};
  directed.edge[0][1] = directed.edge[1][0] = 1;
  directed.edge[1][2] = directed.edge[3][2] = 1;
  for (auto traverse : {BFSTraverse, DFSTraverse}) {
    order.clear();
    traverse(directed, 2);
    assert(order == "CABD" && parent[0] == -1 && parent[1] == 0);
    assert(parent[2] == -1 && parent[3] == -1);
  }
}

static void checkBinary() {
  using namespace binary;
  auto t = pre::Build("ABDCE", "BDACE");
  PostOrder(t);
  assert(order == "DBECA");
  t = post::Build(order, "BDACE");
  order.clear();
  PreOrder(t);
  assert(order == "ABDCE");
  order.clear();
  InOrder(t);
  assert(order == "BDACE");
  order.clear();
  LevelOrder(t);
  assert(order == "ABCDE");
}

static void checkStorage() {
  using namespace storage;
  PTree pt{};
  CTree ct{};
  CSNode nodes[MaxSize]{};
  int parents[] = {-1,0,0,0,1,1,3};
  for (int i = 0; i < 7; ++i) {
    char x = static_cast<char>('A' + i);
    AppendParent(pt, x, parents[i]);
    AppendChild(ct, x, parents[i]);
    AppendSibling(nodes, i, x, parents[i]);
  }
  assert(pt.nodes[5].parent == 1 && ct.nodes[1].firstchild->next->child == 5);
  assert(nodes[1].firstchild->nextsibling == &nodes[5]);
}

static int blackHeight(rb::Node *node) {
  using namespace rb;
  if (node == NIL) return 1;
  for (auto child : node->child) {
    if (child != NIL) assert(child->parent == node);
    if (node->color == RED) assert(child->color == BLACK);
  }
  int left = blackHeight(node->child[0]);
  assert(left == blackHeight(node->child[1]));
  return left + (node->color == BLACK);
}

static void checkRB() {
  using namespace rb;
  for (int key : {41,38,31,12,19,8}) Insert(key);
  assert(root->key == 38 && blackHeight(root) == 3);
  for (int key : {12,19,41,38,8,31}) {
    assert(Find(key) != NIL);
    Delete(key);
    assert(Find(key) == NIL && root->color == BLACK);
    blackHeight(root);
  }
  assert(root == NIL);
  for (int key : {7,3,18,10,22,8,11,26}) Insert(key);
  for (int key : {3,10,18,22}) {
    Delete(key);
    assert(Find(key) == NIL && root->color == BLACK);
    blackHeight(root);
  }
}

int main() {
  checkGraph();
  checkBinary();
  checkStorage();
  checkRB();
  std::cout << "OK: C++17 graph, binary tree, storage and red-black tree examples\n";
}

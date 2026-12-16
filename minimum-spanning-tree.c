// 带权无向图，顶点从 0 编号。无边用 INF，允许零权和负权。
#include <stdbool.h>
enum { MaxV = 12, MaxE = MaxV * (MaxV - 1) / 2, INF = 1000000 };
typedef struct { int u, v, w; } Edge;
typedef struct { int n, weight[MaxV][MaxV]; } MGraph;

static MGraph G;
static Edge edges[MaxE];
static int count;

void reset(int n) {
  G.n = n;
  count = 0;
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j)
      G.weight[i][j] = INF;
}

void addEdge(int u, int v, int w) {
  G.weight[u][v] = G.weight[v][u] = w;
  edges[count++] = (Edge){u, v, w};
}

// 原地堆排序。相同权值按较小端点、较大端点的顺序打破平局。
static bool Greater(Edge a, Edge b) {
  if (a.w != b.w) return a.w > b.w;
  return a.u != b.u ? a.u > b.u : a.v > b.v;
}

static void Down(Edge e[], int i, int n) {
  Edge x = e[i];
  for (int j = 2 * i + 1; j < n; j = 2 * i + 1) {
    if (j + 1 < n && Greater(e[j + 1], e[j])) ++j;
    if (!Greater(e[j], x)) break;
    e[i] = e[j];
    i = j;
  }
  e[i] = x;
}

static void SortEdges(Edge e[], int m) {
  for (int i = m / 2 - 1; i >= 0; --i) Down(e, i, m);
  for (int i = m - 1; i > 0; --i) {
    Edge t = e[i];
    e[i] = e[0];
    e[0] = t;
    Down(e, 0, i);
  }
}

#ifdef __wasm__
enum { ROOT, PICK, ADD, UPDATE, SORT, CHECK, SKIP, MERGE, END };
extern void report(int event, int line, int u, int v, int w, int total,
                   int a, int b, const Edge *sorted);
#define TRACE(tag,u,v,w,a,b) do { \
  if ((tag) != PICK || (u) >= 0) report(tag, __LINE__, u, v, w, total, a, b, edges); \
} while (0)
#else
#define TRACE(...) ((void)0)
#endif

// @core prim
int Prim(const MGraph *G, int start) {
  int n = G->n, total = 0;
  bool used[MaxV] = {false};
  int low[MaxV], from[MaxV];
  for (int i = 0; i < n; ++i) {
    low[i] = INF;
    from[i] = -1;
  }
  low[start] = 0;
  for (int i = 0; i < n; ++i) {
    int u = -1;
    for (int v = 0; v < n; ++v)
      if (!used[v] && (u == -1 || low[v] < low[u]))
        u = v;
    TRACE(PICK, from[u], u, low[u], 0, 0);
    if (from[u] == -1) {
      low[u] = 0;  // 从此处开始一棵新树
      TRACE(ROOT, -1, u, 0, 0, 0);
    } else {
      total += low[u];
      TRACE(ADD, from[u], u, low[u], 0, 0);
    }
    used[u] = true;
    for (int v = 0; v < n; ++v) {
      int w = G->weight[u][v];
      if (!used[v] && w < low[v]) {
        low[v] = w;
        from[v] = u;
        TRACE(UPDATE, u, v, w, 0, 0);
      }
    }
  }
  TRACE(END, -1, -1, 0, 0, 0);
  return total;
}
// @end

// @core kruskal
int Find(int p[], int x) {
  if (p[x] < 0) return x;
  return p[x] = Find(p, p[x]);
}

int Kruskal(Edge e[], int m, int n) {
  int p[MaxV], total = 0, k = 0;
  for (int i = 0; i < n; ++i) p[i] = -1;
  SortEdges(e, m);  // 按权值从小到大排列
  TRACE(SORT, -1, -1, 0, 0, 0);
  for (int i = 0; i < m && k < n - 1; ++i) {
    Edge t = e[i];
    int a = Find(p, t.u), b = Find(p, t.v);
    TRACE(CHECK, t.u, t.v, t.w, a, b);
    if (a == b) {
      TRACE(SKIP, t.u, t.v, t.w, a, b);
      continue;
    }
    if (p[a] > p[b]) {
      int tmp = a; a = b; b = tmp;
    }
    p[a] += p[b];  // 根存储集合大小的相反数
    p[b] = a;
    total += t.w;
    ++k;
    TRACE(MERGE, t.u, t.v, t.w, a, b);
  }
  TRACE(END, -1, -1, 0, 0, 0);
  return total;
}
// @end

int run(int kruskal, int start) {
  return kruskal ? Kruskal(edges, count, G.n) : Prim(&G, start);
}

#ifndef __wasm__
#include <assert.h>
#include <stdio.h>
int main(void) {
  reset(6);
  addEdge(0, 1, 6); addEdge(0, 2, 1); addEdge(0, 3, 5);
  addEdge(1, 2, 5); addEdge(1, 4, 3); addEdge(2, 3, 3);
  addEdge(2, 4, 6); addEdge(2, 5, 4); addEdge(3, 5, 2); addEdge(4, 5, 6);
  for (int s = 0; s < 6; ++s) assert(run(0, s) == 14);
  assert(run(1, 0) == 14);
  puts("Prim = Kruskal = 14");
}
#endif

// 带权图，顶点 0..n-1。INF 表示不可达，零权边有效。
#include <stdbool.h>
enum { MaxV = 12, INF = 1000000 };
typedef struct { int n, w[MaxV][MaxV]; } MGraph;

#ifdef __wasm__
extern void report(int line, int i, int j, int k, const int *d, const int *path);
#define TRACE(tag,i,j,k) report(__LINE__, i, j, k, (const int *)d, (const int *)path)
#else
#define TRACE(...) ((void)0)
#endif

// @core dijkstra
void Dijkstra(const MGraph *G, int s, int d[], int path[]) {
  int n = G->n;
  bool done[MaxV];
  for (int v = 0; v < n; ++v) {
    done[v] = false;
    d[v] = INF;
    path[v] = -1;
  }
  d[s] = 0;
  TRACE(INIT, s, s, -1);
  for (int i = 0; i < n; ++i) {
    int u = -1;
    for (int v = 0; v < n; ++v)
      if (!done[v] && (u < 0 || d[v] < d[u]))
        u = v;
    if (u < 0 || d[u] == INF) break;
    done[u] = true;
    TRACE(SETTLE, s, u, -1);
    for (int v = 0; v < n; ++v) {
      if (done[v] || G->w[u][v] == INF) continue;
      int alt = d[u] + G->w[u][v];
      TRACE(TEST, s, v, u);
      if (alt < d[v]) {
        d[v] = alt;
        path[v] = u;  // 前驱
        TRACE(RELAX, s, v, u);
      }
    }
  }
  TRACE(END, s, -1, -1);
}
// @end

// @core floyd
bool Floyd(const MGraph *G, int d[][MaxV], int path[][MaxV]) {
  int n = G->n;
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j) {
      d[i][j] = G->w[i][j];
      path[i][j] = d[i][j] == INF ? -1 : j;
    }
  TRACE(INIT, -1, -1, -1);
  for (int k = 0; k < n; ++k) {
    TRACE(ROUND, -1, -1, k);
    for (int i = 0; i < n; ++i) {
      if (i == k || d[i][k] == INF) continue;
      for (int j = 0; j < n; ++j) {
        if (j == k || d[k][j] == INF) continue;
        int alt = d[i][k] + d[k][j];
        TRACE(TEST, i, j, k);
        if (alt < d[i][j]) {
          d[i][j] = alt;
          path[i][j] = path[i][k];  // 下一跳
          TRACE(RELAX, i, j, k);
          if (i == j) {
            TRACE(NEG, i, j, k);
            return false;  // 存在负权环
          }
        }
      }
    }
  }
  TRACE(END, -1, -1, -1);
  return true;
}
// @end

#ifdef __wasm__
static MGraph graph;
static int dist[MaxV][MaxV], route[MaxV][MaxV];

int capacity(void) { return MaxV; }
void reset(int n) {
  graph.n = n;
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j)
      graph.w[i][j] = i == j ? 0 : INF;
}
void addEdge(int u, int v, int w) { graph.w[u][v] = w; }

int run(int floyd, int source) {
  if (floyd) return Floyd(&graph, dist, route);
  Dijkstra(&graph, source, dist[0], route[0]);
  return 1;
}
#else
#include <assert.h>
#include <stdio.h>
int main(void) {
  MGraph g = {4, {{0,4,2,INF},{INF,0,INF,5},{INF,1,0,INF},{INF,INF,INF,0}}};
  int d[MaxV], p[MaxV], a[MaxV][MaxV], next[MaxV][MaxV];
  Dijkstra(&g, 0, d, p);
  assert(d[3] == 8 && p[1] == 2);
  assert(Floyd(&g, a, next) && a[0][3] == 8 && next[0][3] == 2 && a[3][0] == INF);
  g.w[2][1] = -3;
  assert(Floyd(&g, a, next) && a[0][3] == 4);
  g.w[1][2] = 1;
  assert(!Floyd(&g, a, next));
  puts("OK: C shortest paths");
}
#endif

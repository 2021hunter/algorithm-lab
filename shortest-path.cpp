// 输入为邻接矩阵，对角线为 0，无边为 INF。
#include <cassert>
#include <iostream>
#include <vector>
using Array = std::vector<int>;
using Matrix = std::vector<Array>;
constexpr int INF = 1000000;

// @core dijkstra
void Dijkstra(const Matrix& G, int s, Array& d, Array& path) {
  int n = static_cast<int>(G.size());
  std::vector<bool> done(n);
  for (int v = 0; v < n; ++v) {
    done[v] = false;
    d[v] = INF;
    path[v] = -1;
  }
  d[s] = 0;
  for (int i = 0; i < n; ++i) {
    int u = -1;
    for (int v = 0; v < n; ++v)
      if (!done[v] && (u < 0 || d[v] < d[u]))
        u = v;
    if (u < 0 || d[u] == INF) break;
    done[u] = true;
    for (int v = 0; v < n; ++v) {
      if (done[v] || G[u][v] == INF) continue;
      int alt = d[u] + G[u][v];
      if (alt < d[v]) {
        d[v] = alt;
        path[v] = u;  // 前驱
      }
    }
  }
}
// @end

// @core floyd
bool Floyd(const Matrix& G, Matrix& d, Matrix& path) {
  int n = static_cast<int>(G.size());
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j) {
      d[i][j] = G[i][j];
      path[i][j] = d[i][j] == INF ? -1 : j;
    }
  for (int k = 0; k < n; ++k) {
    for (int i = 0; i < n; ++i) {
      if (i == k || d[i][k] == INF) continue;
      for (int j = 0; j < n; ++j) {
        if (j == k || d[k][j] == INF) continue;
        int alt = d[i][k] + d[k][j];
        if (alt < d[i][j]) {
          d[i][j] = alt;
          path[i][j] = path[i][k];  // 下一跳
          if (i == j) {
            return false;  // 存在负权环
          }
        }
      }
    }
  }
  return true;
}
// @end

int main() {
  Matrix g{{0,4,2,INF},{INF,0,INF,5},{INF,1,0,INF},{INF,INF,INF,0}};
  Array d(4), p(4);
  Matrix a(4, Array(4)), next = a;
  Dijkstra(g, 0, d, p);
  assert(d[3] == 8 && p[1] == 2);
  assert(Floyd(g, a, next) && a[0][3] == 8 && next[0][3] == 2 && a[3][0] == INF);
  g[2][1] = -3;
  assert(Floyd(g, a, next) && a[0][3] == 4);
  g[1][2] = 1;
  assert(!Floyd(g, a, next));
  std::cout << "OK: C++ shortest paths\n";
}

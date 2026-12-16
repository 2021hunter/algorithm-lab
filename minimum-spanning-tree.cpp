// 带权无向图的 C++17 示例，顶点从 0 编号。
#include <algorithm>
#include <cassert>
#include <iostream>
#include <tuple>
#include <vector>

constexpr int INF = 1000000;
struct Edge { int u, v, w; };
struct MGraph {
  int n;
  std::vector<std::vector<int>> weight;
};

bool ByWeight(const Edge& a, const Edge& b) {
  return std::tie(a.w, a.u, a.v) < std::tie(b.w, b.u, b.v);
}

// @core prim
int Prim(const MGraph& G, int start) {
  int n = G.n, total = 0;
  std::vector<bool> used(n);
  std::vector<int> low(n), from(n);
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
    if (from[u] == -1) {
      low[u] = 0;  // 从此处开始一棵新树
    } else {
      total += low[u];
    }
    used[u] = true;
    for (int v = 0; v < n; ++v) {
      int w = G.weight[u][v];
      if (!used[v] && w < low[v]) {
        low[v] = w;
        from[v] = u;
      }
    }
  }
  return total;
}
// @end

// @core kruskal
int Find(std::vector<int>& p, int x) {
  if (p[x] < 0) return x;
  return p[x] = Find(p, p[x]);
}

int Kruskal(std::vector<Edge>& e, int n) {
  int total = 0, k = 0;
  std::vector<int> p(n, -1);
  std::sort(e.begin(), e.end(), ByWeight);
  for (std::size_t i = 0; i < e.size() && k < n - 1; ++i) {
    const auto& t = e[i];
    int a = Find(p, t.u), b = Find(p, t.v);
    if (a == b) {
      continue;
    }
    if (p[a] > p[b]) {
      std::swap(a, b);
    }
    p[a] += p[b];  // 根存储集合大小的相反数
    p[b] = a;
    total += t.w;
    ++k;
  }
  return total;
}
// @end

int main() {
  std::vector<Edge> edges{{0,1,6},{0,2,1},{0,3,5},{1,2,5},{1,4,3},
                          {2,3,3},{2,4,6},{2,5,4},{3,5,2},{4,5,6}};
  MGraph G{6, std::vector(6, std::vector<int>(6, INF))};
  for (auto [u,v,w] : edges)
    G.weight[u][v] = G.weight[v][u] = w;
  for (int s = 0; s < G.n; ++s) assert(Prim(G, s) == 14);
  assert(Kruskal(edges, G.n) == 14);
  std::cout << "Prim = Kruskal = 14\n";
}

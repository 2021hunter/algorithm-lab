"""Check shortest paths against an independent bounded-edge dynamic program."""
from itertools import permutations, product
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parents[1]
INF = 1000000


def oracle(matrix):
    """After k passes, paths use at most k edges. An nth improvement implies a cycle."""
    n = len(matrix)
    edges = [(u, v, matrix[u][v]) for u, v in permutations(range(n), 2)
             if matrix[u][v] != INF]
    answer = []
    for source in range(n):
        row = [INF] * n
        row[source] = 0
        for _ in range(n):
            prev = row.copy()
            for u, v, w in edges:
                if prev[u] != INF:
                    row[v] = min(row[v], prev[u] + w)
            if row == prev:
                break
        else:
            return None
        answer.extend(row)
    return answer


def cases():
    for weights in product((INF, -2, 0, 3), repeat=6):
        g = [[0] * 3 for _ in range(3)]
        for (i, j), w in zip(permutations(range(3), 2), weights):
            g[i][j] = w
        yield g
    yield [[0]]
    yield [[0 if i == j else 999 if i == j + 1 else INF for j in range(12)]
           for i in range(12)]


DRIVER = r"""
#include <stdio.h>
int main(void) {
  int n, valid, nonnegative;
  while (scanf("%d%d%d", &n, &valid, &nonnegative) == 3) {
#ifdef __cplusplus
    Array dist(n), prev(n);
    Matrix w(n, Array(n)), d = w, path = w;
    const Matrix& g = w;
#else
    MGraph graph;
    graph.n = n;
    MGraph *g = &graph;
    int (*w)[MaxV] = graph.w;
    int dist[MaxV], prev[MaxV], d[MaxV][MaxV], path[MaxV][MaxV];
#endif
    for (int i = 0; i < n; ++i)
      for (int j = 0; j < n; ++j)
        assert(scanf("%d", &w[i][j]) == 1);
    assert(Floyd(g, d, path) == valid);
    if (!valid) continue;
    for (int i = 0; i < n; ++i) {
      if (nonnegative) Dijkstra(g, i, dist, prev);
      for (int j = 0; j < n; ++j) {
        int expected;
        assert(scanf("%d", &expected) == 1 && d[i][j] == expected);
        if (nonnegative) assert(dist[j] == expected);
        if (expected == INF) {
          assert(path[i][j] == -1 && (!nonnegative || prev[j] == -1));
          continue;
        }
        int sum = 0;
        for (int v = i, hops = 0; v != j; ++hops) {
          int next = path[v][j];
          assert(hops < n && next >= 0 && next < n && w[v][next] != INF);
          sum += w[v][next];
          v = next;
        }
        assert(sum == expected);
        if (!nonnegative) continue;
        sum = 0;
        for (int v = j, hops = 0; v != i; ++hops) {
          int u = prev[v];
          assert(hops < n && u >= 0 && u < n && w[u][v] != INF);
          sum += w[u][v];
          v = u;
        }
        assert(sum == expected);
      }
    }
  }
}
"""


def check_paths(folder):
    cases_in = []
    for g in cases():
        weights = [w for row in g for w in row]
        expected = oracle(g)
        fields = [len(g), int(expected is not None), int(min(weights) >= 0), *weights]
        cases_in.append(" ".join(map(str, fields + (expected or []))))
    exe = str(Path(folder) / "paths")
    for suffix, compiler, standard in [("c", "clang", "c11"), ("cpp", "clang++", "c++17")]:
        file = ROOT / ("shortest-path." + suffix)
        cmd = [compiler, "-std=" + standard, "-Wall", "-Wextra", "-Werror", "-pedantic", "-o", exe]
        subprocess.run(cmd + [str(file)], check=True)
        subprocess.run([exe], check=True, timeout=5)
        driver = Path(folder) / file.name
        header = file.read_text().split("int main(")[0]
        driver.write_text(header + ("#endif\n" if suffix == "c" else "") + DRIVER)
        subprocess.run(cmd + [str(driver)], check=True)
        subprocess.run([exe], input="\n".join(cases_in), text=True, check=True, timeout=10)
        print(f"OK: {standard} distances, negative cycles and path reconstruction on {len(cases_in)} graphs")

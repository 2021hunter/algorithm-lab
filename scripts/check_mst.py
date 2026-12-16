"""Check Prim and Kruskal against exhaustive minimum forest enumeration."""
import itertools
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parents[1]


def oracle(n, edges):
    # Search acyclic subsets in descending order of size. Any maximum-size
    # forest spans every component, including isolated vertices.
    for size in range(min(n - 1, len(edges)), -1, -1):
        totals = []
        for subset in itertools.combinations(edges, size):
            labels = list(range(n))
            for u, v, _ in subset:
                a, b = labels[u], labels[v]
                if a == b:
                    break
                labels = [a if label == b else label for label in labels]
            else:
                totals.append(sum(w for _, _, w in subset))
        if totals:
            return min(totals)


def cases():
    pairs = list(itertools.combinations(range(4), 2))
    for weights in itertools.product((None, -2, 0, 3), repeat=len(pairs)):
        yield 4, [(u, v, w) for (u, v), w in zip(pairs, weights) if w is not None]
    yield 1, []
    yield 12, [(i, i+1, (-1)**i * 999) for i in range(11)]
    yield 12, [(0, 2, 1), (3, 4, -1), (4, 5, 0), (3, 5, 5)]


C_DRIVER = """
int main(void) {
  int n, m, expected, u, v, w;
  while (scanf("%d%d%d", &n, &m, &expected) == 3) {
    reset(n);
    for (int i = 0; i < m; ++i) {
      assert(scanf("%d%d%d", &u, &v, &w) == 3);
      addEdge(u, v, w);
    }
    for (int s = 0; s < n; ++s) assert(run(0, s) == expected);
    assert(run(1, 0) == expected);
    for (int i = 1; i < m; ++i) assert(!Greater(edges[i-1], edges[i]));
  }
}
"""

CPP_DRIVER = """
int main() {
  int n, m, expected;
  while (std::cin >> n >> m >> expected) {
    std::vector<Edge> edges(m);
    MGraph G{n, std::vector(n, std::vector<int>(n, INF))};
    for (auto& [u,v,w] : edges) {
      std::cin >> u >> v >> w;
      G.weight[u][v] = G.weight[v][u] = w;
    }
    for (int s = 0; s < n; ++s) assert(Prim(G, s) == expected);
    assert(Kruskal(edges, n) == expected);
  }
}
"""


def check_forests(folder):
    data = []
    for n, edges in cases():
        data.append(f"{n} {len(edges)} {oracle(n, edges)}\n" +
                    "".join(f"{u} {v} {w}\n" for u, v, w in edges))
    exe = str(Path(folder) / "mst")
    for suffix, cc, std, driver in [("c", "clang", "c11", C_DRIVER),
                                    ("cpp", "clang++", "c++17", CPP_DRIVER)]:
        file = "minimum-spanning-tree." + suffix
        cmd = [cc, "-std=" + std, "-Wall", "-Wextra", "-Werror", "-pedantic", "-o", exe]
        subprocess.run(cmd + [str(ROOT / file)], check=True)
        subprocess.run([exe], check=True, timeout=5)
        sample = (ROOT / file).read_text().split("int main(")[0]
        source = Path(folder) / file
        source.write_text(sample + driver + ("#endif\n" if suffix == "c" else ""))
        subprocess.run(cmd + [str(source)], check=True)
        subprocess.run([exe], input="".join(data), text=True, check=True, timeout=10)
        print(f"OK: {std} Prim (every start) and Kruskal on {len(data)} weighted graphs")

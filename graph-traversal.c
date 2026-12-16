// Directed and undirected graph traversal. Compile natively for tests or with scripts/build_graph.py.
enum { MaxV = 12 };
typedef struct { int vexnum, edge[MaxV][MaxV]; } MGraph;
typedef struct { int data[MaxV], front, rear; } Queue;
static MGraph graph;
static int visited[MaxV], parent[MaxV], depth[MaxV], order[MaxV], count;
static int stack[MaxV], top;
enum { ROOT, TAKE, SCAN, SKIP, DISCOVER, BACK, END, QUEUED };
#ifdef __wasm__
extern void report(int, int, int, int, int *, int *, int *, int, int *, int);
#define TRACE(event,v,w,buf,len) report(event,__LINE__,v,w,parent,depth,order,count,buf,len)
#else
#define TRACE(event,v,w,buf,len) ((void)0)
#endif
static void visit(int v) { order[count++] = v; }
static void InitQueue(Queue *q) { q->front = q->rear = 0; }
static int QueueEmpty(const Queue *q) { return q->front == q->rear; }
static void EnQueue(Queue *q, int v) { q->data[q->rear++] = v; }
static void DeQueue(Queue *q, int *v) { *v = q->data[q->front++]; }
static int NextNeighbor(const MGraph *G, int v, int w) {
  while (++w < G->vexnum)
    if (G->edge[v][w]) return w;
  return -1;
}
static int FirstNeighbor(const MGraph *G, int v) { return NextNeighbor(G, v, -1); }

// @core bfs
void BFS(const MGraph *G, int v) {
  Queue Q;
  InitQueue(&Q);
  parent[v] = -1;
  depth[v] = 0;
  visited[v] = 1;
  visit(v);
  EnQueue(&Q, v);
  TRACE(ROOT, v, -1, Q.data, Q.rear);
  while (!QueueEmpty(&Q)) {
    DeQueue(&Q, &v);
    TRACE(TAKE, v, -1, Q.data + Q.front, Q.rear - Q.front);
    for (int w = FirstNeighbor(G, v); w >= 0;
         w = NextNeighbor(G, v, w)) {
      TRACE(visited[w] ? SKIP : SCAN, v, w, Q.data + Q.front, Q.rear - Q.front);
      if (visited[w]) {
        continue;  // 已访问，不重复入队
      }
      visited[w] = 1;
      visit(w);
      depth[w] = depth[v] + 1;
      parent[w] = v;  // 首次发现，记录树边
      TRACE(DISCOVER, v, w, Q.data + Q.front, Q.rear - Q.front);
      EnQueue(&Q, w);
      TRACE(QUEUED, v, w, Q.data + Q.front, Q.rear - Q.front);
    }
  }
}

void BFSTraverse(const MGraph *G, int start) {
  for (int v = 0; v < G->vexnum; ++v)
    visited[v] = 0;
  BFS(G, start);
  for (int v = 0; v < G->vexnum; ++v)
    if (!visited[v]) BFS(G, v);
  TRACE(END, -1, -1, stack, 0);
}
// @end

// @core dfs
void DFS(const MGraph *G, int v, int p) {
  depth[v] = p < 0 ? 0 : depth[p] + 1;
  visited[v] = 1;
  visit(v);
  stack[top++] = v; // @trace
  parent[v] = p;  // 根的双亲为 -1
  TRACE(p < 0 ? ROOT : DISCOVER, p < 0 ? v : p, p < 0 ? -1 : v, stack, top);
  for (int w = FirstNeighbor(G, v); w >= 0;
       w = NextNeighbor(G, v, w)) {
    TRACE(visited[w] ? SKIP : SCAN, v, w, stack, top);
    if (visited[w]) {
      continue;  // 已访问，避免沿环重复递归
    }
    DFS(G, w, v);
  }
  --top; // @trace
  TRACE(BACK, v, p, stack, top);
  return;
}

void DFSTraverse(const MGraph *G, int start) {
  for (int v = 0; v < G->vexnum; ++v)
    visited[v] = 0;
  DFS(G, start, -1);
  for (int v = 0; v < G->vexnum; ++v)
    if (!visited[v]) DFS(G, v, -1);
  TRACE(END, -1, -1, stack, 0);
}
// @end

void reset(int n) {
  graph.vexnum = n;
  count = top = 0;
  for (int v = 0; v < n; ++v) {
    parent[v] = -2;
    depth[v] = -1;
    for (int w = 0; w < n; ++w) graph.edge[v][w] = 0;
  }
}
void addEdge(int u, int v, int directed) {
  graph.edge[u][v] = 1;
  if (!directed) graph.edge[v][u] = 1;
}
void run(int dfs, int start) {
  if (dfs) DFSTraverse(&graph, start);
  else BFSTraverse(&graph, start);
}

#ifndef __wasm__
#include <assert.h>
#include <stdio.h>
static void check(int n, int start, int dfs) {
  int seen[MaxV] = {0};
  assert(count == n && top == 0 && order[0] == start);
  for (int i = 0; i < count; ++i) {
    int v = order[i], p = parent[v];
    assert(!seen[v]);
    if (p == -1) assert(depth[v] == 0);
    else {
      assert(p >= 0 && seen[p] && graph.edge[p][v]);
      assert(depth[v] == depth[p] + 1);
    }
    seen[v] = 1;
  }
  for (int v = 0; v < n; ++v)
    for (int w = 0; w < n; ++w)
      if (graph.edge[v][w]) {
        int a = v, b = w;
        if (!dfs) assert(depth[v] <= depth[w] + 1);
        while (depth[a] > depth[b]) a = parent[a];
        while (depth[b] > depth[a]) b = parent[b];
        if (dfs) assert(a == b);
        while (parent[a] >= 0) a = parent[a];
        while (parent[b] >= 0) b = parent[b];
        assert(a == b);
      }
}
// Check that each root covers exactly the vertices still reachable from it.
// A new traversal root need not be a separate weak or strong component.
static void checkDirected(int n, int start, int dfs) {
  int dist[4][4], root[4], seen[4] = {0};
  assert(count == n && top == 0 && order[0] == start);
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j)
      dist[i][j] = i == j ? 0 : graph.edge[i][j] ? 1 : n;
  for (int k = 0; k < n; ++k)
    for (int i = 0; i < n; ++i)
      for (int j = 0; j < n; ++j)
        if (dist[i][j] > dist[i][k] + dist[k][j])
          dist[i][j] = dist[i][k] + dist[k][j];
  int current = start;
  for (int i = 0; i < n; ++i) {
    int v = order[i], p = parent[v];
    assert(!seen[v]);
    if (p == -1) {
      if (i) {
        for (int j = 0; j < n; ++j)
          assert(seen[j] || (j >= v && dist[current][j] == n));
      }
      current = v;
      assert(depth[v] == 0);
    } else {
      assert(p >= 0 && seen[p] && root[p] == current && graph.edge[p][v]);
      assert(depth[v] == depth[p] + 1);
    }
    seen[v] = 1;
    root[v] = current;
    if (!dfs) assert(depth[v] == dist[current][v]);
  }
}
int main(void) {
  const char *edges = "ABACBDBECDCFDGDHEGFH";
  const char *expected[] = {"ABCDEFGH", "ABDCFHGE"};
  for (int dfs = 0; dfs < 2; ++dfs) {
    reset(8);
    for (int i = 0; edges[i]; i += 2) addEdge(edges[i]-'A', edges[i+1]-'A', 0);
    run(dfs, 0);
    check(8, 0, dfs);
    const int parents[2][8] = {{-1,0,0,1,1,2,3,3}, {-1,0,3,1,6,2,3,5}};
    for (int i = 0; i < 8; ++i) {
      assert(order[i] == expected[dfs][i]-'A');
      assert(parent[i] == parents[dfs][i]);
    }
  }
  for (int n = 1; n <= 5; ++n)
    for (int mask = 0; mask < (1 << (n*(n-1)/2)); ++mask)
      for (int s = 0; s < n; ++s)
        for (int dfs = 0; dfs < 2; ++dfs) {
          reset(n);
          int bit = 0;
          for (int i = 0; i < n; ++i)
            for (int j = 0; j < i; ++j)
              if (mask & (1 << bit++)) addEdge(i, j, 0);
          run(dfs, s);
          check(n, s, dfs);
        }
  for (int n = 1; n <= 4; ++n)
    for (int mask = 0; mask < (1 << (n*(n-1))); ++mask)
      for (int s = 0; s < n; ++s)
        for (int dfs = 0; dfs < 2; ++dfs) {
          reset(n);
          int bit = 0;
          for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
              if (j != i && (mask & (1 << bit++))) addEdge(i, j, 1);
          bit = 0;
          for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
              if (j != i) assert(graph.edge[i][j] == ((mask >> bit++) & 1));
          run(dfs, s);
          checkDirected(n, s, dfs);
        }
  puts("OK: directed BFS distances and BFS/DFS forests through four vertices");
  puts("OK: BFS/DFS orders and forests for all simple undirected graphs through five vertices");
  return 0;
}
#endif

// Offline algorithm lessons. Build with scripts/build_practice.py.
#include <array>
using Row = std::array<int, 256>;
using Table = std::array<Row, 16>;
static Table r;
#ifdef __wasm__
extern void report(const char *, int, int, int, int, int);
#define STEP(tag,a,b,c,d) report(#tag,__LINE__,a,b,c,d)
#else
#define STEP(tag,a,b,c,d) ((void)0)
#endif

int *address(void) { return r[0].data(); }

// @core huffman
int Huffman(int n, Row& w, Row& parent, Row& left, Row& right,
            Row& code, Row& len) {
  int wpl = 0;
  for (int i = 1; i <= 2*n-1; ++i) parent[i] = 0;
  STEP(forest,n,0,0,0);
  for (int k = n+1; k <= 2*n-1; ++k) {
    int a = 0, b = 0;
    for (int i = 1; i < k; ++i) {
      if (parent[i]) continue;
      if (!a || w[i] < w[a]) { b = a; a = i; }
      else if (!b || w[i] < w[b]) b = i;
    }
    STEP(pick,k,a,b,wpl);
    left[k] = a; right[k] = b;
    parent[a] = parent[b] = k;
    w[k] = w[a] + w[b];
    wpl += w[k];
    STEP(merge,k,a,b,wpl);
  }
  for (int i = 1; i <= n; ++i) {
    code[i] = len[i] = 0;
    for (int j = i; parent[j]; j = parent[j]) {
      int bit = (right[parent[j]] == j);
      code[i] |= bit << len[i];
      ++len[i];
      STEP(bit,i,j,parent[j],bit);
    }
  }
  STEP(hdone,wpl,0,0,0);
  return wpl;
}

int Encode(const Row& text, int m, const Row& code,
           const Row& len, Row& bits) {
  int size = 0;
  for (int i = 0; i < m; ++i) {
    int c = text[i];
    for (int j = len[c]-1; j >= 0; --j)
      bits[size++] = (code[c] >> j) & 1;
    STEP(encode,i,c,size,0);
  }
  return size;
}

int Decode(int root, const Row& left, const Row& right,
           const Row& bits, int size, Row& text) {
  int p = root, m = 0;
  for (int i = 0; i < size; ++i) {
    p = bits[i] ? right[p] : left[p];
    STEP(descend,i,p,m,bits[i]);
    if (!left[p]) {
      text[m++] = p;
      STEP(letter,i,p,m,0);
      p = root;
    }
  }
  return p == root ? m : -1;
}
// @end

// @core kmp
void GetNext(const Row& T, int m, Row& next) {
  int i = 1, j = 0;
  next[1] = 0;
  STEP(first,i,j,0,0);
  while (i < m) {
    if (j == 0 || T[i] == T[j]) {
      ++i; ++j;
      next[i] = j;
      STEP(prefix,i,j,0,0);
    } else {
      int old = j;
      j = next[old];
      STEP(retry,i,old,j,0);
    }
  }
}

void GetNextval(const Row& T, int m, const Row& next, Row& nextval) {
  nextval[1] = 0;
  STEP(opt,1,0,0,0);
  for (int i = 2; i <= m; ++i) {
    int j = next[i];
    nextval[i] = T[i] == T[j] ? nextval[j] : j;
    STEP(opt,i,j,nextval[i],0);
  }
}

int IndexKMP(const Row& S, int n, const Row& T, int m, const Row& jump) {
  int i = 1, j = 1;
  while (i <= n && j <= m) {
    if (j == 0 || S[i] == T[j]) {
      STEP(equal,i,j,0,0);
      ++i; ++j;
    } else {
      STEP(miss,i,j,jump[j],0);
      j = jump[j];
      STEP(shift,i,j,0,0);
    }
  }
  STEP(result,i,j,j>m ? i-m : 0,0);
  return j > m ? i-m : 0;
}
// @end

// @core bf
int IndexBF(const Row& S, int n, const Row& T, int m) {
  int i = 1, j = 1;
  while (i <= n && j <= m) {
    if (S[i] == T[j]) {
      STEP(equal,i,j,0,0);
      ++i; ++j;
    } else {
      STEP(miss,i,j,i-j+2,0);
      i = i-j+2;
      j = 1;
      STEP(shift,i,j,0,0);
    }
  }
  STEP(result,i,j,j>m ? i-m : 0,0);
  return j > m ? i-m : 0;
}
// @end

// @core topo
int TopoSort(const Row& edge, int n, int reverse,
             Row& degree, Row& queue, Row& order, int *unique) {
  *unique = 1;
  int head = 0, tail = 0, count = 0;
  for (int v = 0; v < n; ++v) {
    degree[v] = 0;
    for (int u = 0; u < n; ++u)
      degree[v] += reverse ? edge[v*n+u] : edge[u*n+v];
    if (!degree[v]) queue[tail++] = v;
  }
  STEP(ready,head,tail,0,0);
  while (head < tail) {
    if (tail-head > 1 && *unique) {
      *unique = 0;
      STEP(choice,head,tail,queue[head],queue[head+1]);
    }
    int u = queue[head++];
    order[count++] = u;
    STEP(output,u,head,tail,count);
    for (int v = 0; v < n; ++v) {
      if (!(reverse ? edge[v*n+u] : edge[u*n+v])) continue;
      --degree[v];
      STEP(reduce,u,v,head,tail);
      if (degree[v] == 0) {
        queue[tail++] = v;
        STEP(enqueue,u,v,head,tail);
      }
    }
  }
  STEP(sorted,count,n,*unique,0);
  return count == n;
}
// @end

// @core topoDFS
int Visit(const Row& edge, int n, int u, Row& color, Row& order, Row& state) {
  color[u] = 1;
  STEP(enter,u,0,0,0);
  for (int v = 0; v < n; ++v) {
    if (!edge[u*n+v]) continue;
    if (color[v] == 1) {
      STEP(backEdge,u,v,0,0);
      return 0;
    }
    if (!color[v] && !Visit(edge,n,v,color,order,state)) return 0;
  }
  color[u] = 2;
  order[--state[0]] = u;
  STEP(exitDFS,u,state[0],0,0);
  return 1;
}

int TopoDFS(const Row& edge, int n, Row& color, Row& order, int *unique) {
  Row state;
  state[0] = n;
  for (int u = 0; u < n; ++u) color[u] = 0;
  STEP(dfsInit,n,0,0,0);
  for (int u = 0; u < n; ++u)
    if (!color[u] && !Visit(edge,n,u,color,order,state)) return 0;
  *unique = 1;
  for (int i = 1; i < n; ++i) {
    if (!edge[order[i-1]*n+order[i]]) {
      *unique = 0;
      STEP(missing,order[i-1],order[i],0,0);
      break;
    }
  }
  STEP(sorted,n,n,*unique,0);
  return 1;
}
// @end

// @core critical
int CriticalPath(const Row& w, int n, Row& ve, Row& vl,
                 Row& order, Row& slack, Row& degree) {
  int count = 0, tail = 0, duration = 0;
  for (int v = 0; v < n; ++v) {
    ve[v] = degree[v] = 0;
    for (int u = 0; u < n; ++u)
      if (w[u*n+v] >= 0) ++degree[v];
    if (!degree[v]) order[tail++] = v;
  }
  STEP(earlyInit,tail,0,0,0);
  while (count < tail) {
    int u = order[count++];
    STEP(earlyVertex,u,count,0,0);
    for (int v = 0; v < n; ++v) {
      int cost = w[u*n+v];
      if (cost < 0) continue;
      int candidate = ve[u] + cost;
      if (ve[v] < candidate) ve[v] = candidate;
      STEP(early,u,v,candidate,0);
      if (--degree[v] == 0) order[tail++] = v;
    }
    if (duration < ve[u]) duration = ve[u];
  }
  if (count != n) {
    STEP(cycle,count,0,0,0);
    return -1;
  }
  for (int i = 0; i < n; ++i) vl[i] = duration;
  STEP(lateInit,duration,0,0,0);
  for (int i = n-1; i >= 0; --i) {
    int u = order[i];
    for (int v = 0; v < n; ++v) {
      int cost = w[u*n+v];
      if (cost < 0) continue;
      int candidate = vl[v] - cost;
      if (vl[u] > candidate) vl[u] = candidate;
      STEP(late,u,v,candidate,0);
    }
  }
  for (int u = 0; u < n; ++u) {
    for (int v = 0; v < n; ++v) {
      if (w[u*n+v] < 0) continue;
      int e = ve[u], l = vl[v] - w[u*n+v];
      slack[u*n+v] = l - e;
      STEP(activity,u,v,e,l);
    }
  }
  STEP(finished,duration,0,0,0);
  return duration;
}
// @end

// Enumerate critical routes, including ties across several sources and sinks.
static void routes(int n, int u, int depth) {
  r[6][depth] = u;
  int sink = 1;
  for (int v=0;v<n;v++) if (r[0][u*n+v]>=0) {
    sink = 0;
    if (r[4][u*n+v]==0) routes(n,v,depth+1);
  }
  if (sink && depth>0) {
    STEP(route,depth+1,0,0,0);
    ++r[7][0];
  }
}

// @core threaded
typedef struct {
  int left, right, parent;
  int ltag, rtag;  // 0 为孩子，1 为线索
} ThreadNode;
static ThreadNode T[64];

int Link(int p, int pre) {
  STEP(tvisit,p,pre,0,0);
  if (!T[p].left) {
    T[p].ltag = 1;
    T[p].left = pre;
    STEP(tpred,p,pre,0,0);
  }
  if (pre && !T[pre].right) {
    T[pre].rtag = 1;
    T[pre].right = p;
    STEP(tsucc,pre,p,0,0);
  }
  return p;
}

// order：0 前序，1 中序，2 后序
int Thread(int p, int pre, int order) {
  if (!p) return pre;
  int l = T[p].left, r = T[p].right;
  if (order == 0) pre = Link(p, pre);
  pre = Thread(l, pre, order);
  if (order == 1) pre = Link(p, pre);
  pre = Thread(r, pre, order);
  if (order == 2) pre = Link(p, pre);
  return pre;
}

int First(int p, int order) {
  if (order == 1) {
    while (p && !T[p].ltag) {
      STEP(tleft,p,T[p].left,0,0);
      p = T[p].left;
    }
  } else if (order == 2) {
    while (p && (!T[p].ltag || !T[p].rtag)) {
      STEP(tdown,p,!T[p].ltag?T[p].left:T[p].right,0,0);
      p = !T[p].ltag ? T[p].left : T[p].right;
    }
  }
  return p;
}

int Next(int p, int order) {
  if (order == 0 && !T[p].ltag) {
    STEP(tchild,p,T[p].left,0,0);
    return T[p].left;
  }
  if (T[p].rtag) {
    STEP(tfollow,p,T[p].right,0,0);
    return T[p].right;
  }
  if (order != 2) {
    STEP(tright,p,T[p].right,0,0);
    return First(T[p].right, order);
  }
  int f = T[p].parent;
  if (!f || T[f].right == p || T[f].rtag) {
    STEP(tup,p,f,0,0);
    return f;
  }
  STEP(tother,p,T[f].right,f,0);
  return First(T[f].right, order);
}

int Last(int p, int order) {
  if (order == 2) return p;
  while (!T[p].rtag || (order == 0 && !T[p].ltag)) {
    STEP(tlast,p,!T[p].rtag?T[p].right:T[p].left,0,0);
    p = !T[p].rtag ? T[p].right : T[p].left;
  }
  return p;
}

int Previous(int p, int order) {
  if (order == 2 && !T[p].rtag) {
    STEP(tbackRight,p,T[p].right,0,0);
    return T[p].right;
  }
  if (T[p].ltag) {
    STEP(tbackLink,p,T[p].left,0,0);
    return T[p].left;
  }
  if (order != 0) {
    STEP(tbackLeft,p,T[p].left,0,0);
    return Last(T[p].left, order);
  }
  int f = T[p].parent;
  if (f && !T[f].ltag && T[f].left != p) {
    STEP(tbackOther,p,T[f].left,f,0);
    return Last(T[f].left, order);
  }
  STEP(tbackUp,p,f,0,0);
  return f;
}

int ThreadTree(int root, int order, int reverse, Row& out) {
  STEP(tbegin,root,0,0,0);
  int last = Thread(root, 0, order);
  if (!T[last].right) {
    T[last].rtag = 1;
    STEP(tend,last,0,0,0);
  }
  int count = 0;
  STEP(tstart,root,0,0,0);
  int p = reverse ? Last(root, order) : First(root, order);
  while (p) {
    out[count++] = p;
    STEP(tread,p,count,0,0);
    p = reverse ? Previous(p, order) : Next(p, order);
  }
  STEP(tdone,last,count,0,0);
  return count;
}
// @end

// @core unionFind
// p[x] < 0 表示根，-p[x] 是集合大小
int Find(Row& p, int x, int compress) {
  int root = x;
  while (p[root] >= 0) {
    STEP(uclimb,root,p[root],x,0);
    root = p[root];
  }
  STEP(uroot,root,x,0,0);
  if (compress) {
    while (x != root) {
      int next = p[x];
      if (next != root) {
        p[x] = root;
        STEP(ushort,x,root,next,0);
      }
      x = next;
    }
  }
  return root;
}

int Union(Row& p, int a, int b, int bySize) {
  if (a == b) {
    STEP(usame,a,b,0,0);
    return 0;
  }
  if (bySize && p[a] > p[b]) {
    int t = a; a = b; b = t;
    STEP(uswap,a,b,0,0);
  }
  p[a] += p[b];
  p[b] = a;
  STEP(umerge,b,a,0,0);
  return 1;
}

// mode：0 朴素，1 按大小，2 按大小并压缩路径
int UnionFind(int n, int m, int mode, Row& op,
              Row& x, Row& y, Row& p, Row& ans) {
  int sets = n;
  for (int i = 0; i < n; ++i) p[i] = -1;
  STEP(uinit,n,0,0,0);
  for (int i = 0; i < m; ++i) {
    STEP(uop,i,x[i],y[i],op[i]);
    int a = Find(p, x[i], mode == 2);
    if (op[i] == 1) {
      ans[i] = a;  // 查找代表元
      STEP(ufound,x[i],a,0,0);
      continue;
    }
    int b = Find(p, y[i], mode == 2);
    if (op[i] == 2) {
      ans[i] = (a == b);  // 判断连通性
      STEP(uquery,a,b,ans[i],0);
    } else {
      sets -= Union(p, a, b, mode != 0);
    }
  }
  STEP(udone,sets,0,0,0);
  return sets;
}
// @end

// @core replacement
// 槽和归并段中存储原下标，同值时先输出先读入的记录。
int Replacement(Row& A, int n, int m, Row& slot,
                Row& frozen, Row& runs, Row& cut) {
  int k = 1, used = 0, next = m;
  cut[0] = 0;
  for (int i = 0; i < m; ++i) {
    slot[i] = i;
    frozen[i] = 0;
  }
  STEP(rfill,m,k,0,0);
  while (used < n) {
    int w = -1;
    for (int i = 0; i < m; ++i) {
      if (slot[i] < 0 || frozen[i]) continue;
      int x = slot[i];
      if (w < 0 || A[x] < A[slot[w]] ||
          (A[x] == A[slot[w]] && x < slot[w]))
        w = i;
    }
    if (w < 0) {
      cut[k++] = used;
      for (int i = 0; i < m; ++i) frozen[i] = 0;
      STEP(rnew,k,used,next,0);
      continue;
    }
    int x = slot[w];
    STEP(rchoose,w,x,used,k);
    runs[used++] = x;
    STEP(rout,w,x,used,k);
    if (next < n) {
      slot[w] = next++;
      frozen[w] = A[slot[w]] < A[x];
      STEP(rload,w,slot[w],x,next);
    } else {
      slot[w] = -1;
      STEP(rempty,w,used,k,0);
    }
  }
  cut[k] = used;
  STEP(rdone,k,used,0,0);
  return k;
}
// @end

// @core loserTree
// 内结点保存败者的段号，ls[0] 单独保存胜者。
void Adjust(Row& A, Row& head, Row& ls, int k, int s) {
  for (int t = (s + k) / 2; t > 0; t /= 2) {
    int x = head[s], y = head[ls[t]];
    STEP(lmatch,t,s,ls[t],k);
    if (A[x] > A[y] || (A[x] == A[y] && x > y)) {
      int tmp = s;
      s = ls[t];
      ls[t] = tmp;
    }
    STEP(lkeep,t,s,ls[t],k);
  }
  ls[0] = s;
  STEP(lwin,s,head[s],k,0);
}

// 第 i 段占 runs[cut[i]..cut[i+1])，head 存原下标。
int MergeRuns(Row& A, int n, Row& runs, Row& cut,
               int k, Row& pos, Row& head, Row& ls, Row& out) {
  A[n] = 1000000;      // +∞，段已空
  A[n+1] = -1000000;   // −∞，仅用于建树
  head[k] = n + 1;
  for (int i = 0; i < k; ++i) {
    pos[i] = cut[i];
    head[i] = runs[pos[i]];
    ls[i] = k;
  }
  STEP(linit,k,n,0,0);
  for (int i = k - 1; i >= 0; --i)
    Adjust(A, head, ls, k, i);
  for (int j = 0; j < n; ++j) {
    int s = ls[0];
    out[j] = head[s];
    STEP(lemit,s,j,out[j],k);
    ++pos[s];
    head[s] = pos[s] < cut[s+1] ? runs[pos[s]] : n;
    STEP(lnext,s,head[s],j,k);
    if (j + 1 < n) Adjust(A, head, ls, k, s);
  }
  STEP(ldone,k,n,0,0);
  return n;
}
// @end

// @core optimalMerge
// 叶子权值是初始段长度，parent[i] = -1 表示尚未合并。
int OptimalMerge(Row& cut, int k, int fan, Row& weight, Row& parent) {
  for (int i = 0; i < k; ++i) {
    weight[i] = cut[i+1] - cut[i];
    parent[i] = -1;
  }
  int count = k, cost = 0;
  STEP(oinit,k,fan,0,0);
  while ((count - 1) % (fan - 1) != 0) {
    weight[count] = 0;
    parent[count++] = -1;
    STEP(opad,count,k,fan,0);
  }
  for (int left = count; left > 1; left -= fan - 1) {
    int sum = 0;
    for (int j = 0; j < fan; ++j) {
      int x = -1;
      for (int i = 0; i < count; ++i) {
        if (parent[i] != -1) continue;
        if (x < 0 || weight[i] < weight[x]) x = i;
      }
      parent[x] = count;
      sum += weight[x];
      STEP(opick,x,count,j,sum);
    }
    weight[count] = sum;
    parent[count] = -1;
    cost += sum;
    STEP(ojoin,count,sum,cost,left);
    ++count;
  }
  STEP(odone,count,cost,k,fan);
  return cost;  // WPL，读写记录总数为 2 × WPL
}
// @end

// @core multiPass
// runs 存原下标，cut 存每段起点和最后的结束位置。
int MultiPass(Row& A, Row& runs, Row& cut, int k, int fan,
              Row& buf, Row& end, Row& pos) {
  int cost = 0;
  STEP(pinit,k,fan,0,0);
  while (k > 1) {
    int groups = 0;
    STEP(pbegin,k,fan,cost,0);
    for (int lo = 0; lo < k; lo += fan) {
      int hi = lo + fan < k ? lo + fan : k;
      end[groups++] = cut[lo];
      if (hi == lo + 1) {
        STEP(pcarry,lo,hi,groups,cost);
        continue;  // 保留原段，不产生读写
      }
      for (int i = lo; i < hi; ++i) pos[i] = cut[i];
      STEP(pgroup,lo,hi,groups,cost);
      for (int p = cut[lo]; p < cut[hi]; ++p) {
        int win = -1;
        for (int i = lo; i < hi; ++i) {
          if (pos[i] == cut[i+1]) continue;
          int x = runs[pos[i]];
          if (win < 0) { win = i; continue; }
          int y = runs[pos[win]];
          if (A[x] < A[y] || (A[x] == A[y] && x < y)) win = i;
        }
        STEP(pmin,win,runs[pos[win]],p,cost);
        buf[p] = runs[pos[win]++];
        ++cost;
        STEP(pmove,win,buf[p],p,cost);
      }
      // 用新段替换本组，模拟外存文件切换。
      for (int p = cut[lo]; p < cut[hi]; ++p) runs[p] = buf[p];
      STEP(pjoin,lo,hi,groups,cost);
    }
    end[groups] = cut[k];
    k = groups;
    for (int i = 0; i <= k; ++i) cut[i] = end[i];
    STEP(pend,k,cost,0,0);
  }
  STEP(pdone,k,cost,0,0);
  return cost;
}
// @end

// @core brackets
int MatchBrackets(const Row& s, int n, Row& stack) {
  int top = -1;
  for (int i = 0; i < n; ++i) {
    int c = s[i];
    STEP(bread,i,top,0,0);
    if (c == '(' || c == '[' || c == '{') {
      stack[++top] = i;
      STEP(bpush,i,top,0,0);
    } else {
      if (top < 0) {
        STEP(bempty,i,top,0,0);
        return 0;
      }
      int j = stack[top], left = s[j];
      int want = left == '(' ? ')' : left == '[' ? ']' : '}';
      STEP(bcheck,i,top,j,want);
      if (c != want) {
        STEP(bwrong,i,top,j,want);
        return 0;
      }
      --top;
      STEP(bpop,i,top,j,want);
    }
  }
  STEP(bend,n,top,0,0);
  return top == -1;
}
// @end

// @core postfix
int Priority(int op) {
  return op == '*' || op == '/' ? 2 : 1;
}

// 操作数用负数标记，-(i+1) 指向原式的第 i 项。
int ToPostfix(const Row& a, int n, Row& stack, Row& out) {
  int top = -1, k = 0, needValue = 1;
  for (int i = 0; i < n; ++i) {
    int x = a[i];
    STEP(preadToken,i,top,k,x);
    if (needValue != (x < 0 || x == '(')) {
      STEP(psyntax,i,top,k,needValue);
      return -1;
    }
    if (x < 0) {
      out[k++] = x;
      STEP(pvalue,i,top,k,x);
      needValue = 0;
    } else if (x == '(') {
      stack[++top] = x;
      STEP(popen,i,top,k,x);
    } else if (x == ')') {
      while (top >= 0 && stack[top] != '(') {
        out[k++] = stack[top--];
        STEP(pclosePop,i,top,k,out[k-1]);
      }
      if (top < 0) {
        STEP(pnoOpen,i,top,k,0);
        return -1;
      }
      --top;
      STEP(pdiscard,i,top,k,0);
    } else {
      while (top >= 0 && stack[top] != '(' &&
             Priority(stack[top]) >= Priority(x)) {
        out[k++] = stack[top--];
        STEP(poperator,i,top,k,out[k-1]);
      }
      stack[++top] = x;
      STEP(ppush,i,top,k,x);
      needValue = 1;
    }
  }
  if (needValue) {
    STEP(pmissing,n,top,k,0);
    return -1;
  }
  while (top >= 0) {
    if (stack[top] == '(') {
      STEP(pnoClose,n,top,k,0);
      return -1;
    }
    out[k++] = stack[top--];
    STEP(pflush,n,top,k,out[k-1]);
  }
  STEP(pexit,n,top,k,0);
  return k;
}
// @end

// Tree IDs are 1-based output positions. Inorder restores the exact input
// positions even for repeated operands and operators. Parentheses are skipped.
static int MatchInfix(int id, int i, const Row& input, const Row& left,
                      const Row& right, Row& source) {
  if (!id) return i;
  i = MatchInfix(left[id], i, input, left, right, source);
  while (input[i] == '(' || input[i] == ')') ++i;
  source[id] = i++;
  return MatchInfix(right[id], i, input, left, right, source);
}

static int PostfixLesson(int n) {
  int count = ToPostfix(r[0], n, r[1], r[2]);
  if (count < 1) return count;
  int roots[64], size = 0;
  for (int id = 1; id <= count; ++id) {
    r[3][id] = r[4][id] = 0;
    if (r[2][id-1] > 0) {
      if (size < 2) return -1;
      r[4][id] = roots[--size];
      r[3][id] = roots[--size];
    }
    roots[size++] = id;
  }
  if (size != 1) return -1;
  MatchInfix(count, 0, r[0], r[3], r[4], r[5]);
  return count;
}

// @core evaluate
// op[i] 为 0 表示整数，其余项为运算符。
int EvalPostfix(const Row& value, const Row& op, int n, Row& stack) {
  int top = -1;
  for (int i = 0; i < n; ++i) {
    int c = op[i];
    STEP(eread,i,top,0,0);
    if (!c) {
      stack[++top] = value[i];
      STEP(epush,i,top,0,0);
      continue;
    }
    if (top < 1) {
      STEP(eshort,i,top,0,0);
      return 0;
    }
    int b = stack[top--];
    STEP(eright,i,top,0,b);
    long long a = stack[top--];
    STEP(eleft,i,top,a,b);
    if (c == '/' && b == 0) {
      STEP(ezero,i,top,a,b);
      return 0;
    }
    long long z = c == '+' ? a+b : c == '-' ? a-b :
                  c == '*' ? a*b : a/b;
    if (z < -2147483648LL || z > 2147483647LL) {
      STEP(eoverflow,i,top,a,b);
      return 0;
    }
    stack[++top] = (int)z;
    STEP(eresult,i,top,a,b);
  }
  STEP(eend,n,top,0,0);
  return top == 0;
}
// @end

// @core queue
// 操作 1 入队，2 出队，3 读队头。预留一个空位。
int CircularQueue(int m, const Row& op, const Row& value, int n, Row& data, Row& taken) {
  int front = 0, rear = 0;
  for (int i = 0; i < n; ++i) {
    STEP(qbegin,i,front,rear,0);
    if (op[i] == 1) {
      if ((rear + 1) % m == front) {
        STEP(qfull,i,front,rear,0);
        continue;
      }
      data[rear] = value[i];
      STEP(qwrite,i,front,rear,value[i]);
      rear = (rear + 1) % m;
      STEP(qrear,i,front,rear,value[i]);
    } else {
      if (front == rear) {
        STEP(qempty,i,front,rear,0);
        continue;
      }
      taken[i] = data[front];
      STEP(qread,i,front,rear,taken[i]);
      if (op[i] == 2) {
        front = (front + 1) % m;
        STEP(qfront,i,front,rear,taken[i]);
      }
    }
  }
  STEP(qend,n,front,rear,0);
  return (rear - front + m) % m;
}
// @end

typedef struct LinkNode {
  int data;
  struct LinkNode *next;
} LinkNode;

#ifdef __wasm__
static int nodeIndex(LinkNode *base, LinkNode *p) {
  return p ? (int)(p-base) : -1;
}
static void captureList(LinkNode *pool, int used, int len) {
  r[7][0]=used;
  r[7][1]=len;
  for (int i=0; i<used; ++i) {
    r[4][i]=pool[i].data;
    r[5][i]=nodeIndex(pool,pool[i].next);
  }
}
#define LINK(tag,i,p,q,t) do { \
  captureList(pool,used,len); \
  STEP(tag,i,nodeIndex(pool,p),nodeIndex(pool,q),nodeIndex(pool,t)); \
} while (0)
#else
#define LINK(tag,i,p,q,t) ((void)0)
#endif

// @core linkedList
// 头结点不计入位序，pool 为本次演示预留的结点池。
int ListOps(LinkNode *pool, int used, const Row& op,
            const Row& pos, const Row& value, int n) {
  LinkNode *head = pool;
  int len = used - 1;
  for (int i = 0; i < n; ++i) {
    LinkNode *p = head, *q = 0;
    LINK(nbegin,i,p,0,0);
    if (op[i] == 5) {
      p = head->next;
      head->next = 0;
      LINK(nsplit,i,p,0,p);
      while (p) {
        q = p->next;
        LINK(nsave,i,p,q,p);
        p->next = head->next;
        LINK(nturn,i,p,q,q);
        head->next = p;
        LINK(nprepend,i,p,q,q);
        p = q;
      }
      LINK(nreverse,i,0,0,0);
      continue;
    }
    if (op[i] == 3) {
      p = head->next;
      while (p && p->data != value[i]) {
        LINK(nscan,i,p,0,0);
        p = p->next;
      }
      if (p) {
        LINK(nhit,i,p,0,0);
        continue;
      }
      LINK(nmiss,i,0,0,0);
      continue;
    }
    int k = pos[i];
    if (k < 1 || k > len + (op[i] == 1)) {
      LINK(nbad,i,0,0,0);
      continue;
    }
    for (int j = 1; j < k; ++j) {
      p = p->next;
      LINK(nmove,i,p,0,0);
    }
    if (op[i] == 1) {
      q = &pool[used++];
      q->data = value[i];
      q->next = p->next;
      LINK(nprepare,i,p,q,0);
      p->next = q;
      ++len;
      LINK(ninsert,i,p,q,0);
    } else {
      q = p->next;
      LINK(ntarget,i,p,q,0);
      if (op[i] == 2) {
        p->next = q->next;
        --len;
        LINK(ndelete,i,p,q,0);
      }
    }
  }
  LINK(nend,n,0,0,0);
  return len;
}
// @end

// @core sharedStack
// s = 0 为左栈，s = 1 为右栈。op 为 1 入栈、2 出栈、3 读栈顶。
int SharedStack(int m, const Row& side, const Row& op, const Row& value,
                int n, Row& data, Row& top, Row& taken) {
  top[0] = -1;
  top[1] = m;
  for (int i = 0; i < n; ++i) {
    int s = side[i];
    int step = s == 0 ? 1 : -1;
    STEP(ssBegin,i,top[0],top[1],0);
    if (op[i] == 1) {
      if (top[0] + 1 == top[1]) {
        STEP(ssFull,i,top[0],top[1],0);
        continue;
      }
      top[s] += step;
      STEP(ssMove,i,top[0],top[1],value[i]);
      data[top[s]] = value[i];
      STEP(ssWrite,i,top[0],top[1],value[i]);
    } else {
      if (top[s] == (s == 0 ? -1 : m)) {
        STEP(ssEmpty,i,top[0],top[1],0);
        continue;
      }
      taken[i] = data[top[s]];
      STEP(ssRead,i,top[0],top[1],taken[i]);
      if (op[i] == 2) {
        top[s] -= step;
        STEP(ssPop,i,top[0],top[1],taken[i]);
      }
    }
  }
  STEP(ssDone,n,top[0],top[1],0);
  return top[1] - top[0] - 1;
}
// @end

// @core seqList
// data 和 spare 为交替使用的两个缓冲区。
int SeqList(int *data, int *spare, int len, const Row& op,
            const Row& pos, const Row& value, int n, Row& taken) {
  int cap = len > 4 ? len : 4;
  for (int i=0; i<n; ++i) {
    int k = pos[i]-1;
    STEP(abegin,i,len,cap,k);
    if (op[i] == 3) {
      int j = 0;
      while (j < len && data[j] != value[i]) {
        STEP(ascan,i,len,cap,j);
        ++j;
      }
      taken[i] = j<len ? j+1 : 0;
      STEP(afind,i,len,cap,j);
      continue;
    }
    if (op[i] == 5) {
      for (int j=0; j<len/2; ++j) {
        int tmp = data[j];
        data[j] = data[len-1-j];
        data[len-1-j] = tmp;
        STEP(aswap,i,len,cap,j);
      }
      STEP(areversed,i,len,cap,0);
      continue;
    }
    if (k < 0 || k >= len + (op[i] == 1)) {
      STEP(abad,i,len,cap,k);
      continue;
    }
    if (op[i] == 1) {
      if (len == cap) {
        for (int j=0; j<len; ++j) {
          spare[j] = data[j];
          STEP(acopy,i,len,cap,j);
        }
        int *tmp = data;
        data = spare;
        spare = tmp;
        cap *= 2;
        STEP(agrow,i,len,cap,0);
      }
      for (int j=len; j>k; --j) {
        data[j] = data[j-1];
        STEP(aright,i,len,cap,j);
      }
      data[k] = value[i];
      ++len;
      STEP(ainsert,i,len,cap,k);
    } else if (op[i] == 2) {
      for (int j=k; j<len-1; ++j) {
        data[j] = data[j+1];
        STEP(aleft,i,len,cap,j);
      }
      --len;
      STEP(adelete,i,len,cap,k);
    } else {
      taken[i] = data[k];
      STEP(aget,i,len,cap,k);
      continue;
    }
  }
  STEP(aend,n,len,cap,0);
  return len;
}
// @end

typedef struct ListCell {
  int data;
  struct ListCell *next, *prior;
} ListCell;

#ifdef __wasm__
static int cellID(ListCell *base, ListCell *node) {
  return node ? (int)(node-base) : -1;
}
static void saveCells(ListCell *base, int used) {
  for (int j=0;j<=used;++j) {
    r[4][j]=base[j].data;
    r[5][j]=cellID(base,base[j].next);
    r[6][j]=cellID(base,base[j].prior);
  }
}
#define VIEW(tag,i,p,q,t) do { \
  saveCells(head,used); \
  STEP(tag,i,cellID(head,p),cellID(head,q),cellID(head,t)); \
} while (0)
#else
#define VIEW(tag,i,p,q,t) ((void)0)
#endif

// @core chainList
// ring 表示循环，both 表示双向。head 指向结点池中的头结点。
int ChainList(ListCell *head, int len, int ring, int both,
              const Row& op, const Row& pos, const Row& value, int n) {
  ListCell *end = ring ? head : 0;
  int used = len;
  for (int i=0; i<n; ++i) {
    ListCell *p = head, *q = 0;
    VIEW(cbegin,i,p,0,0);
    if (op[i] == 5) {
      ListCell *rest = head->next;
      head->next = end;
      if (both) head->prior = end;
      VIEW(csplit,i,0,0,rest);
      while (rest != end) {
        p = rest;
        rest = p->next;
        p->next = head->next;
        if (both) {
          p->prior = head;
          if (p->next) p->next->prior = p;
        }
        head->next = p;
        VIEW(cturn,i,p,0,rest);
      }
      VIEW(creversed,i,0,0,0);
      continue;
    }
    if (op[i] == 3) {
      p = head->next;
      while (p != end && p->data != value[i]) {
        VIEW(cscan,i,p,0,0);
        p = p->next;
      }
      VIEW(cfind,i,p,0,0);
      continue;
    }
    int k = pos[i];
    if (k < 1 || k > len + (op[i] == 1)) {
      VIEW(cbad,i,p,0,0);
      continue;
    }
    for (int j=1; j<k; ++j) {
      p = p->next;
      VIEW(cmove,i,p,0,0);
    }
    if (op[i] == 1) {
      q = &head[++used];
      q->data = value[i];
      q->next = p->next;
      q->prior = both ? p : 0;
      VIEW(cprepare,i,p,q,0);
      if (both && q->next) {
        q->next->prior = q;
        VIEW(cback,i,p,q,0);
      }
      p->next = q;
      VIEW(cinsert,i,p,q,0);
      ++len;
    } else {
      q = p->next;
      VIEW(ctarget,i,p,q,0);
      if (op[i] == 2) {
        p->next = q->next;
        VIEW(cbypass,i,p,q,0);
        if (both && q->next) {
          q->next->prior = p;
          VIEW(cfix,i,p,q,0);
        }
        --len;
        VIEW(cdelete,i,p,q,0);
      }
    }
  }
  VIEW(cend,n,0,0,0);
  return len;
}
// @end

// @core cursorList
// 0 是表头，-1 是空游标，freeHead 指向备用链首项。
int CursorList(Row& data, Row& next, int len, int freeHead,
               const Row& op, const Row& pos, const Row& value, int n) {
  for (int i=0; i<n; ++i) {
    int p = 0, k = pos[i];
    STEP(ubegin,i,p,-1,freeHead);
    if (op[i] == 5) {
      int rest = next[0];
      next[0] = -1;
      STEP(usplit,i,0,rest,freeHead);
      while (rest != -1) {
        p = rest;
        rest = next[p];
        next[p] = next[0];
        next[0] = p;
        STEP(uturn,i,p,rest,freeHead);
      }
      STEP(ureversed,i,-1,-1,freeHead);
      continue;
    }
    if (op[i] == 3) {
      p = next[0];
      while (p != -1 && data[p] != value[i]) {
        STEP(uscan,i,p,-1,freeHead);
        p = next[p];
      }
      STEP(ufind,i,p,-1,freeHead);
      continue;
    }
    if (k < 1 || k > len + (op[i] == 1)) {
      STEP(ubad,i,p,-1,freeHead);
      continue;
    }
    for (int j=1; j<k; ++j) {
      p = next[p];
      STEP(umove,i,p,-1,freeHead);
    }
    if (op[i] == 1) {
      if (freeHead == -1) {
        STEP(ufull,i,p,-1,freeHead);
        continue;
      }
      int q = freeHead;
      freeHead = next[q];
      STEP(ualloc,i,p,q,freeHead);
      data[q] = value[i];
      next[q] = next[p];
      STEP(uprepare,i,p,q,freeHead);
      next[p] = q;
      STEP(uinsert,i,p,q,freeHead);
      ++len;
    } else {
      int q = next[p];
      STEP(utarget,i,p,q,freeHead);
      if (op[i] == 2) {
        next[p] = next[q];
        STEP(ubypass,i,p,q,freeHead);
        next[q] = freeHead;
        freeHead = q;
        STEP(urecycle,i,p,q,freeHead);
        --len;
      }
    }
  }
  STEP(uend,n,-1,-1,freeHead);
  return len;
}
// @end

// @core array2D
// 行列从 1 开始，存储下标从 0 开始。
void StoreMatrix(int rows, int cols, int columnFirst, int base, int bytes,
                 const Row& a, Row& packed, Row& addr) {
  for (int p=0; p<rows*cols; ++p) {
    int i = columnFirst ? p%rows+1 : p/cols+1;
    int j = columnFirst ? p/rows+1 : p%cols+1;
    STEP(mselect,i,j,-1,0);
    int k = columnFirst ? (j-1)*rows+i-1 : (i-1)*cols+j-1;
    STEP(moffset,i,j,k,0);
    int address = base + k*bytes;
    STEP(maddr,i,j,k,address);
    packed[k] = a[(i-1)*cols+j-1];
    addr[k] = address;
  }
}
// @end

// @core packedMatrix
// kind 为 1 对称矩阵、2 三角矩阵、3 三对角矩阵。
int PackedIndex(int i, int j, int n, int kind, int upper) {
  int a = i, b = j;
  STEP(mselect,i,j,-1,0);
  if (kind == 3) {
    if (i-j > 1 || j-i > 1) {
      STEP(moutside,i,j,-1,0);
      return -1;
    }
    int k = 2*i+j-3;
    STEP(mband,i,j,k,0);
    return k;
  }
  if (upper ? i>j : i<j) {
    if (kind == 2) {
      int k = n*(n+1)/2;
      STEP(mconstant,i,j,k,0);
      return k;
    }
    a = j; b = i;
    STEP(mmirror,i,j,a,b);
  }
  int k = upper ? (a-1)*(2*n-a+2)/2+b-a : a*(a-1)/2+b-1;
  STEP(mpack,i,j,k,0);
  return k;
}

int PackedAddress(int i, int j, int n, int kind, int upper,
                  int base, int bytes) {
  int k = PackedIndex(i,j,n,kind,upper);
  if (k < 0) return -1;
  int address = base + k*bytes;
  STEP(maddr,i,j,k,address);
  return address;
}
// @end

// @core triples
int ToTriples(const Row& a, int rows, int cols, Row& row, Row& col, Row& val) {
  int t = 0;
  for (int i=1; i<=rows; ++i)
    for (int j=1; j<=cols; ++j) {
      int x = a[(i-1)*cols+j-1];
      STEP(mscan,i,j,t,x);
      if (x != 0) {
        row[t] = i; col[t] = j; val[t] = x;
        ++t;
        STEP(mtriple,i,j,t,x);
      }
    }
  STEP(mfinish,rows,cols,t,0);
  return t;
}
// @end

// @core crossList
// 编号 0 表示空链。按行扫描，行尾和列尾均可直接追加。
int CrossList(const Row& a, int rows, int cols, Row& data,
              Row& rowHead, Row& colHead, Row& right, Row& down) {
  int t = 0;
  int bottom[9] = {0};
  for (int j=1; j<=cols; ++j) colHead[j]=0;
  for (int i=1; i<=rows; ++i) {
    int tail = 0;
    rowHead[i]=0;
    for (int j=1; j<=cols; ++j) {
      int p = (i-1)*cols+j;
      STEP(mscan,i,j,t,a[p-1]);
      if (!a[p-1]) continue;
      data[p] = a[p-1];
      right[p] = down[p] = 0;
      ++t;
      STEP(mnode,i,j,t,p);
      if (tail) right[tail] = p;
      else rowHead[i] = p;
      STEP(mrow,i,j,t,tail);
      tail = p;
      if (bottom[j]) down[bottom[j]] = p;
      else colHead[j] = p;
      STEP(mcol,i,j,t,bottom[j]);
      bottom[j] = p;
    }
  }
  STEP(mfinish,rows,cols,t,0);
  return t;
}
// @end

// @core fastTranspose
// 三元组下标从 0 开始，行列从 1 开始。
void FastTranspose(int t, int cols, const Row& row, const Row& col,
                   const Row& val, Row& num, Row& cpot,
                   Row& outRow, Row& outCol, Row& outVal) {
  for (int j=1; j<=cols; ++j) num[j]=0;
  STEP(minit,0,0,0,0);
  for (int p=0; p<t; ++p) {
    ++num[col[p]];
    STEP(mcount,p,col[p],num[col[p]],0);
  }
  cpot[1]=0;
  STEP(mstart,0,1,0,0);
  for (int j=2; j<=cols; ++j) {
    cpot[j]=cpot[j-1]+num[j-1];
    STEP(mstart,0,j,cpot[j],0);
  }
  for (int p=0; p<t; ++p) {
    int j = col[p], q = cpot[j];
    STEP(mlocate,p,j,q,0);
    outRow[q]=j; outCol[q]=row[p]; outVal[q]=val[p];
    STEP(mplace,p,j,q,0);
    ++cpot[j];
    STEP(madvance,p,j,q,0);
  }
  STEP(mtransposed,t,cols,0,0);
  return;
}
// @end

// @core linkedStack
// op 为 1 入栈、2 出栈、3 读栈顶。pool 为预留的结点池。
int LinkedStack(LinkNode *pool, const Row& op, const Row& value,
                int n, Row& taken) {
  LinkNode *top = 0;
  int used = 1, len = 0;
  for (int i=0; i<n; ++i) {
    LINK(lsBegin,i,top,0,0);
    if (op[i] == 1) {
      LinkNode *p = &pool[used++];
      p->data = value[i];
      LINK(lsNew,i,top,0,p);
      p->next = top;
      LINK(lsNext,i,top,0,p);
      top = p;
      ++len;
      LINK(lsPush,i,top,0,p);
    } else if (!top) {
      LINK(lsEmpty,i,top,0,0);
      continue;
    } else {
      LinkNode *p = top;
      taken[i] = p->data;
      LINK(lsRead,i,top,0,p);
      if (op[i] == 2) {
        top = p->next;
        --len;
        LINK(lsPop,i,top,0,p);
      }
    }
  }
  LINK(lsEnd,n,top,0,0);
  return len;
}
// @end

// @core linkedQueue
// 带头结点。op 为 1 入队、2 出队、3 读队头。
int LinkedQueue(LinkNode *pool, const Row& op, const Row& value,
                int n, Row& taken) {
  LinkNode *front = pool, *rear = front;
  front->next = 0;
  int used = 1, len = 0;
  for (int i=0; i<n; ++i) {
    LINK(lqBegin,i,front,rear,0);
    if (op[i] == 1) {
      LinkNode *p = &pool[used++];
      p->data = value[i];
      p->next = 0;
      LINK(lqNew,i,front,rear,p);
      rear->next = p;
      ++len;
      LINK(lqLink,i,front,rear,p);
      rear = p;
      LINK(lqTail,i,front,rear,p);
    } else if (front == rear) {
      LINK(lqEmpty,i,front,rear,0);
      continue;
    } else {
      LinkNode *p = front->next;
      taken[i] = p->data;
      LINK(lqRead,i,front,rear,p);
      if (op[i] == 2) {
        front->next = p->next;
        --len;
        LINK(lqDrop,i,front,rear,p);
        if (rear == p) {
          rear = front;
          LINK(lqReset,i,front,rear,p);
        }
      }
    }
  }
  LINK(lqEnd,n,front,rear,0);
  return len;
}
// @end

// @core deque
// op 为 1 头入、2 尾入、3 头出、4 尾出、5 头读、6 尾读。
// mode 为 1 时仅尾入，为 2 时仅头出。用 len 判空满。
int Deque(int m, int mode, const Row& op, const Row& value,
          int n, Row& data, Row& taken) {
  int front = 0, len = 0;
  for (int i=0; i<n; ++i) {
    int kind = op[i];
    STEP(dBegin,i,front,len,-1);
    if ((mode == 1 && kind == 1) || (mode == 2 && kind == 4)) {
      STEP(dBlock,i,front,len,-1);
      continue;
    }
    if (kind <= 2) {
      if (len == m) {
        STEP(dFull,i,front,len,-1);
        continue;
      }
      int k = kind == 1 ? (front+m-1)%m : (front+len)%m;
      STEP(dSlot,i,front,len,k);
      data[k] = value[i];
      STEP(dWrite,i,front,len,k);
      if (kind == 1) front = k;
      ++len;
      STEP(dPut,i,front,len,k);
    } else {
      if (len == 0) {
        STEP(dEmpty,i,front,len,-1);
        continue;
      }
      int k = (kind == 3 || kind == 5) ? front : (front+len-1)%m;
      taken[i] = data[k];
      STEP(dRead,i,front,len,k);
      if (kind <= 4) {
        if (kind == 3) front = (front+1)%m;
        --len;
        STEP(dTake,i,front,len,k);
      }
    }
  }
  STEP(dEnd,n,front,len,-1);
  return len;
}
// @end

// @core stackOrder
// 输入元素互异。依次尝试弹出目标序列的每一项。
int StackOrder(const Row& input, const Row& target, int n, Row& stack) {
  int top = -1, i = 0;
  for (int j=0; j<n; ++j) {
    STEP(soAim,j,i,top,target[j]);
    while (top < 0 || stack[top] != target[j]) {
      if (i == n) {
        STEP(soFail,j,i,top,stack[top]);
        return 0;
      }
      stack[++top] = input[i++];
      STEP(soPush,j,i,top,stack[top]);
    }
    STEP(soMatch,j,i,top,stack[top]);
    --top;
    STEP(soPop,j,i,top,target[j]);
  }
  STEP(soPass,n,i,top,0);
  return 1;
}
// @end

// @core iterPre
// 结点从 1 编号，0 为空指针。top 表示栈中元素个数。
int PreOrder(int root, const Row& left, const Row& right, Row& stack, Row& out) {
  int p = root, top = 0, count = 0;
  while (p || top) {
    STEP(iLoop,p,top,0,count);
    if (p) {
      out[count++] = p;
      STEP(iVisit,p,top,0,count);
      stack[top++] = p;
      STEP(iPush,p,top,0,count);
      STEP(iLeft,p,top,0,left[p]);
      p = left[p];
    } else {
      p = stack[--top];
      STEP(iPop,p,top,0,count);
      STEP(iRight,p,top,0,right[p]);
      p = right[p];
    }
  }
  STEP(iEnd,0,top,0,count);
  return count;
}
// @end

// @core iterIn
// 先把左侧路径压栈，回到结点时再访问。
int InOrder(int root, const Row& left, const Row& right, Row& stack, Row& out) {
  int p = root, top = 0, count = 0;
  while (p || top) {
    STEP(iLoop,p,top,0,count);
    if (p) {
      stack[top++] = p;
      STEP(iPush,p,top,0,count);
      STEP(iLeft,p,top,0,left[p]);
      p = left[p];
    } else {
      p = stack[--top];
      STEP(iPop,p,top,0,count);
      out[count++] = p;
      STEP(iVisit,p,top,0,count);
      STEP(iRight,p,top,0,right[p]);
      p = right[p];
    }
  }
  STEP(iEnd,0,top,0,count);
  return count;
}
// @end

// @core iterPost
// last 记录最近访问的结点。查看栈顶时先不弹出。
int PostOrder(int root, const Row& left, const Row& right, Row& stack, Row& out) {
  int p = root, last = 0, top = 0, count = 0;
  while (p || top) {
    STEP(iLoop,p,top,last,count);
    if (p) {
      stack[top++] = p;
      STEP(iPush,p,top,last,count);
      STEP(iLeft,p,top,last,left[p]);
      p = left[p];
    } else {
      p = stack[top-1];
      STEP(iPeek,p,top,last,right[p]);
      if (right[p] && right[p] != last) {
        STEP(iRight,p,top,last,right[p]);
        p = right[p];
      } else {
        --top;
        STEP(iPop,p,top,last,count);
        out[count++] = p;
        STEP(iVisit,p,top,last,count);
        last = p;
        STEP(iMark,p,top,last,count);
        p = 0;
        STEP(iBack,0,top,last,count);
      }
    }
  }
  STEP(iEnd,0,top,last,count);
  return count;
}
// @end

// @core toBinary
// parent[i] < i，根的双亲为 0。tail[0] 记录上一个根。
int ToBinary(int n, const Row& parent, Row& left, Row& right) {
  Row tail = {0};
  for (int i=1; i<=n; ++i) {
    int p = parent[i];
    STEP(fRead,i,p,tail[p],0);
    left[i] = right[i] = 0;
    if (tail[p]) {
      right[tail[p]] = i;
      STEP(fRight,i,p,tail[p],0);
    } else if (p) {
      left[p] = i;
      STEP(fLeft,i,p,p,0);
    } else {
      STEP(fRoot,i,p,0,0);
      tail[0] = i;
      continue;
    }
    tail[p] = i;
    STEP(fTail,i,p,i,0);
  }
  STEP(fEnd,n,0,0,0);
  return 1;
}
// @end

// @core toForest
// 根为 1，双亲排在孩子之前。父编号 0 表示森林中的根。
int ToForest(int n, const Row& left, const Row& right, Row& parent) {
  int roots = 1;
  parent[1] = 0;
  STEP(bRoot,1,0,0,roots);
  for (int p=1; p<=n; ++p) {
    int l = left[p], r = right[p];
    if (l) {
      STEP(bReadL,l,p,p,roots);
      parent[l] = p;
      STEP(bChild,l,p,p,roots);
    }
    if (r) {
      STEP(bReadR,r,parent[p],p,roots);
      parent[r] = parent[p];
      STEP(bSibling,r,parent[p],p,roots);
      if (!parent[r]) {
        ++roots;
        STEP(bRootNext,r,0,p,roots);
      }
    }
  }
  STEP(bEnd,n,0,0,roots);
  return roots;
}
// @end

// @core adjMatrix
// 顶点从 0 编号，按行存储 n × n 的矩阵。
int AdjMatrix(int n, int m, int directed, const Row& from, const Row& to,
              Row& adj) {
  for (int i=0; i<n*n; ++i) adj[i] = 0;
  STEP(gsStart,-1,-1,-1,0);
  for (int e=0; e<m; ++e) {
    int u = from[e], v = to[e];
    STEP(gsEdge,e,u,v,0);
    adj[u*n+v] = 1;
    STEP(gsCell,e,u,v,0);
    if (!directed) {
      adj[v*n+u] = 1;
      STEP(gsMirror,e,u,v,0);
    }
  }
  STEP(gsEnd,m,-1,-1,0);
  return directed ? m : 2*m;
}
// @end

// @core adjList
// firstarc 与 nextarc 存结点编号，0 表示空指针。
int AdjList(int n, int m, int directed, const Row& from, const Row& to,
            Row& firstarc, Row& adjvex, Row& nextarc) {
  int count = 0;
  for (int i=0; i<n; ++i) firstarc[i] = 0;
  STEP(gsStart,-1,-1,-1,0);
  for (int e=0; e<m; ++e) {
    int u = from[e], v = to[e];
    STEP(gsEdge,e,u,v,count);
    for (int k=0; k<(directed ? 1 : 2); ++k) {
      int a = k ? v : u, b = k ? u : v;
      int p = ++count;
      adjvex[p] = b;
      STEP(gsAdj,e,a,b,p);
      nextarc[p] = firstarc[a];
      STEP(gsNext,e,a,b,p);
      firstarc[a] = p;
      STEP(gsHead,e,a,b,p);
    }
  }
  STEP(gsEnd,m,-1,-1,count);
  return count;
}
// @end

// @core orthogonal
// 有向图。指针用弧结点编号表示，0 为空。
int OrthogonalList(int n, int m, const Row& from, const Row& to,
                   Row& firstout, Row& firstin, Row& tailvex, Row& headvex,
                   Row& tlink, Row& hlink) {
  for (int i=0; i<n; ++i) firstout[i] = firstin[i] = 0;
  STEP(gsStart,-1,-1,-1,0);
  for (int e=0; e<m; ++e) {
    int u = from[e], v = to[e];
    STEP(gsEdge,e,u,v,e);
    int p = e+1;
    tailvex[p] = u; headvex[p] = v;
    STEP(gsNode,e,u,v,p);
    tlink[p] = firstout[u];
    STEP(gsLinkA,e,u,v,p);
    firstout[u] = p;
    STEP(gsHeadA,e,u,v,p);
    hlink[p] = firstin[v];
    STEP(gsLinkB,e,u,v,p);
    firstin[v] = p;
    STEP(gsHeadB,e,u,v,p);
  }
  STEP(gsEnd,m,-1,-1,m);
  return m;
}
// @end

// @core multiList
// 无向图。一条边只分配一个结点，两端各有一条后继链。
int AdjMultiList(int n, int m, const Row& from, const Row& to,
                 Row& firstedge, Row& ivex, Row& jvex, Row& ilink, Row& jlink) {
  for (int i=0; i<n; ++i) firstedge[i] = 0;
  STEP(gsStart,-1,-1,-1,0);
  for (int e=0; e<m; ++e) {
    int u = from[e], v = to[e];
    STEP(gsEdge,e,u,v,e);
    int p = e+1;
    ivex[p] = u; jvex[p] = v;
    STEP(gsNode,e,u,v,p);
    ilink[p] = firstedge[u];
    STEP(gsLinkA,e,u,v,p);
    firstedge[u] = p;
    STEP(gsHeadA,e,u,v,p);
    jlink[p] = firstedge[v];
    STEP(gsLinkB,e,u,v,p);
    firstedge[v] = p;
    STEP(gsHeadB,e,u,v,p);
  }
  STEP(gsEnd,m,-1,-1,m);
  return m;
}
// @end

// @core weightedMatrix
int WeightedMatrix(int n, int m, int directed, const Row& from,
                   const Row& to, const Row& weight, Row& adj) {
  const int INF = 1000000;
  for (int i=0; i<n*n; ++i)
    adj[i] = i/n == i%n ? 0 : INF;
  STEP(gsStart,-1,-1,-1,0);
  for (int e=0; e<m; ++e) {
    int u = from[e], v = to[e];
    STEP(gsEdge,e,u,v,0);
    adj[u*n+v] = weight[e];
    STEP(gsCell,e,u,v,0);
    if (!directed) {
      adj[v*n+u] = weight[e];
      STEP(gsMirror,e,u,v,0);
    }
  }
  STEP(gsEnd,m,-1,-1,0);
  return directed ? m : 2*m;
}
// @end

// @core weightedList
int WeightedList(int n, int m, int directed, const Row& from,
                 const Row& to, const Row& weight, Row& firstarc,
                 Row& adjvex, Row& cost, Row& nextarc) {
  int count = 0;
  for (int i=0; i<n; ++i) firstarc[i] = 0;
  STEP(gsStart,-1,-1,-1,0);
  for (int e=0; e<m; ++e) {
    int u = from[e], v = to[e];
    STEP(gsEdge,e,u,v,count);
    for (int k=0; k<(directed ? 1 : 2); ++k) {
      int a = k ? v : u, b = k ? u : v;
      int p = ++count;
      adjvex[p] = b;
      STEP(gsAdj,e,a,b,p);
      cost[p] = weight[e];
      STEP(gsWeight,e,a,b,p);
      nextarc[p] = firstarc[a];
      STEP(gsNext,e,a,b,p);
      firstarc[a] = p;
      STEP(gsHead,e,a,b,p);
    }
  }
  STEP(gsEnd,m,-1,-1,count);
  return count;
}
// @end

// @core bfsPath
int BFSMinDistance(const Row& edge, int n, int source,
                   Row& dist, Row& prev, Row& queue) {
  for (int v=0; v<n; ++v) dist[v] = prev[v] = -1;
  int head = 0, tail = 0;
  dist[source] = 0;
  queue[tail++] = source;
  STEP(bpInit,source,-1,head,tail);
  while (head < tail) {
    int u = queue[head++];
    STEP(bpTake,u,-1,head,tail);
    for (int v=0; v<n; ++v) {
      if (!edge[u*n+v]) continue;
      STEP(bpTest,u,v,head,tail);
      if (dist[v] != -1) continue;
      dist[v] = dist[u] + 1;
      prev[v] = u;
      STEP(bpSet,u,v,head,tail);
      queue[tail++] = v;
      STEP(bpPush,u,v,head,tail);
    }
  }
  STEP(bpEnd,-1,-1,head,tail);
  return tail;
}
// @end

// @core components
void MarkComponent(const Row& edge, int n, int u, int id, Row& group) {
  group[u] = id;
  STEP(ccVisit,u,-1,id,0);
  for (int v=0; v<n; ++v) {
    if (!edge[u*n+v]) continue;
    STEP(ccTest,u,v,id,0);
    if (!group[v]) MarkComponent(edge,n,v,id,group);
  }
  STEP(ccExit,u,-1,id,0);
  return;
}

int Components(const Row& edge, int n, Row& group) {
  int count = 0;
  for (int u=0; u<n; ++u) group[u] = 0;
  STEP(ccInit,-1,-1,0,0);
  for (int u=0; u<n; ++u) {
    if (group[u]) continue;
    ++count;
    STEP(ccRoot,u,-1,count,0);
    MarkComponent(edge,n,u,count,group);
  }
  STEP(ccEnd,-1,-1,count,0);
  return count;
}
// @end

// @core scc
// dfn 为发现次序。已访问且未归组的顶点仍在栈内。
void Tarjan(const Row& edge, int n, int u, Row& dfn, Row& low,
            Row& group, Row& stack, int *top, int *clock, int *count) {
  dfn[u] = low[u] = ++*clock;
  stack[(*top)++] = u;
  STEP(scEnter,u,-1,*top,*count);
  for (int v=0; v<n; ++v) {
    if (!edge[u*n+v]) continue;
    STEP(scTest,u,v,*top,*count);
    if (!dfn[v]) {
      Tarjan(edge,n,v,dfn,low,group,stack,top,clock,count);
      if (low[v] < low[u]) low[u] = low[v];
      STEP(scBack,u,v,*top,*count);
    } else if (!group[v]) {
      if (dfn[v] < low[u]) low[u] = dfn[v];
      STEP(scLink,u,v,*top,*count);
    }
  }
  STEP(scCheck,u,-1,*top,*count);
  if (low[u] == dfn[u]) {
    ++*count;
    int v;
    do {
      v = stack[--*top];
      group[v] = *count;
      STEP(scPop,u,v,*top,*count);
    } while (v != u);
  }
}

int StrongComponents(const Row& edge, int n, Row& dfn, Row& low,
                     Row& group, Row& stack) {
  int clock = 0, top = 0, count = 0;
  for (int u=0; u<n; ++u) dfn[u] = low[u] = group[u] = 0;
  STEP(scInit,-1,-1,0,0);
  for (int u=0; u<n; ++u)
    if (!dfn[u])
      Tarjan(edge,n,u,dfn,low,group,stack,&top,&clock,&count);
  STEP(scEnd,-1,-1,0,count);
  return count;
}
// @end

// @core cycle
// 0 未访问，1 在当前路径上，2 已退出。
int CycleDFS(const Row& edge, int n, int directed, int u,
             int parent, Row& color, Row& path, int depth) {
  path[depth] = u;
  color[u] = 1;
  STEP(cyEnter,u,parent,depth,0);
  for (int v=0; v<n; ++v) {
    if (!edge[u*n+v]) continue;
    STEP(cyTest,u,v,depth,parent);
    if (!directed && v == parent) continue;
    if (color[v] == 1) {
      STEP(cyFound,u,v,depth,0);
      return 1;
    }
    if (!color[v] && CycleDFS(edge,n,directed,v,u,color,path,depth+1))
      return 1;
  }
  color[u] = 2;
  STEP(cyExit,u,parent,depth,0);
  return 0;
}

int HasCycle(const Row& edge, int n, int directed, Row& color, Row& path) {
  for (int u=0; u<n; ++u) color[u] = 0;
  STEP(cyInit,-1,-1,0,0);
  for (int u=0; u<n; ++u)
    if (!color[u] && CycleDFS(edge,n,directed,u,-1,color,path,0))
      return 1;
  STEP(cyEnd,-1,-1,0,0);
  return 0;
}
// @end

// @core cuts
void CutDFS(const Row& edge, int n, int u, int parent,
            Row& dfn, Row& low, Row& cut, Row& bridge, int *clock) {
  int children = 0;
  dfn[u] = low[u] = ++*clock;
  STEP(ctEnter,u,parent,children,0);
  for (int v=0; v<n; ++v) {
    if (!edge[u*n+v] || v == parent) continue;
    if (!dfn[v]) {
      ++children;
      STEP(ctDown,u,v,children,parent);
      CutDFS(edge,n,v,u,dfn,low,cut,bridge,clock);
      if (low[v] < low[u]) low[u] = low[v];
      STEP(ctBack,u,v,children,parent);
      if (parent != -1 && low[v] >= dfn[u]) {
        cut[u] = 1;
        STEP(ctPoint,u,v,children,parent);
      }
      if (low[v] > dfn[u]) {
        bridge[u*n+v] = bridge[v*n+u] = 1;
        STEP(ctBridge,u,v,children,parent);
      }
    } else {
      if (dfn[v] < low[u]) low[u] = dfn[v];
      STEP(ctLink,u,v,children,parent);
    }
  }
  if (parent == -1 && children >= 2) cut[u] = 1;
  STEP(ctExit,u,parent,children,0);
}

int FindCuts(const Row& edge, int n, Row& dfn, Row& low,
             Row& cut, Row& bridge) {
  int clock = 0;
  for (int i=0; i<n*n; ++i) bridge[i] = 0;
  for (int i=0; i<n; ++i) dfn[i] = low[i] = cut[i] = 0;
  STEP(ctInit,-1,-1,0,0);
  for (int u=0; u<n; ++u)
    if (!dfn[u]) CutDFS(edge,n,u,-1,dfn,low,cut,bridge,&clock);
  STEP(ctEnd,-1,-1,0,0);
  return clock;
}
// @end

// 快照中的编号取自同一结点池，空指针记作 -1。
#ifdef __wasm__
static LinkNode *labBase;
static int labSize;
#define SNAP(tag,a,b,c,d) do { \
  captureList(labBase,labSize,labSize-1); \
  STEP(tag,nodeIndex(labBase,a),nodeIndex(labBase,b),nodeIndex(labBase,c),nodeIndex(labBase,d)); \
} while (0)
#else
#define SNAP(tag,a,b,c,d) ((void)0)
#endif

// @core reverseList
LinkNode *ReverseList(LinkNode *head) {
  LinkNode *prev = 0, *cur = head;
  SNAP(rvInit,prev,cur,0,0);
  while (cur) {
    LinkNode *next = cur->next;
    SNAP(rvSave,prev,cur,next,0);
    cur->next = prev;
    SNAP(rvTurn,prev,cur,next,0);
    prev = cur;
    SNAP(rvHead,prev,cur,next,0);
    cur = next;
    SNAP(rvMove,prev,cur,0,0);
  }
  SNAP(rvEnd,prev,cur,0,0);
  return prev;
}
// @end

// @core mergeLists
// head 为结果链的头结点，a、b 指向两个有序表的首元结点。
LinkNode *MergeList(LinkNode *a, LinkNode *b, LinkNode *head) {
  LinkNode *tail = head;
  SNAP(mgInit,a,b,tail,0);
  while (a && b) {
    LinkNode *p;
    SNAP(mgCompare,a,b,tail,0);
    if (a->data <= b->data) {
      p = a;
      a = a->next;
      SNAP(mgA,a,b,tail,p);
    } else {
      p = b;
      b = b->next;
      SNAP(mgB,a,b,tail,p);
    }
    p->next = 0;
    tail->next = p;
    SNAP(mgLink,a,b,tail,p);
    tail = p;
    SNAP(mgTail,a,b,tail,0);
  }
  SNAP(mgRest,a,b,tail,0);
  tail->next = a ? a : b;
  SNAP(mgEnd,0,0,tail,0);
  return head->next;
}
// @end

// @core listMiddle
// right 为 1 时，偶数长度取靠右的中点。
LinkNode *Middle(LinkNode *head, int right) {
  LinkNode *slow = head;
  LinkNode *fast = right || !head ? head : head->next;
  SNAP(mdInit,slow,fast,0,0);
  while (fast && fast->next) {
    slow = slow->next;
    SNAP(mdSlow,slow,fast,0,0);
    fast = fast->next->next;
    SNAP(mdFast,slow,fast,0,0);
  }
  SNAP(mdEnd,slow,fast,0,0);
  return slow;
}
// @end

// @core listCycle
LinkNode *CycleEntry(LinkNode *head) {
  LinkNode *slow = head, *fast = head;
  SNAP(lcInit,slow,fast,0,0);
  while (fast && fast->next) {
    slow = slow->next;
    SNAP(lcSlow,slow,fast,0,0);
    fast = fast->next->next;
    SNAP(lcFast,slow,fast,0,0);
    if (slow != fast) continue;
    SNAP(lcMeet,slow,fast,0,0);
    slow = head;
    SNAP(lcReset,slow,fast,0,0);
    while (slow != fast) {
      slow = slow->next;
      fast = fast->next;
      SNAP(lcWalk,slow,fast,0,0);
    }
    SNAP(lcEntry,slow,fast,0,0);
    return slow;
  }
  SNAP(lcNone,slow,fast,0,0);
  return 0;
}
// @end

static int PointerLesson(int id, int n, int m, int mode) {
  if (n<0 || n>16 || m<0 || m>16 || (id==42 && m>n)) return -1;
  LinkNode pool[33] = {{0,0}};
  int total = n + (id==40 ? m : 0);
  for (int i=1; i<=total; ++i) {
    pool[i].data = i<=n ? r[0][i-1] : r[1][i-n-1];
    pool[i].next = i==n || i==total ? 0 : &pool[i+1];
    if (id==40 && i>1 && i!=n+1 && pool[i-1].data>pool[i].data) return -1;
  }
#ifdef __wasm__
  labBase = pool;
  labSize = total+1;
#endif
  LinkNode *head = n ? &pool[1] : 0;
  if (id==39) head = ReverseList(head);
  if (id==40) head = MergeList(head,m ? &pool[n+1] : 0,pool);
  if (id==41) head = Middle(head,mode);
  if (id==42) {
    if (m) pool[n].next = &pool[m];
    head = CycleEntry(head);
  }
  if (id>=41) return head ? (int)(head-pool) : 0;
  int len=0;
  while (head && len<total) {
    r[6][len++] = (int)(head-pool);
    head = head->next;
  }
  return !head && len==total ? len : -1;
}

// @core substring
// 下标从 1 开始，串中每一项是一个 Unicode 码点。
int SubString(const Row& s, int n, int pos, int len, Row& out) {
  if (pos<1 || len<0 || pos>n+1 || len>n-pos+1) return -1;
  STEP(stRange,pos,len,0,0);
  for (int k=1; k<=len; ++k) {
    out[k] = s[pos+k-1];
    STEP(stTake,pos+k-1,0,k,0);
  }
  STEP(stDone,0,0,len,0);
  return len;
}
// @end

// @core concat
int Concat(const Row& s, int n, const Row& t, int m, Row& out) {
  int k = 0;
  STEP(stInit,0,0,k,0);
  for (int i=1; i<=n; ++i) {
    out[++k] = s[i];
    STEP(stLeft,i,0,k,0);
  }
  for (int j=1; j<=m; ++j) {
    out[++k] = t[j];
    STEP(stRight,0,j,k,0);
  }
  STEP(stDone,0,0,k,0);
  return k;
}
// @end

// @core replace
// 从左向右替换所有不重叠的匹配，out[1..255] 存放结果。
int Replace(const Row& s, int n, const Row& t, int m,
            const Row& v, int len, Row& out) {
  if (m==0) return -1;
  int i = 1, k = 0;
  STEP(stInit,i,0,k,0);
  while (i<=n) {
    int j = 1;
    while (j<=m && i+j-1<=n) {
      STEP(stCheck,i,j,k,0);
      if (s[i+j-1]!=t[j]) break;
      ++j;
    }
    if (j>m) {
      STEP(stMatch,i,m,k,0);
      if (k+len>255) return -1;
      for (int p=1; p<=len; ++p) {
        out[++k] = v[p];
        STEP(stPut,i,m,k,p);
      }
      i += m;
      STEP(stSkip,i,0,k,0);
    } else {
      if (k==255) return -1;
      out[++k] = s[i];
      STEP(stKeep,i,j,k,0);
      ++i;
    }
  }
  STEP(stDone,0,0,k,0);
  return k;
}
// @end

// @core sparseAdd
// 按行、列递增的三元组。每项连续保存行号、列号和值。
int SparseAdd(const Row& a, int na, const Row& b, int nb, Row& c) {
  int i = 0, j = 0, k = 0;
  STEP(saInit,i,j,k,0);
  while (i<na || j<nb) {
    int p = 3*i, q = 3*j;
    STEP(saCmp,i,j,k,0);
    int x, y, val;
    if (j==nb || (i<na && (a[p]<b[q] ||
        (a[p]==b[q] && a[p+1]<b[q+1])))) {
      x = a[p]; y = a[p+1]; val = a[p+2];
      STEP(saA,i,j,k,val);
      ++i;
    } else if (i==na || b[q]<a[p] ||
               (b[q]==a[p] && b[q+1]<a[p+1])) {
      x = b[q]; y = b[q+1]; val = b[q+2];
      STEP(saB,i,j,k,val);
      ++j;
    } else {
      x = a[p]; y = a[p+1]; val = a[p+2] + b[q+2];
      STEP(saSum,i,j,k,val);
      ++i; ++j;
    }
    STEP(saTest,x,y,k,val);
    if (!val) continue;
    c[3*k] = x; c[3*k+1] = y; c[3*k+2] = val;
    ++k;
    STEP(saWrite,x,y,k,val);
  }
  STEP(saDone,i,j,k,0);
  return k;
}
// @end

// @core sparseMul
// A、B 为行序三元组。ra、rb 记录各行在三元组表中的起点。
int SparseMultiply(const Row& a, const Row& ra, const Row& b,
                   const Row& rb, int rows, int cols, Row& c, Row& sum) {
  int k = 0;
  STEP(smInit,0,0,k,0);
  for (int i=1; i<=rows; ++i) {
    for (int j=1; j<=cols; ++j) sum[j] = 0;
    STEP(smRow,i,0,k,0);
    for (int p=ra[i]; p<ra[i+1]; ++p) {
      int t = a[3*p+1];
      STEP(smSelect,i,p,k,t);
      for (int q=rb[t]; q<rb[t+1]; ++q) {
        int j = b[3*q+1];
        sum[j] += a[3*p+2] * b[3*q+2];
        STEP(smProduct,p,q,k,sum[j]);
      }
    }
    for (int j=1; j<=cols; ++j) {
      STEP(smTest,i,j,k,sum[j]);
      if (sum[j]==0) continue;
      c[3*k] = i; c[3*k+1] = j; c[3*k+2] = sum[j];
      ++k;
      STEP(smWrite,i,j,k,sum[j]);
    }
  }
  STEP(smDone,0,0,k,0);
  return k;
}
// @end

static int CompressRows(const Row& src,int n,int m,Row& triples,Row& start) {
  int t=0;
  for (int i=1;i<=n;++i) {
    start[i]=t;
    for (int j=1;j<=m;++j) {
      int x=src[(i-1)*m+j-1];
      if (x < -999 || x > 999) return -1;
      if (!x) continue;
      triples[3*t]=i; triples[3*t+1]=j; triples[3*t+2]=x;
      ++t;
    }
  }
  start[n+1]=t;
  return t;
}

// @core treeStats
// T 从 1 开始，0 表示空。队列只保存非空结点的下标。
int TreeStats(const Row& T, int n, Row& Q, Row& stats) {
  int front = 0, rear = 0, height = 0, width = 0, count = 0;
  if (n && T[1]) Q[rear++] = 1;
  STEP(tsInit,front,rear,0,0);
  while (front < rear) {
    int size = rear - front;
    ++height;
    if (size > width) width = size;
    STEP(tsLevel,height,width,size,count);
    for (int k = 0; k < size; ++k) {
      int i = Q[front++];
      ++count;
      STEP(tsVisit,i,front,rear,count);
      for (int j = 2*i; j <= 2*i+1; ++j) {
        if (j <= n && T[j]) {
          Q[rear++] = j;
          STEP(tsPush,j,front,rear,i);
        }
      }
    }
  }
  stats[0] = height; stats[1] = width; stats[2] = count;
  STEP(tsDone,height,width,count,0);
  return count;
}
// @end

// @core isComplete
// 根在 T[1]，0 表示空位。
int IsComplete(const Row& T, int n) {
  int gap = 0;
  STEP(tcInit,n,0,0,0);
  for (int i = 1; i <= n; ++i) {
    STEP(tcRead,i,gap,0,0);
    if (!T[i]) {
      if (!gap) gap = i;
      STEP(tcGap,i,gap,0,0);
    } else if (gap) {
      STEP(tcFail,i,gap,0,0);
      return 0;
    }
  }
  STEP(tcDone,n,gap,0,0);
  return 1;
}
// @end

// @core commonAncestor
// p、q 为两个已有结点的层序下标，根的下标为 1。
int CommonAncestor(int p, int q) {
  STEP(caInit,p,q,0,0);
  while (p != q) {
    STEP(caCompare,p,q,0,0);
    if (p > q) {
      p /= 2;
      STEP(caLeft,p,q,0,0);
    } else {
      q /= 2;
      STEP(caRight,p,q,0,0);
    }
  }
  STEP(caDone,p,q,0,0);
  return p;
}
// @end

// @core treeSimilar
// 两棵树用相同的层序下标，0 表示空，缺失的尾项视为空位。
int Similar(const Row& A, int n, const Row& B, int m) {
  int end = n > m ? n : m;
  STEP(simInit,n,m,0,0);
  for (int i = 1; i <= end; ++i) {
    int x = i <= n && A[i];
    int y = i <= m && B[i];
    STEP(simRead,i,x,y,0);
    if (x != y) {
      STEP(simFail,i,x,y,0);
      return 0;
    }
  }
  STEP(simDone,end,0,0,0);
  return 1;
}
// @end

// @core mstUnique
// tree 表示已选最小生成树，w 中 1000000 表示无边。
int UniqueMST(const Row& w, const Row& tree, int n, int count, Row& parent) {
  STEP(muInit,n,count,0,0);
  if (count != n-1) {
    STEP(muForest,count,n,0,0);
    return -1;
  }
  for (int a = 0; a < n; ++a)
    for (int b = a+1; b < n; ++b) {
      if (tree[a*n+b] || w[a*n+b] == 1000000) continue;
      STEP(muChord,a,b,0,0);
      int queue[12], head = 0, tail = 0;
      for (int i = 0; i < n; ++i) parent[i] = -1;
      parent[a] = a;
      queue[tail++] = a;
      while (head < tail && parent[b] < 0) {
        int u = queue[head++];
        for (int v = 0; v < n; ++v)
          if (tree[u*n+v] && parent[v] < 0) {
            parent[v] = u;
            queue[tail++] = v;
          }
      }
      if (parent[b] < 0) return -1;
      int x = b;
      for (int v = b; v != a; v = parent[v]) {
        if (w[v*n+parent[v]] > w[x*n+parent[x]]) x = v;
        STEP(muPath,a,b,v,x);
      }
      STEP(muTest,a,b,x,parent[x]);
      if (w[a*n+b] == w[x*n+parent[x]]) {
        STEP(muSwap,a,b,x,parent[x]);
        return 0;
      }
    }
  STEP(muDone,0,0,0,0);
  return 1;
}
// @end

// @core bellmanFord
int BellmanFord(int n, int m, int source, const Row& from, const Row& to,
                const Row& w, Row& dist, Row& prev, Row& bad) {
  const int INF = 1000000;
  for (int v = 0; v < n; ++v) {
    dist[v] = INF;
    prev[v] = -1;
    bad[v] = 0;
  }
  dist[source] = 0;
  STEP(bfInit,source,0,0,0);
  for (int pass = 1; pass < n; ++pass) {
    int changed = 0;
    STEP(bfPass,pass,0,0,0);
    for (int i = 0; i < m; ++i) {
      int u = from[i], v = to[i];
      STEP(bfTry,i,u,v,pass);
      if (dist[u] == INF || dist[u]+w[i] >= dist[v]) continue;
      dist[v] = dist[u]+w[i];
      prev[v] = u;
      STEP(bfSet,i,u,v,pass);
      changed = 1;
    }
    if (!changed) {
      STEP(bfStop,pass,0,0,0);
      break;
    }
  }
  int found = 0;
  STEP(bfCheck,0,0,0,0);
  for (int i = 0; i < m; ++i) {
    int u = from[i], v = to[i];
    if (dist[u] != INF && dist[u]+w[i] < dist[v]) {
      found = bad[v] = 1;
      STEP(bfCycle,i,u,v,0);
    }
  }
  for (int pass = 1; found && pass < n; ++pass) {
    int changed = 0;
    for (int i = 0; i < m; ++i)
      if (bad[from[i]] && !bad[to[i]]) {
        bad[to[i]] = changed = 1;
        STEP(bfSpread,i,from[i],to[i],pass);
      }
    if (!changed) break;
  }
  STEP(bfDone,found,0,0,0);
  return !found;
}
// @end

// @core euler
// 返回途经顶点数，0 表示不存在欧拉路径。out 按退栈顺序保存。
int Euler(const Row& edge, int n, int directed, Row& stack, Row& out,
          Row& used, Row& deg, Row& in) {
  int m = 0, first = -1, start = -1, plus = 0, minus = 0, odd = 0;
  for (int u = 0; u < n; ++u) {
    deg[u] = in[u] = 0;
    for (int v = 0; v < n; ++v) {
      deg[u] += edge[u*n+v];
      in[u] += edge[v*n+u];
      used[u*n+v] = 0;
    }
    m += deg[u];
    if (deg[u] && first < 0) first = u;
  }
  if (!directed) m /= 2;
  STEP(euInit,m,0,0,0);
  for (int u = 0; u < n; ++u) {
    if (directed) {
      int diff = deg[u]-in[u];
      if (diff == 1) { ++plus; start = u; }
      else if (diff == -1) ++minus;
      else if (diff) {
        STEP(euDiff,u,diff,0,0);
        return 0;
      }
    } else if (deg[u]%2) {
      if (!odd) start = u;
      ++odd;
    }
  }
  if (directed ? (plus != minus || plus > 1) : (odd != 0 && odd != 2)) {
    STEP(euFail,odd,plus,minus,0);
    return 0;
  }
  if (start < 0) start = first < 0 ? 0 : first;
  int top = 0, size = 0, next[12] = {0};
  stack[top++] = start;
  STEP(euStart,start,top,0,0);
  while (top) {
    int u = stack[top-1];
    while (next[u] < n && (!edge[u*n+next[u]] || used[u*n+next[u]])) ++next[u];
    if (next[u] < n) {
      int v = next[u]++;
      used[u*n+v] = 1;
      if (!directed) used[v*n+u] = 1;
      stack[top++] = v;
      STEP(euPush,u,v,top,size);
    } else {
      --top;
      out[size++] = u;
      STEP(euPop,u,0,top,size);
    }
  }
  if (size != m+1) {
    STEP(euSplit,size,m,0,0);
    return 0;
  }
  STEP(euDone,size,out[0],start,0);
  return size;
}
// @end

// @core closure
void Warshall(Row& reach, int n, int reflexive) {
  if (reflexive)
    for (int i = 0; i < n; ++i) reach[i*n+i] = 1;
  STEP(wInit,reflexive,0,0,0);
  for (int k = 0; k < n; ++k) {
    STEP(wPass,k,0,0,0);
    for (int i = 0; i < n; ++i) {
      if (!reach[i*n+k]) continue;
      for (int j = 0; j < n; ++j) {
        if (reach[k*n+j] && !reach[i*n+j]) {
          reach[i*n+j] = 1;
          STEP(wAdd,k,i,j,0);
        }
      }
    }
  }
  STEP(wDone,n,0,0,0);
  return;
}
// @end

// @core exprBuild
// 顺序 0/1/2 为前、中、后缀。负数代表操作数，下标从 1 开始。
// Priority 对乘除返回 2，对加减返回 1。
int JoinExpr(int p, int reverse, Row& roots, int top, Row& left, Row& right) {
  left[p] = roots[top - 2 + reverse];
  right[p] = roots[top - 1 - reverse];
  roots[top - 2] = p;
  return top - 1;
}

int BuildExpr(const Row& token, int n, int order, Row& roots, Row& ops,
              Row& left, Row& right) {
  int top = 0, q = 0, need = 1;
  for (int i = 1; i <= n + (order == 1); ++i) {
    int p = order == 0 ? n + 1 - i : i;
    int c = i <= n ? token[p] : '#';
    if (order == 1 && need != (c < 0 || c == '(')) return -1;
    if (c < 0) {
      left[p] = right[p] = 0;
      roots[top++] = p;
      STEP(exLeaf,p,top,q,p);
      need = 0;
    } else if (order != 1) {
      if (top < 2) return -1;
      top = JoinExpr(p, order == 0, roots, top, left, right);
      STEP(exMerge,p,top,q,p);
    } else if (c == '(') {
      ops[q++] = p;
      STEP(exOpen,p,top,q,p);
    } else {
      while (q && token[ops[q-1]] != '(' &&
             (c == ')' || c == '#' || Priority(token[ops[q-1]]) >= Priority(c))) {
        if (top < 2) return -1;
        int op = ops[--q];
        top = JoinExpr(op, 0, roots, top, left, right);
        STEP(exReduce,p,top,q,op);
      }
      if (c == ')') {
        if (!q) return -1;
        --q;
        STEP(exPair,p,top,q,0);
      } else if (c != '#') {
        need = 1;
        ops[q++] = p;
        STEP(exPush,p,top,q,p);
      }
    }
  }
  if (top != 1 || q) return -1;
  STEP(exRoot,roots[0],top,q,roots[0]);
  return roots[0];
}
// @end

// @core exprWalk
// 中序 1，后序 2。输出结点编号，-1 和 -2 分别表示左右括号。
// Priority 对乘除返回 2，对加减返回 1。
int WalkExpr(int p, int parent, int isRight, int order, const Row& token,
             const Row& left, const Row& right, Row& out, int k) {
  if (!p) return k;
  STEP(xEnter,p,k,order,parent);
  int wrap = order == 1 && parent && token[p] > 0 &&
      (Priority(token[p]) < Priority(token[parent]) ||
       (isRight && Priority(token[p]) == Priority(token[parent])));
  if (wrap) {
    out[k++] = -1;
    STEP(xOpen,p,k,order,parent);
  }
  k = WalkExpr(left[p], p, 0, order, token, left, right, out, k);
  if (order == 1) {
    out[k++] = p;
    STEP(xIn,p,k,order,parent);
  }
  k = WalkExpr(right[p], p, 1, order, token, left, right, out, k);
  if (order == 2) {
    out[k++] = p;
    STEP(xPost,p,k,order,parent);
  }
  if (wrap) {
    out[k++] = -2;
    STEP(xClose,p,k,order,parent);
  }
  STEP(xReturn,p,k,order,parent);
  return k;
}
// @end

// @core prefix
// 结点编号从 1 开始。out 保存前序访问的结点编号。
int Prefix(int root, const Row& left, const Row& right, Row& stack, Row& out) {
  int top = 0, count = 0;
  stack[top++] = root;
  STEP(pxInit,root,top,count,0);
  while (top) {
    int p = stack[--top];
    out[count++] = p;
    STEP(pxEmit,p,top,count,0);
    if (right[p]) {
      stack[top++] = right[p];
      STEP(pxRight,right[p],top,count,p);
    }
    if (left[p]) {
      stack[top++] = left[p];
      STEP(pxLeft,left[p],top,count,p);
    }
  }
  STEP(pxDone,0,top,count,0);
  return count;
}
// @end

// @core seqStack
// 1 入栈，2 出栈，3 读栈顶，4 清空，5 判空，6 判满。
int SeqStack(int m, const Row& op, const Row& value, int n,
             Row& data, Row& answer, Row& ok) {
  int top = -1;
  for (int i = 0; i < n; ++i) {
    ok[i] = 0;
    STEP(lsOp4,i,top,0,0);
    if (op[i] == 1) {
      if (top == m-1) {
        STEP(lsFull4,i,top,0,0);
        continue;
      }
      data[++top] = value[i];
      STEP(lsPut4,i,top,0,value[i]);
    } else if (op[i] == 4) {
      top = -1;
      STEP(lsClear4,i,top,0,0);
    } else if (op[i] >= 5) {
      answer[i] = op[i] == 5 ? top == -1 : top == m-1;
      STEP(lsTest4,i,top,0,answer[i]);
    } else {
      if (top == -1) {
        STEP(lsEmpty4,i,top,0,0);
        continue;
      }
      answer[i] = data[top];
      if (op[i] == 2) --top;
      STEP(lsGet4,i,top,0,answer[i]);
    }
    ok[i] = 1;
  }
  STEP(lsEnd4,n,top,0,0);
  return top+1;
}
// @end

// @core stackQueue
// 两个栈合计最多保存 m 项。1 入队，2 出队，3 读队头。
int StackQueue(int m, const Row& op, const Row& value, int n,
               Row& input, Row& output, Row& answer, Row& ok) {
  int a = 0, b = 0;
  for (int i = 0; i < n; ++i) {
    ok[i] = 0;
    STEP(sqBegin,i,a,b,0);
    if (op[i] == 1) {
      if (a+b == m) {
        STEP(sqFull,i,a,b,0);
        continue;
      }
      input[a++] = value[i];
      STEP(sqPut,i,a,b,value[i]);
    } else {
      if (b == 0) {
        while (a > 0) {
          output[b++] = input[--a];
          STEP(sqMove,i,a,b,output[b-1]);
        }
      }
      if (b == 0) {
        STEP(sqEmpty,i,a,b,0);
        continue;
      }
      answer[i] = output[b-1];
      if (op[i] == 2) --b;
      STEP(sqGet,i,a,b,answer[i]);
    }
    ok[i] = 1;
  }
  STEP(sqDone,n,a,b,0);
  return a+b;
}
// @end

// @core queueStack
// Q1、Q2 分别从 q[0]、q[m] 开始。每轮结束只有一个队列可能非空。
// 1 入栈，2 出栈，3 读栈顶。
int QueueStack(int m, const Row& op, const Row& value, int n,
               Row& q, Row& answer, Row& ok) {
  int active = 0, size = 0;
  for (int i = 0; i < n; ++i) {
    int a = active*m, b = (1-active)*m;
    ok[i] = 0;
    STEP(qsBegin,i,active,size,0);
    if (op[i] == 1) {
      if (size == m) {
        STEP(qsFull,i,active,size,0);
        continue;
      }
      q[a+size++] = value[i];
      STEP(qsPut,i,active,size,0);
    } else {
      if (size == 0) {
        STEP(qsEmpty,i,active,size,0);
        continue;
      }
      int head = 0, tail = 0;
      while (head < size-1) {
        q[b+tail++] = q[a+head++];
        STEP(qsMove,i,active,size,head);
      }
      answer[i] = q[a+head++];
      STEP(qsTake,i,active,size,head);
      if (op[i] == 3) {
        q[b+tail++] = answer[i];
        STEP(qsKeep,i,active,size,tail);
      }
      size = tail;
      active = 1-active;
      STEP(qsSwitch,i,active,size,0);
    }
    ok[i] = 1;
  }
  STEP(qsDone,n,active,size,0);
  return size;
}
// @end

// @core prefixEval
// op[i] 为 0 表示整数。逆向扫描，先出栈的是左操作数。
int EvalPrefix(const Row& value, const Row& op, int n, Row& stack) {
  int top = -1;
  for (int i = n-1; i >= 0; --i) {
    int c = op[i];
    STEP(epRead,i,top,0,0);
    if (!c) {
      stack[++top] = value[i];
      STEP(epPush,i,top,0,0);
      continue;
    }
    if (top < 1) {
      STEP(epShort,i,top,0,0);
      return 0;
    }
    long long a = stack[top--];
    STEP(epLeft,i,top,a,0);
    int b = stack[top--];
    STEP(epRight,i,top,a,b);
    if (c == '/' && b == 0) {
      STEP(epZero,i,top,a,b);
      return 0;
    }
    long long z = c == '+' ? a+b : c == '-' ? a-b :
                  c == '*' ? a*b : a/b;
    if (z < -2147483648LL || z > 2147483647LL) {
      STEP(epOverflow,i,top,a,b);
      return 0;
    }
    stack[++top] = (int)z;
    STEP(epResult,i,top,a,b);
  }
  STEP(epEnd,-1,top,0,0);
  return top == 0;
}
// @end

// @core infixEval
int Rank(int c) {
  return c == '*' || c == '/' ? 2 : 1;
}

// op[i] 为 0 表示整数。两个栈分别保存数值和运算符。
int EvalInfix(const Row& value, const Row& op, int n, Row& num, Row& ops) {
  int p = 0, q = 0, need = 1;
  for (int i = 0; i <= n; ++i) {
    int c = i == n ? '#' : op[i];
    STEP(eiRead,i,p,q,c);
    if (need != (!c || c == '(')) {
      STEP(eiSyntax,i,p,q,need);
      return 0;
    }
    if (!c) {
      num[p++] = value[i];
      STEP(eiValue,i,p,q,value[i]);
      need = 0;
      continue;
    }
    if (c == '(') {
      ops[q++] = c;
      STEP(eiPush,i,p,q,c);
      continue;
    }
    while (q && ops[q-1] != '(' &&
           (c == ')' || c == '#' || Rank(ops[q-1]) >= Rank(c))) {
      int x = ops[--q];
      STEP(eiOp,i,p,q,x);
      int b = num[--p];
      STEP(eiRight,i,p,q,b);
      long long a = num[--p];
      STEP(eiLeft,i,p,q,a);
      if (x == '/' && !b) {
        STEP(eiZero,i,p,q,0);
        return 0;
      }
      long long z = x == '+' ? a+b : x == '-' ? a-b :
                    x == '*' ? a*b : a/b;
      if (z < -2147483648LL || z > 2147483647LL) {
        STEP(eiOverflow,i,p,q,0);
        return 0;
      }
      num[p++] = (int)z;
      STEP(eiResult,i,p,q,(int)z);
    }
    if (c == ')') {
      if (!q) {
        STEP(eiNoLeft,i,p,q,0);
        return 0;
      }
      --q;
      STEP(eiClose,i,p,q,0);
    } else if (c == '#') {
      if (q) {
        STEP(eiNoRight,i,p,q,0);
        return 0;
      }
    } else {
      ops[q++] = c;
      STEP(eiWait,i,p,q,c);
      need = 1;
    }
  }
  STEP(eiEnd,n,p,q,num[0]);
  return p == 1;
}
// @end

// @core hanoi
// pos[d] 记录盘 d 所在的柱子。0、1、2 分别代表 A、B、C。
void Hanoi(int n, int from, int via, int to, Row& pos) {
  STEP(hnCall,n,from,via,to);
  if (n > 1) {
    Hanoi(n-1,from,to,via,pos);
  }
  pos[n] = to;
  STEP(hnMove,n,from,via,to);
  if (n > 1) {
    Hanoi(n-1,via,from,to,pos);
  }
  STEP(hnReturn,n,from,via,to);
  return;
}
// @end

// @core factorialCompare
int Factorial(int n) {
  STEP(rcCall,n,0,0,0);
  if (n == 0) {
    STEP(rcBase,n,1,0,0);
    return 1;
  }
  int child = Factorial(n-1);
  int result = n*child;
  STEP(rcReturn,n,result,child,0);
  return result;
}

int FactorialLoop(int n) {
  int product = 1;
  STEP(itStart,0,product,0,0);
  for (int i = 1; i <= n; ++i) {
    product *= i;
    STEP(itStep,i,product,0,0);
  }
  STEP(itDone,n,product,0,0);
  return product;
}
// @end

// @core fibCompare
int FibRecursive(int n) {
  STEP(rcCall,n,0,0,0);
  if (n < 2) {
    STEP(rcBase,n,n,0,0);
    return n;
  }
  int left = FibRecursive(n-1);
  int right = FibRecursive(n-2);
  int result = left+right;
  STEP(rcReturn,n,result,left,right);
  return result;
}

int FibLoop(int n) {
  int a = 0, b = 1;
  STEP(itStart,0,a,b,0);
  for (int i = 1; i <= n; ++i) {
    int next = a+b;
    a = b;
    b = next;
    STEP(itStep,i,a,b,0);
  }
  STEP(itDone,n,a,b,0);
  return a;
}
// @end

int run(int id, int n, int m, int mode) {
  if (id==64) {
    if (n<1 || n>128 || m<0 || m>2) return -1;
    int nodes=0;
    for (int i=1;i<=n;++i) {
      int c=r[0][i];
      if (m==1 && (c=='(' || c==')')) continue;
      if (c>=0 && c!='+' && c!='-' && c!='*' && c!='/') return -1;
      if (++nodes>63) return -1;
    }
    int root=BuildExpr(r[0],n,m,r[1],r[2],r[3],r[4]);
    if (root<1) return -1;
    r[10][0]=Prefix(root,r[3],r[4],r[6],r[7]);
    for (int order=1;order<=2;++order)
      r[10][order]=WalkExpr(root,0,0,order,r[0],r[3],r[4],r[7+order],0);
    return root;
  }
  if (id>=57 && id<=59) {
    if (n<1 || n>64 || m<1 || m>12) return -1;
    for (int i=0;i<n;++i)
      if (r[0][i]<1 || r[0][i]>(id==57?6:3)) return -1;
    if (id==57) return SeqStack(m,r[0],r[1],n,r[2],r[6],r[7]);
    if (id==58) return StackQueue(m,r[0],r[1],n,r[2],r[3],r[6],r[7]);
    return QueueStack(m,r[0],r[1],n,r[2],r[6],r[7]);
  }
  if (id==60 || id==61) {
    if (n<1 || n>64) return -1;
    for (int i=0;i<n;++i) {
      int c=r[1][i];
      if (c && c!='+' && c!='-' && c!='*' && c!='/' &&
          !(id==61 && (c=='(' || c==')'))) return -1;
    }
    if (id==60) return EvalPrefix(r[0],r[1],n,r[2]);
    return EvalInfix(r[0],r[1],n,r[2],r[3]);
  }
  if (id==62) {
    if (n<1 || n>8) return -1;
    for (int i=1;i<=n;++i) r[0][i]=0;
    Hanoi(n,0,1,2,r[0]);
    return (1<<n)-1;
  }
  if (id==63) {
    if (n<0 || n>(mode?10:12)) return -1;
    r[0][0]=mode?FibRecursive(n):Factorial(n);
    r[0][1]=mode?FibLoop(n):FactorialLoop(n);
    return r[0][0];
  }
  if (id==56) {
    if (n<1 || n>64) return -1;
    int root=PostfixLesson(n);
    if (root<1) return -1;
    return Prefix(root,r[3],r[4],r[6],r[7]);
  }
  if (id>=52 && id<=55) {
    if (n<1 || n>12) return -1;
    if (id==52) return UniqueMST(r[0],r[1],n,m,r[2]);
    if (id==53) {
      if (m<0 || m>132 || mode<0 || mode>=n) return -1;
      for(int i=0;i<m;i++)
        if(r[0][i]<0 || r[0][i]>=n || r[1][i]<0 || r[1][i]>=n ||
           r[2][i]<-999 || r[2][i]>999) return -1;
      return BellmanFord(n,m,mode,r[0],r[1],r[2],r[3],r[4],r[5]);
    }
    if (id==54) return Euler(r[0],n,mode,r[1],r[2],r[3],r[4],r[5]);
    Warshall(r[0],n,mode);
    return 1;
  }
  if (id>=48 && id<=51) {
    if (n<0 || n>63 || m<0 || m>63) return -1;
    if (id==48) return TreeStats(r[0],n,r[2],r[3]);
    if (id==49) return IsComplete(r[0],n);
    if (id==50) {
      if (m<1 || m>n || mode<1 || mode>n || !r[0][m] || !r[0][mode]) return -1;
      return CommonAncestor(m,mode);
    }
    return Similar(r[0],n,r[1],m);
  }
  if (id>=39 && id<=42) return PointerLesson(id,n,m,mode);
  if (id>=43 && id<=45) {
    if (n<0 || n>64 || m<0 || m>(id==43?65:64) || mode<0 || mode>64) return -1;
    if (id==43) return SubString(r[0],n,m,mode,r[3]);
    if (id==44) return Concat(r[0],n,r[1],m,r[3]);
    return Replace(r[0],n,r[1],m,r[2],mode,r[3]);
  }
  if (id==46 || id==47) {
    if (n<1 || n>8 || m<1 || m>8 || mode<1 || mode>8) return -1;
    int na=CompressRows(r[0],n,m,r[2],r[5]);
    int nb=CompressRows(r[1],id==46?n:m,mode,r[3],r[6]);
    if (na<0 || nb<0 || (id==46 && m!=mode)) return -1;
    if (id==46) return SparseAdd(r[2],na,r[3],nb,r[4]);
    return SparseMultiply(r[2],r[5],r[3],r[6],n,mode,r[4],r[7]);
  }

  if (id>=34 && id<=38) {
    if (n<1 || n>12 || mode<0 || mode>1) return -1;
    if (id==34) {
      if (m<0 || m>=n) return -1;
      return BFSMinDistance(r[0],n,m,r[1],r[2],r[3]);
    }
    if (id==35) return Components(r[0],n,r[3]);
    if (id==36) return StrongComponents(r[0],n,r[1],r[2],r[3],r[4]);
    if (id==37) return HasCycle(r[0],n,mode,r[1],r[2]);
    return FindCuts(r[0],n,r[1],r[2],r[3],r[4]);
  }
  if (id>=28 && id<=33) {
    if (n<1 || n>12 || m<0 || m>n*(n-1) || mode<0 || mode>1) return -1;
    if ((id==30 && !mode) || (id==31 && mode)) return -1;
    int seen[144]={0};
    for (int e=0;e<m;++e) {
      int u=r[0][e],v=r[1][e];
      if (u<0 || v<0 || u>=n || v>=n || u==v || seen[u*n+v]) return -1;
      seen[u*n+v]=1;
      if (!mode) seen[v*n+u]=1;
    }
    if (id==32) return WeightedMatrix(n,m,mode,r[0],r[1],r[8],r[2]);
    if (id==33) return WeightedList(n,m,mode,r[0],r[1],r[8],r[2],r[4],r[9],r[6]);
    if (id==28) return AdjMatrix(n,m,mode,r[0],r[1],r[2]);
    if (id==29) return AdjList(n,m,mode,r[0],r[1],r[2],r[4],r[6]);
    if (id==30) return OrthogonalList(n,m,r[0],r[1],r[2],r[3],r[4],r[5],r[6],r[7]);
    return AdjMultiList(n,m,r[0],r[1],r[2],r[4],r[5],r[6],r[7]);
  }
  if (id>=25 && id<=27 && n>=1 && n<=63) {
    if (id==25) {
      if (!r[0][1]) return -1;
      for (int i=1;i<=n;++i) {
        if (i>1 && r[0][i] && !r[0][i/2]) return -1;
        r[1][i]=2*i<=n && r[0][2*i] ? 2*i : 0;
        r[2][i]=2*i+1<=n && r[0][2*i+1] ? 2*i+1 : 0;
      }
    } else if (id==26 && mode==1) {
      int used[64]={0};
      for (int p=1;p<=n;++p) for (int k=1;k<=2;++k) {
        int child=r[k][p];
        if (child && (child<=p || child>n || used[child]++)) return -1;
      }
      for (int i=2;i<=n;++i) if (!used[i]) return -1;
      return ToForest(n,r[1],r[2],r[0]);
    } else {
      for (int i=1;i<=n;++i) if (r[0][i]<0 || r[0][i]>=i) return -1;
      int root=ToBinary(n,r[0],r[1],r[2]);
      if (id==26) return root;
    }
    if (mode==0) return PreOrder(1,r[1],r[2],r[3],r[4]);
    if (mode==1) return InOrder(1,r[1],r[2],r[3],r[4]);
    if (mode==2 && id==25) return PostOrder(1,r[1],r[2],r[3],r[4]);
    return -1;
  }
  if (id>=21 && id<=24 && n>=1 && n<=64) {
    if (id==24) return StackOrder(r[0],r[1],n,r[2]);
    for (int i=0;i<n;++i)
      if (r[0][i]<1 || r[0][i]>(id==23?6:3)) return -1;
    if (id==23) {
      if (m<1 || m>12 || mode<0 || mode>2) return -1;
      return Deque(m,mode,r[0],r[1],n,r[2],r[3]);
    }
    LinkNode pool[65];
    for (int i=0;i<=n;++i) {
      pool[i].data=0;
      pool[i].next=0;
    }
    return id==21 ? LinkedStack(pool,r[0],r[1],n,r[3])
                  : LinkedQueue(pool,r[0],r[1],n,r[3]);
  }
  if (id>=14 && id<=20 && n>=1 && n<=8 && m>=1 && m<=8 && (mode==0 || mode==1)) {
    int base=r[1][0], bytes=r[1][1];
    if (id<=17 && (base<0 || base>999999 || bytes<1 || bytes>16)) return -1;
    if (id==14) {
      StoreMatrix(n,m,mode,base,bytes,r[0],r[2],r[3]);
      return n*m;
    }
    if (id<=17) {
      if (n!=m || (id==16 && n<2)) return -1;
      for (int i=1;i<=n;++i) for (int j=1;j<=n;++j) {
        int p=(i-1)*n+j-1;
        if(id==15 && i<j)r[0][p]=r[0][(j-1)*n+i-1];
        if(id==16 && (mode?i>j:i<j))r[0][p]=r[1][2];
        if(id==17 && (i-j>1 || j-i>1))r[0][p]=0;
        int a=PackedAddress(i,j,n,id-14,mode,base,bytes);
        if(a>=0) {
          int k=(a-base)/bytes;
          r[2][k]=r[0][p]; r[3][k]=a;
        }
      }
      return id==17?3*n-2:n*(n+1)/2+(id==16);
    }
    if(id==19)return CrossList(r[0],n,m,r[2],r[3],r[4],r[5],r[6]);
    int t=ToTriples(r[0],n,m,r[2],r[3],r[4]);
    if(id==20) FastTranspose(t,m,r[2],r[3],r[4],r[5],r[6],r[7],r[8],r[9]);
    return t;
  }
  if (id==13 && n>0 && n<=64 && m>=0 && m<=16 && mode>=0 && mode<=4) {
    if (mode==0) {
      return SeqList(&r[3][0],&r[4][0],m,r[0],r[1],r[2],n,r[9]);
    }
    if (mode==4) {
      int cap=m>8?m:8;
      for(int i=0;i<=cap;++i) {
        r[4][i]=i && i<=m ? r[3][i-1] : 0;
        r[5][i]=i==m || i==cap ? -1 : i+1;
      }
      return CursorList(r[4],r[5],m,m==cap?-1:m+1,r[0],r[1],r[2],n);
    }
    ListCell pool[81];
    int ring=mode!=1, both=mode!=2;
    for(int j=0;j<=m;++j) {
      pool[j].data=j ? r[3][j-1] : 0;
      pool[j].next=j<m ? &pool[j+1] : ring ? pool : 0;
      pool[j].prior=!both ? 0 : j ? &pool[j-1] : ring ? &pool[m] : 0;
    }
    int len=ChainList(pool,m,ring,both,r[0],r[1],r[2],n);
    ListCell *last=pool, *end=ring?pool:0;
    for(int j=0;j<len;++j) {
      ListCell *p=last->next;
      if(p==end || (both && p->prior!=last))return -1;
      r[8][j]=p->data;
      last=p;
    }
    if(last->next!=end || (both && pool->prior!=(ring?last:0)))return -1;
    return len;
  }
  if (id == 12 && n >= 1 && n <= 64 && m >= 1 && m <= 12) {
    for (int i=0; i<n; ++i)
      if (r[0][i]<0 || r[0][i]>1 || r[1][i]<1 || r[1][i]>3) return -1;
    return SharedStack(m,r[0],r[1],r[2],n,r[3],r[4],r[5]);
  }
  if (id == 11 && n >= 1 && n <= 64 && m >= 0 && m <= 16) {
    LinkNode pool[81];
    for (int i=0; i<=m; ++i) {
      pool[i].data = i ? r[3][i-1] : 0;
      pool[i].next = i<m ? &pool[i+1] : 0;
    }
    int len=ListOps(pool,m+1,r[0],r[1],r[2],n);
    int j=0;
    for (LinkNode *p=pool->next; p && j<80; p=p->next) r[6][j++]=p->data;
    return j==len ? len : -1;
  }
  if (id == 10 && n > 0 && n <= 64 && m >= 2 && m <= 10)
    return CircularQueue(m,r[0],r[1],n,r[2],r[4]);
  if (id == 9 && n >= 1 && n <= 64) return EvalPostfix(r[0],r[1],n,r[2]);
  if (id == 7 && n >= 1 && n <= 64) return MatchBrackets(r[0],n,r[1]);
  if (id == 8 && n >= 1 && n <= 64) return PostfixLesson(n);
  if (id == 6 && n >= 2 && n <= 64 && m >= 2 && m <= 8 && m <= n && mode >= 0 && mode <= 3) {
    for (int i = 0; i < n; ++i)
      if (r[0][i] < -999999 || r[0][i] > 999999) return -1;
    int k = Replacement(r[0], n, m, r[1], r[2], r[3], r[4]);
    int fan = r[9][0];
    if (mode >= 2 && (fan < 2 || fan > 8)) return -1;
    if (mode == 2) return OptimalMerge(r[4], k, fan, r[5], r[6]);
    if (mode == 3) return MultiPass(r[0], r[3], r[4], k, fan, r[7], r[6], r[5]);
    if (mode == 1) MergeRuns(r[0], n, r[3], r[4], k, r[5], r[6], r[7], r[8]);
    return k;
  }
  if (id == 5 && n >= 1 && n <= 16 && m >= 1 && m <= 64 && mode >= 0 && mode <= 2) {
    for (int i = 0; i < m; ++i)
      if (r[0][i] < 0 || r[0][i] > 2 || r[1][i] < 0 || r[1][i] >= n ||
          r[2][i] < 0 || r[2][i] >= n) return -1;
    return UnionFind(n,m,mode,r[0],r[1],r[2],r[3],r[4]);
  }
  if (id == 4 && n >= 1 && n <= 63 && r[0][1] && mode >= 0 && mode <= 2) {
    for (int i = 1; i <= n; ++i) {
      T[i].parent = i / 2;
      T[i].left = 2*i <= n && r[0][2*i] ? 2*i : 0;
      T[i].right = 2*i+1 <= n && r[0][2*i+1] ? 2*i+1 : 0;
      T[i].ltag = T[i].rtag = 0;
    }
    return ThreadTree(1,mode,m!=0,r[1]);
  }
  (void)mode;
  if (id == 0 && n >= 2 && n <= 12 && m >= 0 && m <= 20) {
    int cost = Huffman(n,r[0],r[1],r[2],r[3],r[4],r[5]);
    int size = Encode(r[6],m,r[4],r[5],r[7]);
    Decode(2*n-1,r[2],r[3],r[7],size,r[8]);
    return cost;
  }
  if (id == 1 && n >= 1 && n <= 64 && m >= 1 && m <= 24) {
    if (mode == 0) return IndexBF(r[0],n,r[1],m);
    GetNext(r[1],m,r[2]);
    if (mode == 2) GetNextval(r[1],m,r[2],r[3]);
    return IndexKMP(r[0],n,r[1],m,r[mode+1]);
  }
  if (id == 2 && n >= 1 && n <= 12) {
    if (mode == 1) return TopoDFS(r[0],n,r[1],r[3],&r[4][0]);
    return TopoSort(r[0],n,mode==2,r[1],r[2],r[3],&r[4][0]);
  }
  if (id == 3 && n >= 1 && n <= 12) {
    int cost = CriticalPath(r[0],n,r[1],r[2],r[3],r[4],r[5]);
    r[7][0]=0;
    if(cost>=0) for(int u=0;u<n;u++){
      int source=1;
      for(int v=0;v<n;v++) if(r[0][v*n+u]>=0) source=0;
      if(source) routes(n,u,0);
    }
    return cost;
  }
  return -1;
}

#ifndef __wasm__
#include <assert.h>
#include <stdio.h>
static void clearRows(void) {
  for(int i=0;i<16;++i) for(int j=0;j<256;++j) r[i][j]=0;
}
static void referenceOrder(int i, int order, int *len) {
  if (i > 63 || !r[0][i]) return;
  if (!order) r[2][(*len)++] = i;
  referenceOrder(i*2,order,len);
  if (order == 1) r[2][(*len)++] = i;
  referenceOrder(i*2+1,order,len);
  if (order == 2) r[2][(*len)++] = i;
}

static void checkThreads(void) {
  for (int mask=0; mask<16384; ++mask) {
    clearRows();
    r[0][1]=1;
    for (int i=2;i<=15;++i)
      r[0][i]=r[0][i/2] && (mask & (1<<(i-2)));
    for (int mode=0;mode<3;++mode) {
      int len=0;
      referenceOrder(1,mode,&len);
      assert(run(4,15,0,mode)==len);
      for (int j=0;j<len;++j) {
        int p=r[1][j];
        assert(p==r[2][j]);
        assert(T[p].ltag==!r[0][2*p] && T[p].rtag==!r[0][2*p+1]);
        assert(T[p].left==(T[p].ltag?(j?r[2][j-1]:0):2*p));
        assert(T[p].right==(T[p].rtag?(j+1<len?r[2][j+1]:0):2*p+1));
      }
      assert(run(4,15,1,mode)==len);
      for(int j=0;j<len;++j) assert(r[1][j]==r[2][len-1-j]);
    }
  }
  clearRows();
  for(int i=1;i<=63;i++) r[0][i]=1;
  for(int mode=0;mode<3;mode++) assert(run(4,63,0,mode)==63);
  clearRows();
}

static void checkUnionFind(void) {
  for (int mode=0;mode<=2;++mode) {
    clearRows();
    int x[]={0,2,0,4,6,4,0,7,7,8,7,7};
    int y[]={1,3,2,5,7,6,4,0,8,0,8,8};
    for(int i=0;i<12;++i) {
      r[1][i]=x[i]; r[2][i]=y[i];
    }
    r[0][7]=1;
    r[0][8]=r[0][11]=2;
    assert(run(5,9,9,mode)==2);
    assert(r[4][7]==0 && !r[4][8] && r[3][0]==-8);
    assert(r[3][7]==(mode==2?0:6) && r[3][6]==(mode==2?0:4));
    assert(run(5,9,12,mode)==1 && r[4][11]==1);
    assert(r[3][mode?0:8]==-9);
    clearRows();
    for(int i=0;i<15;++i) r[1][i]=i+1;
    r[0][63]=1;
    assert(run(5,16,64,mode)==1 && r[4][63]==(mode?1:15));
    assert(run(5,15,64,mode)==-1);
    clearRows();
    assert(run(5,1,1,mode)==1 && r[3][0]==-1);
  }
  clearRows();
}

static void checkExternal(void) {
  // 核对段边界、单调性、记录不丢失、相等元素的顺序。
  for (int test = 0; test < 6565; ++test) {
    int n = test < 6561 ? 8 : 64;
    int mask = test;
    for (int i = 0; i < n; ++i) {
      r[0][i] = n == 8 ? mask % 3 - 1 :
        test == 6561 ? n - i : test == 6562 ? i :
        test == 6563 ? 7 : i % 2 ? 999999 : -999999;
      mask /= 3;
    }
    for (int m = 2; m <= 8; ++m) {
      int k = run(6,n,m,1), seen[64] = {0};
      assert(k >= 1 && k <= (n+m-1)/m);
      if (test == 6561) assert(k == (n+m-1)/m);
      if (test == 6562 || test == 6563) assert(k == 1);
      assert(r[4][0] == 0 && r[4][k] == n);
      for (int i = 0; i < k; ++i) {
        assert(r[4][i] < r[4][i+1]);
        for (int j = r[4][i]; j < r[4][i+1]; ++j) {
          int x = r[3][j];
          assert(x >= 0 && x < n && !seen[x]++);
          if (j > r[4][i]) assert(r[0][r[3][j-1]] <= r[0][x]);
        }
      }
      for (int j = 0; j < n; ++j) {
        int x = r[8][j];
        assert(x >= 0 && x < n && seen[x]-- == 1);
        if (j) {
          int y = r[8][j-1];
          assert(r[0][y] < r[0][x] || (r[0][y] == r[0][x] && y < x));
        }
      }
    }
  }
  clearRows();
  assert(run(6,2,3,0) == -1);
  r[0][0] = 1000000;
  assert(run(6,2,2,1) == -1);
  clearRows();
}

static void checkMergePlans(void) {
  clearRows();
  const int data[] = {49,38,65,97,76,13,27,49,10,4,32,8,19,5,2,1};
  for (int i=0; i<16; ++i) r[0][i]=data[i];
  r[9][0]=3;
  assert(run(6,16,3,2)==22);
  assert(r[5][4]==0 && r[5][5]==6 && r[5][6]==16);
  assert(run(6,16,3,3)==29);
  for (int test=0; test<68; ++test) {
    int n=test<63 ? test+2 : 64;
    for (int i=0; i<n; ++i)
      r[0][i]=test==63 ? -999999 : test==64 ? i :
              test==65 ? n-i : test==66 ? (i%2?999999:-999999) : (i*37+test)%23-11;
    for (int m=2; m<=8 && m<=n; ++m) {
      int k=run(6,n,m,1);
      for (int fan=2; fan<=8; ++fan) {
        r[9][0]=fan;
        int best=run(6,n,m,2);
        int wpl=0;
        for (int j=0; j<k; ++j) {
          int x=j;
          while (r[6][x]!=-1) {
            assert(r[6][x]>x && r[6][x]<64);
            wpl+=r[5][j];
            x=r[6][x];
          }
          assert(r[5][x]==n);
        }
        int cost=run(6,n,m,3);
        assert(best==wpl && best<=cost);
        assert(k==1 ? cost==0 : cost>=n);
        if (k>1 && k<=fan) assert(best==n && cost==n);
        assert(r[4][0]==0 && r[4][1]==n);
        for (int j=0; j<n; ++j) assert(r[3][j]==r[8][j]);
      }
    }
  }
  r[9][0]=1;
  assert(run(6,8,3,2)==-1);
  r[9][0]=9;
  assert(run(6,8,3,3)==-1);
  clearRows();
}

static void checkStacks(void) {
  const char *cases[] = {"([]{})", "([)]", "()", "}", "((", "{[()]}[]"};
  for (int j = 0; j < 6; ++j) {
    int n = 0;
    while (cases[j][n]) { r[0][n] = cases[j][n]; ++n; }
    assert(run(7,n,0,0) == (j == 0 || j == 2 || j == 5));
  }
  for (int i = 0; i < 64; ++i) r[0][i] = i < 32 ? '(' : ')';
  assert(run(7,64,0,0) == 1);
  assert(run(7,65,0,0) == -1);
  // Compare the order of operands and operators for all binary operator pairs.
  const char *ops = "+-*/";
  for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) {
    r[0][0] = -1; r[0][1] = ops[i]; r[0][2] = -3;
    r[0][3] = ops[j]; r[0][4] = -5;
    assert(run(8,5,0,0) == 5);
    assert(r[2][0] == -1 && r[2][1] == -3);
    if (i < 2 && j >= 2)
      assert(r[2][2] == -5 && r[2][3] == ops[j] && r[2][4] == ops[i]);
    else
      assert(r[2][2] == ops[i] && r[2][3] == -5 && r[2][4] == ops[j]);
  }
  const char *expr[] = {"(A+B)*C", "A*(B+C)/D", "A-", "A+B)", "(A+B", "()", "A(B)", "A**B", "AB", "-A", "((A))"};
  const char *expected[] = {"AB+C*", "ABC+*D/", "", "", "", "", "", "", "", "", "A"};
  for (int j = 0; j < 11; ++j) {
    int n = 0;
    while (expr[j][n]) {
      int x = expr[j][n];
      r[0][n] = x >= 'A' ? -n-1 : x;
      ++n;
    }
    int k = run(8,n,0,0);
    if (!expected[j][0]) { assert(k == -1); continue; }
    assert(k > 0);
    for (int i = 0; i < k; ++i) {
      int v = r[2][i];
      assert((v < 0 ? expr[j][-v-1] : v) == expected[j][i]);
    }
    assert(!expected[j][k]);
  }
}

static void check_evaluate(void) {
  clearRows();
  r[0][0]=15; r[0][1]=4; r[1][2]='-';
  r[0][3]=-3; r[1][4]='/';
  assert(run(9,5,0,0)==1 && r[2][0]==-3);
  assert(run(9,2,0,0)==0);
  r[0][3]=0; assert(run(9,5,0,0)==0);
  r[0][0]=(-2147483647-1); r[0][1]=-1; r[1][2]='/';
  assert(run(9,3,0,0)==0);
  r[1][2]='*'; assert(run(9,3,0,0)==0);
  r[1][0]='+'; assert(run(9,1,0,0)==0);
  clearRows();
}

static void check_queue(void) {
  clearRows();
  for (int m=2; m<=10; ++m) {
    for (int mask=0; mask<1024; ++mask) {
      int len=0, start=0;
      for (int i=0; i<10; ++i) {
        int put=(mask>>i)&1;
        r[0][i]=put?1:2; r[1][i]=i-5;
        if (put && len<m-1) r[3][len++]=i-5;
        if (!put && len) {
          --len;
          for(int j=0;j<len;++j) r[3][j]=r[3][j+1];
          ++start;
        }
      }
      r[0][10]=3;
      assert(run(10,11,m,0)==len);
      if (len) assert(r[4][10]==r[3][0]);
      for(int j=0;j<len;++j) assert(r[2][(start+j)%m]==r[3][j]);
    }
  }
  assert(run(10,11,1,0)==-1);
  clearRows();
}

static void check_linkedList(void) {
  clearRows();
  for (int m=0; m<=16; ++m) for (int k=1; k<=m+1; ++k) {
    for(int i=0;i<m;++i) r[3][i]=i;
    r[0][0]=1; r[1][0]=k; r[2][0]=-7;
    assert(run(11,1,m,0)==m+1 && r[6][k-1]==-7);
    r[0][1]=3; r[2][1]=-7;
    r[0][2]=4; r[1][2]=k;
    r[0][3]=2; r[1][3]=k;
    r[0][4]=5;
    r[0][5]=2; r[1][5]=m+1;
    assert(run(11,6,m,0)==m);
    for(int i=0;i<m;++i) assert(r[6][i]==m-1-i);
  }
  for(int i=0;i<64;++i){ r[0][i]=1; r[1][i]=1; r[2][i]=i; }
  assert(run(11,64,16,0)==80 && r[6][0]==63);
  clearRows();
}

static int checkExpressionNode(int id, int offset, int n) {
  if (!id) return offset;
  int x = r[2][id-1], i = r[5][id];
  assert(i >= 0 && i < n && r[0][i] == x);
  assert((r[3][id] != 0) == (x > 0));
  assert((r[4][id] != 0) == (x > 0));
  offset = checkExpressionNode(r[3][id],offset,n);
  offset = checkExpressionNode(r[4][id],offset,n);
  assert(id == offset + 1);
  return id;
}
static void checkExpressionTree(void) {
  const char *expr[] = {"A+B*(C-D)/E", "A-A-A", "A-(A-A)", "((A))", "A/B/C"};
  const int roots[] = {1,3,1,2,3};
  for (int j=0;j<5;++j) {
    int n=0;
    while (expr[j][n]) {
      int x=expr[j][n];
      r[0][n]=x<'A' ? x : -n-1;
      ++n;
    }
    int k=run(8,n,0,0);
    assert(k>0 && r[5][k]==roots[j] && checkExpressionNode(k,0,n)==k);
    if (j==0) {
      const int expected[]={0,2,5,7,6,3,10,9,1};
      assert(k==9);
      for(int i=1;i<=k;++i) assert(r[5][i]==expected[i-1]);
    }
  }
  for(int i=0;i<63;++i) r[0][i]=i%2 ? '-' : -i-1;
  assert(run(8,63,0,0)==63 && checkExpressionNode(63,0,63)==63);
  clearRows();
}

static void checkSharedStack(void) {
  clearRows();
  // Compare all length-five sequences of six operations with two plain stacks.
  for (int m=1; m<=12; ++m) for (int mask=0; mask<7776; ++mask) {
    int stacks[2][12], size[2]={0,0}, expected[5]={0}, code=mask;
    for (int i=0; i<5; ++i) {
      int s=code%2, op=code/2%3+1;
      code/=6;
      r[0][i]=s; r[1][i]=op; r[2][i]=i*3-5;
      r[5][i]=0;
      if (op==1) {
        if (size[0]+size[1]<m) stacks[s][size[s]++]=r[2][i];
      } else if (size[s]) {
        expected[i]=stacks[s][size[s]-1];
        if (op==2) --size[s];
      }
    }
    assert(run(12,5,m,0)==m-size[0]-size[1]);
    assert(r[4][0]==size[0]-1 && r[4][1]==m-size[1]);
    for (int i=0;i<5;++i) assert(r[5][i]==expected[i]);
    for (int s=0;s<2;++s) for (int j=0;j<size[s];++j)
      assert(r[3][s?m-j-1:j]==stacks[s][j]);
  }
  for (int s=0;s<2;++s) {
    for (int i=0;i<64;++i) {
      r[0][i]=s;
      r[1][i]=1;
      r[2][i]=i;
    }
    r[1][62]=2;
    r[0][63]=1-s;
    assert(run(12,64,12,0)==0 && r[5][62]==11);
    assert(r[3][s?0:11]==63);
  }
  assert(run(12,1,0,0)==-1 && run(12,1,13,0)==-1);
  clearRows();
}

static void checkTables(void) {
  for(int mode=0; mode<=4; ++mode) for(int m=0;m<=7;++m) {
    for(int k=1;k<=m+1;++k) {
      clearRows();
      for(int i=0;i<m;++i) r[3][i]=i+1;
      r[0][0]=1; r[1][0]=k; r[2][0]=-9;
      r[0][1]=3; r[2][1]=-9;
      r[0][2]=4; r[1][2]=k;
      r[0][3]=5;
      assert(run(13,4,m,mode)==m+1);
      int p=r[5][0];
      for(int j=0;j<=m;++j) {
        int i=m-j, x=i==k-1?-9:i<k-1?i+1:i;
        if(mode==4) {assert(p>0 && r[4][p]==x); p=r[5][p];}
        else assert(r[mode?8:m>=4?4:3][j]==x);
      }
      if(mode==4)assert(p==-1);
      for(int j=0;j<m;++j)r[3][j]=j+1;
      r[0][4]=2; r[1][4]=m+2-k;
      r[0][5]=2; r[1][5]=m+1;
      assert(run(13,6,m,mode)==m);
    }
  }
  clearRows();
  for(int j=0;j<64;++j) {r[0][j]=1; r[1][j]=1; r[2][j]=j;}
  assert(run(13,64,0,0)==64 && r[3][0]==63 && r[3][63]==0);
  assert(run(13,9,0,4)==8);
  r[0][9]=2; r[1][9]=1;
  assert(run(13,11,0,4)==8 && r[5][0]==8 && r[4][8]==10);
  for(int mode=1;mode<4;++mode) {
    clearRows();
    r[0][0]=5; r[0][1]=1; r[1][1]=1;
    r[0][2]=2; r[1][2]=1;
    assert(run(13,3,0,mode)==0);
  }
  clearRows();
}

static void checkMatrixLessons(void) {
  for(int n=1;n<=8;++n)for(int m=1;m<=8;++m)for(int mode=0;mode<2;++mode){
    clearRows();r[1][0]=120;r[1][1]=4;r[1][2]=-7;
    for(int i=0;i<n*m;++i)r[0][i]=i+1;
    assert(run(14,n,m,mode)==n*m);
    for(int k=0;k<n*m;++k) {
      assert(r[2][k]==1+(mode?(k%n)*m+k/n:k));
      assert(r[3][k]==120+4*k);
    }
    if(n==m)for(int id=15;id<=17;++id) {
      if(n==1&&id==16)continue;
      for(int i=0;i<n*n;++i)r[0][i]=i+1;
      int count=run(id,n,n,mode),k=0;
      for(int i=0;i<n;++i)for(int j=0;j<n;++j) {
        if(id==17?(i-j>1||j-i>1):(mode?i>j:i<j))continue;
        int value=id==15&&i<j?j*n+i+1:i*n+j+1;
        assert(r[2][k]==value && r[3][k]==120+4*k);
        ++k;
      }
      if(id==16)assert(r[2][k++]==-7);
      assert(k==count);
    }
    clearRows();
    int t=0;
    for(int i=0;i<n*m;++i)if((i*7+n)%3==mode) {r[0][i]=i+1;++t;}
    assert(run(19,n,m,0)==t);
    for(int i=1;i<=n;++i) {
      int p=r[3][i];
      for(int j=1;j<=m;++j)if(r[0][(i-1)*m+j-1]) {
        assert(p==(i-1)*m+j);p=r[5][p];
      }
      assert(!p);
    }
    for(int j=1;j<=m;++j) {
      int p=r[4][j];
      for(int i=1;i<=n;++i)if(r[0][(i-1)*m+j-1]) {
        assert(p==(i-1)*m+j);p=r[6][p];
      }
      assert(!p);
    }
    assert(run(18,n,m,0)==t && run(20,n,m,0)==t);
    int k=0;
    for(int j=1;j<=m;++j)for(int i=1;i<=n;++i)if(r[0][(i-1)*m+j-1]) {
      assert(r[7][k]==j && r[8][k]==i && r[9][k]==(i-1)*m+j);
      ++k;
    }
  }
  clearRows();
}

// For input 1..n, k,i,j with i<j<k cannot leave the stack in that order.
static int checkPermutations(int n, int pos, int mask) {
  if (pos<n) {
    int legal=0;
    for (int x=1;x<=n;++x) if (!(mask & (1<<x))) {
      r[0][pos]=pos+1;
      r[1][pos]=x;
      legal+=checkPermutations(n,pos+1,mask | (1<<x));
    }
    return legal;
  }
  int possible=1;
  for (int i=0;i<n;++i) for (int j=i+1;j<n;++j)
    for (int k=j+1;k<n;++k)
      if (r[1][i]>r[1][k] && r[1][k]>r[1][j]) possible=0;
  assert(run(24,n,0,0)==possible);
  return possible;
}

static void checkQueueLessons(void) {
  clearRows();
  const int catalan[]={1,1,2,5,14,42,132,429,1430};
  for (int n=1;n<=8;++n) assert(checkPermutations(n,0,0)==catalan[n]);
  for (int id=21;id<=23;++id) {
    int choices=id==23?6:3, count=id==23?7776:6561, n=id==23?5:8;
    for (int m=1;m<=(id==23?5:1);++m)
      for (int mode=0;mode<=(id==23?2:0);++mode)
        for (int code=0;code<count;++code) {
          int a[10],len=0,seq=code;
          for (int i=0;i<n;++i) {
            int op=seq%choices+1;
            seq/=choices;
            r[0][i]=op; r[1][i]=i-3; r[3][i]=r[9][i]=999;
            int action=id==23?op:op==1?2:op==2?(id==21?4:3):(id==21?6:5);
            if ((mode==1 && action==1) || (mode==2 && action==4)) continue;
            if (action<=2) {
              if (id==23 && len==m) continue;
              if (action==1) for (int j=len;j>0;--j) a[j]=a[j-1];
              a[action==1?0:len]=i-3;
              ++len;
            } else if (len) {
              r[9][i]=a[action%2?0:len-1];
              if (action==3) for (int j=1;j<len;++j) a[j-1]=a[j];
              if (action<=4) --len;
            }
          }
          assert(run(id,n,m,mode)==len);
          for (int i=0;i<n;++i) assert(r[3][i]==r[9][i]);
        }
  }
  for (int i=0;i<64;++i) {r[0][i]=1;r[1][i]=-999;}
  assert(run(21,64,0,0)==64 && run(22,64,0,0)==64);
  assert(run(23,64,12,0)==12 && run(23,1,13,0)==-1);
  clearRows();
}

// Independent forest traversal on the parent array, in input order.
static void forestReference(int parent, int n, int after, int *len) {
  for (int i=1;i<=n;++i) if (r[0][i]==parent) {
    if (!after) r[8][(*len)++]=i;
    forestReference(i,n,after,len);
    if (after) r[8][(*len)++]=i;
  }
}
static void checkForest(int n) {
  int roots=0;
  for (int i=1;i<=n;++i) {
    r[9][i]=r[0][i];
    if (!r[0][i]) ++roots;
  }
  assert(run(26,n,0,0)==1);
  for (int i=1;i<=n;++i) {
    int first=0,sibling=0;
    for (int j=n;j>i;--j) {
      if (r[0][j]==i) first=j;
      if (r[0][j]==r[0][i]) sibling=j;
    }
    assert(r[1][i]==first && r[2][i]==sibling);
    r[0][i]=-1;
  }
  assert(run(26,n,0,1)==roots);
  for (int i=1;i<=n;++i) assert(r[0][i]==r[9][i]);
  for (int mode=0;mode<2;++mode) {
    int len=0;
    forestReference(0,n,mode,&len);
    assert(len==n && run(27,n,0,mode)==n);
    for (int i=0;i<n;++i) assert(r[4][i]==r[8][i]);
  }
}
static void checkTreeLessons(void) {
  clearRows();
  for (int mask=0;mask<16384;++mask) {
    r[0][1]=1;
    for (int i=2;i<=15;++i) r[0][i]=r[0][i/2] && (mask & (1<<(i-2)));
    for (int mode=0;mode<3;++mode) {
      int len=0;
      referenceOrder(1,mode,&len);
      for (int j=0;j<len;++j) r[8][j]=r[2][j];
      assert(run(25,15,0,mode)==len);
      for (int j=0;j<len;++j) assert(r[4][j]==r[8][j]);
    }
  }
  clearRows();
  for (int code=0;code<40320;++code) {
    int x=code;
    for (int i=1;i<=8;++i) {r[0][i]=x%i; x/=i;}
    checkForest(8);
  }
  for (int kind=0;kind<3;++kind) {
    for (int i=1;i<=62;++i) r[0][i]=kind==0?0:kind==1?i-1:i>1;
    checkForest(62);
  }
  clearRows();
  checkForest(1);
  assert(run(26,2,0,1)==-1);
  r[1][1]=r[2][1]=2;
  assert(run(26,2,0,1)==-1);
  r[0][2]=2;
  assert(run(26,2,0,0)==-1);
  clearRows();
}

static void checkGraphStore(int n, int m, int directed) {
  int degree[12]={0}, in[12]={0}, matrix[144]={0};
  for (int e=0;e<m;++e) {
    int u=r[0][e],v=r[1][e];
    matrix[u*n+v]=1; ++degree[u]; ++in[v];
    if (!directed) {matrix[v*n+u]=1; ++degree[v];}
  }
  int count=directed?m:2*m;
  for (int e=0;e<m;++e) r[8][e]=e%3==0?0:e%3==1?-999:999;
  assert(run(32,n,m,directed)==count);
  int expected[144];
  for (int i=0;i<n*n;++i) expected[i]=i/n==i%n?0:1000000;
  for (int e=0;e<m;++e) {
    int u=r[0][e],v=r[1][e];
    expected[u*n+v]=r[8][e];
    if (!directed) expected[v*n+u]=r[8][e];
  }
  for (int i=0;i<n*n;++i) assert(r[2][i]==expected[i]);
  assert(run(33,n,m,directed)==count);
  for (int i=0;i<n;++i) {
    int len=0;
    for (int p=r[2][i];p;p=r[6][p]) {
      assert(p>0 && p<=count && r[6][p]<p);
      assert(expected[i*n+r[4][p]]==r[9][p]);
      ++len;
    }
    assert(len==degree[i]);
  }
  assert(run(28,n,m,directed)==count);
  for (int j=0;j<n*n;++j) assert(r[2][j]==matrix[j]);
  assert(run(29,n,m,directed)==count);
  for (int v=0;v<n;++v) {
    int len=0;
    for (int p=r[2][v];p;p=r[6][p]) {
      assert(p>0 && p<=count && r[6][p]<p);
      int w=r[4][p];
      assert(w>=0 && w<n && matrix[v*n+w]);
      matrix[v*n+w]=0; ++len;
    }
    assert(len==degree[v]);
  }
  assert(run(directed?30:31,n,m,directed)==m);
  int visits[133]={0};
  for (int p=1;p<=m;++p)
    assert(r[4][p]==r[0][p-1] && r[5][p]==r[1][p-1]);
  for (int v=0;v<n;++v) for (int side=0;side<=directed;++side) {
    int len=0;
    for (int p=r[2+side][v];p;) {
      assert(p>0 && p<=m);
      int end=directed?side:r[4][p]!=v;
      assert(r[4+end][p]==v && r[6+end][p]<p);
      ++visits[p]; ++len;
      p=r[6+end][p];
    }
    assert(len==(side?in[v]:degree[v]));
  }
  for (int p=1;p<=m;++p) assert(visits[p]==2);
}
// 用可达性、删除顶点和删除边独立核对 DFS 的结果。
static int countWithout(int n, int skip, int a, int b) {
  int seen[12]={0}, q[12], count=0;
  for (int i=0; i<n; ++i) {
    if (seen[i] || i==skip) continue;
    ++count;
    int h=0,t=0;
    q[t++]=i; seen[i]=1;
    while (h<t) {
      int u=q[h++];
      for (int v=0; v<n; ++v) {
        if (v==skip || seen[v] || !r[0][u*n+v]) continue;
        if ((u==a && v==b) || (u==b && v==a)) continue;
        q[t++]=v; seen[v]=1;
      }
    }
  }
  return count;
}

static void verifyAnalysis(int n,int directed) {
  int d[144], edges=0, cycle=0;
  for (int i=0;i<n*n;++i) {
    d[i]=r[0][i]?1:99;
    edges+=r[0][i];
  }
  for (int k=0;k<n;++k)
    for (int i=0;i<n;++i)
      for (int j=0;j<n;++j)
        if (d[i*n+k]+d[k*n+j]<d[i*n+j])
          d[i*n+j]=d[i*n+k]+d[k*n+j];
  for (int i=0;i<n;++i) {
    if (d[i*n+i]<99) cycle=1;
    int reached=run(34,n,i,directed);
    for (int j=0;j<n;++j) {
      int len=i==j?0:d[i*n+j]==99?-1:d[i*n+j], p=r[2][j];
      assert(r[1][j]==len);
      if (len>=0) --reached;
      if (len>0) assert(p>=0 && p<n && r[0][p*n+j] && r[1][p]==len-1);
      else assert(p==-1);
    }
    assert(!reached);
  }
  int c=run(directed?36:35,n,0,directed);
  for (int i=0;i<n;++i) {
    assert(r[3][i]>=1 && r[3][i]<=c);
    for (int j=0;j<n;++j)
      assert((r[3][i]==r[3][j])==(i==j || (d[i*n+j]<99 && d[j*n+i]<99)));
  }
  if (!directed) {
    assert(c==countWithout(n,-1,-1,-1));
    cycle=edges/2 > n-c;
    assert(run(38,n,0,0)==n);
    for (int i=0;i<n;++i) {
      assert(r[3][i]==(countWithout(n,i,-1,-1)>c));
      for (int j=0;j<n;++j)
        assert(r[4][i*n+j]==(countWithout(n,-1,i,j)>c));
    }
  } else {
    assert(run(2,n,0,2)==!cycle);
    if (!cycle) {
      int pos[12];
      for (int i=0;i<n;++i) pos[r[3][i]]=i;
      for (int i=0;i<n*n;++i)
        if (r[0][i]) assert(pos[i/n]>pos[i%n]);
    }
  }
  assert(run(37,n,0,directed)==cycle);
}

static void checkAnalysis(void) {
  for (int dir=0;dir<=1;++dir) {
    for (int n=1;n<=(dir?4:5);++n) {
      int bits=n*(n-1)/(dir?1:2);
      for (int mask=0;mask<(1<<bits);++mask) {
        clearRows();
        int bit=0;
        for (int a=0;a<n;++a) for (int b=0;b<n;++b) {
          if (a==b || (!dir && b<a)) continue;
          if (mask & (1<<bit++)) {
            r[0][a*n+b]=1;
            if (!dir) r[0][b*n+a]=1;
          }
        }
        verifyAnalysis(n,dir);
      }
    }
    clearRows();
    for (int i=0;i<144;++i) r[0][i]=(i/12!=i%12);
    verifyAnalysis(12,dir);
  }
  clearRows();
  assert(run(34,3,3,0)==-1);
  puts("OK: weighted storage, BFS paths, components, SCC, cycles, cuts, bridges and reverse topology");
}

static void checkGraphStorage(void) {
  clearRows();
  for (int directed=0;directed<=1;++directed) {
    for (int n=1;n<=4;++n) {
      int bits=n*(n-1)/(directed?1:2);
      for (int mask=0;mask<(1<<bits);++mask) {
        int m=0,k=0;
        for (int a=0;a<n;++a) for (int b=0;b<n;++b) {
          if (a==b || (!directed && b<a)) continue;
          if (mask & (1<<k++)) {
            int flip=!directed && (m%2);
            r[0][m]=flip?b:a; r[1][m]=flip?a:b; ++m;
          }
        }
        checkGraphStore(n,m,directed);
      }
    }
    int m=0;
    for (int u=0;u<12;++u) for (int v=0;v<12;++v)
      if (directed?u!=v:u<v) {r[0][m]=u; r[1][m++]=v;}
    checkGraphStore(12,m,directed);
  }
  r[0][0]=0;r[1][0]=1;r[0][1]=1;r[1][1]=0;
  assert(run(29,2,2,0)==-1 && run(30,2,2,1)==2);
  assert(run(31,2,1,1)==-1 && run(30,2,1,0)==-1);
  r[1][0]=0;
  assert(run(28,2,1,0)==-1);
  r[1][0]=2;
  assert(run(28,2,1,1)==-1);
  clearRows();
}

static void checkPointerLessons(void) {
  clearRows();
  for (int n=0;n<=16;++n) {
    for (int i=0;i<n;++i) r[0][i]=i/3-2;
    assert(run(39,n,0,0)==n);
    for (int i=0;i<n;++i) assert(r[6][i]==n-i);
    assert(run(41,n,0,0)==(n+1)/2);
    assert(run(41,n,0,1)==(n?n/2+1:0));
    for (int entry=0;entry<=n;++entry) assert(run(42,n,entry,0)==entry);
    assert(run(42,n,n+1,0)==-1);
    for (int m=0;m<=16;++m) {
      for (int j=0;j<m;++j) r[1][j]=j/2-3;
      assert(run(40,n,m,0)==n+m);
      int i=0,j=0;
      for (int k=0;k<n+m;++k) {
        if (j==m || (i<n && r[0][i]<=r[1][j])) {++i; assert(r[6][k]==i);}
        else {++j; assert(r[6][k]==n+j);}
      }
    }
  }
  r[0][0]=2; r[0][1]=1;
  assert(run(40,2,0,0)==-1);
}

static void checkStrings(void) {
  clearRows();
  for (int n=0;n<=64;++n) {
    for (int i=1;i<=n;++i) r[0][i]=0x1f300+i;
    for (int pos=1;pos<=n+1;++pos) {
      int len=n-pos+1;
      assert(run(43,n,pos,len)==len);
      for (int i=1;i<=len;++i) assert(r[3][i]==r[0][pos+i-1]);
      assert(run(43,n,pos,len+1)==-1);
    }
    assert(run(44,n,n,0)==2*n);
    for (int i=1;i<=n;++i) assert(r[3][i]==r[0][i] && r[3][n+i]==r[1][i]);
  }
  for (int i=1;i<=64;++i) r[0][i]=r[1][i]='a';
  r[2][1]='a'; r[2][2]='b';
  assert(run(45,5,2,2)==5);
  for (int i=1;i<=5;++i) assert(r[3][i]==(i%2?'a':'b'));
  assert(run(45,5,2,0)==1 && r[3][1]=='a');
  assert(run(45,64,1,4)==-1 && run(45,3,0,2)==-1);
  assert(run(45,0,1,2)==0);
}

static void checkTreeApps(void) {
  clearRows();
  assert(run(48,0,0,0)==0 && run(49,0,0,0)==1 && run(51,0,0,0)==1);
  assert(run(50,0,0,0)==-1);
  for (int n=1;n<=63;++n) {
    r[0][n]=n;
    r[1][n]=64-n;
    assert(run(48,n,0,0)==n && run(49,n,0,0)==1);
    assert(run(51,n,n,0)==1 && run(51,n,n-1,0)==0);
    int h=0,w=0;
    for (int first=1;first<=n;first*=2) {
      int layer=n-first+1;
      if (layer>first) layer=first;
      if (w<layer) w=layer;
      ++h;
    }
    assert(r[3][0]==h && r[3][1]==w && r[3][2]==n);
    for (int p=1;p<=n;++p) {
      int visited[64]={0};
      for (int a=p;a;a/=2) visited[a]=1;
      int b=n;
      while (!visited[b]) b/=2;
      assert(run(50,n,p,n)==b && run(50,n,n,p)==b);
    }
  }
  r[0][32]=0;
  assert(run(48,63,0,0)==62 && r[3][0]==6 && r[3][1]==31);
  assert(run(49,63,0,0)==0 && run(50,63,32,1)==-1 && run(51,63,63,0)==0);
  r[1][32]=0;
  assert(run(51,63,63,0)==1);
  clearRows();
  for (int i=1;i<=63;i=i*2+1) r[0][i]=1;
  assert(run(48,63,0,0)==6 && r[3][0]==6 && r[3][1]==1);
  assert(run(49,63,0,0)==0 && run(50,63,7,63)==7);
  clearRows();
  puts("OK: tree stats, completeness, common ancestors and similarity");
}

static void checkSparseOps(void) {
  unsigned seed=31;
  for (int n=1;n<=8;++n) for (int m=1;m<=8;++m)
    for (int w=1;w<=8;++w) for (int id=46;id<=47;++id) {
      clearRows();
      for (int t=0;t<2;++t) for (int i=0;i<64;++i) {
        seed=seed*1664525u+1013904223u;
        r[t][i]=(seed>>29)<4?0:(int)(seed>>16)%9-4;
      }
      int cols=id==46?m:w, k=0, len=run(id,n,m,cols);
      for (int i=0;i<n;++i) for (int j=0;j<cols;++j) {
        int x=0;
        if (id==46) x=r[0][i*m+j]+r[1][i*m+j];
        else for (int p=0;p<m;++p) x+=r[0][i*m+p]*r[1][p*cols+j];
        if (!x) continue;
        assert(k<len && r[4][3*k]==i+1 && r[4][3*k+1]==j+1 && r[4][3*k+2]==x);
        ++k;
      }
      assert(k==len);
    }
  clearRows();
  assert(run(46,8,8,8)==0 && run(47,8,8,8)==0);
  for (int i=0;i<64;++i) {r[0][i]=999; r[1][i]=-999;}
  assert(run(46,8,8,8)==0 && run(47,8,8,8)==64);
  assert(r[4][191]==-7984008);
  clearRows();
  puts("OK: list pointers, strings, sparse addition and multiplication");
}

static void checkGraphExtensions(void) {
  clearRows();
  // a-b-c, with negative weights and a possible exchange.
  for(int i=0;i<9;i++) r[0][i]=1000000;
  r[0][1]=r[0][3]=-4;
  r[0][5]=r[0][7]=-2;
  r[1][1]=r[1][3]=r[1][5]=r[1][7]=1;
  assert(run(52,3,2,0)==1);
  r[0][2]=r[0][6]=-2;
  assert(run(52,3,2,0)==0);
  r[0][2]=r[0][6]=0;
  assert(run(52,3,2,0)==1);
  assert(run(52,3,1,0)==-1);
  assert(run(52,1,0,0)==1);

  clearRows();
  int from[]={0,1,2,2,4,5},to[]={1,2,1,3,5,4},wt[]={1,-2,1,0,-2,1};
  for(int i=0;i<6;++i) {
    r[0][i]=from[i];r[1][i]=to[i];r[2][i]=wt[i];
  }
  assert(!run(53,6,6,0));
  for(int i=0;i<6;++i) assert(r[5][i]==(i>=1 && i<=3));
  assert(run(53,6,6,3) && r[3][3]==0 && r[3][0]==1000000);
  r[2][2]=2;
  assert(run(53,6,6,0) && r[3][3]==-1 && r[4][3]==2 && r[3][4]==1000000);
  assert(run(53,6,6,6)==-1);
  assert(run(53,1,0,0) && !r[3][0]);

  clearRows();
  assert(run(54,1,0,0)==1);
  r[0][1]=r[0][8]=r[0][12]=1;
  assert(run(54,6,0,1)==4 && r[2][0]==r[2][3]);
  r[0][22]=r[0][29]=r[0][33]=1;
  assert(!run(54,6,0,1)); // Two disconnected cycles.
  r[0][6]=r[0][13]=r[0][2]=r[0][27]=r[0][34]=r[0][23]=1;
  assert(!run(54,6,0,0));
  r[0][15]=r[0][20]=1;
  assert(run(54,6,0,0)==8);
  for(int i=7;i>0;--i) {
    int a=r[2][i],b=r[2][i-1];
    assert(r[0][a*6+b]);
    r[0][a*6+b]=r[0][b*6+a]=0;
  }
  clearRows();
  r[0][1]=r[0][2]=r[0][3]=1;
  assert(!run(54,4,0,1));
  r[0][4]=r[0][8]=r[0][12]=1;
  assert(!run(54,4,0,0));

  // All loop-free digraphs on four vertices. Count valid permutations
  // independently and compare Warshall with a traversal from every vertex.
  for(int mask=0;mask<4096;++mask) {
    clearRows();
    int k=0,orders=0;
    for(int i=0;i<16;++i) if(i%5) r[0][i]=(mask>>k++)&1;
    for(int a=0;a<4;++a) for(int b=0;b<4;++b) if(a!=b)
      for(int c=0;c<4;++c) if(c!=a && c!=b) {
        int d=6-a-b-c;
        if(!r[0][4*b+a] && !r[0][4*c+a] && !r[0][4*c+b] &&
           !r[0][4*d+a] && !r[0][4*d+b] && !r[0][4*d+c]) ++orders;
      }
    for(int mode=0;mode<3;++mode) {
      assert(run(2,4,0,mode)==(orders>0));
      if(orders) assert(r[4][0]==(orders==1));
    }
    int expected[16]={0};
    for(int a=0;a<4;++a) {
      int queue[5]={a},head=0,tail=1;
      while(head<tail) {
        int u=queue[head++];
        for(int v=0;v<4;++v) if(r[0][4*u+v] && !expected[4*a+v]) {
          expected[4*a+v]=1;
          queue[tail++]=v;
        }
      }
    }
    assert(run(55,4,0,0)==1);
    for(int i=0;i<16;++i) assert(r[0][i]==expected[i]);
    assert(run(55,4,0,1)==1);
    for(int i=0;i<16;++i) assert(r[0][i]==(i%5==0 || expected[i]));
  }
  clearRows();
  int tokens[]={-1,'-',-3,'*',-5},source[]={1,0,3,2,4};
  for(int i=0;i<5;++i) r[0][i]=tokens[i];
  assert(run(56,5,0,0)==5);
  for(int i=0;i<5;++i) assert(r[5][r[7][i]]==source[i]);
  assert(run(56,2,0,0)==-1);
  assert(run(56,1,0,0)==1 && r[7][0]==1);
  clearRows();
  puts("OK: reverse threads, prefix, MST uniqueness, Bellman-Ford, Euler, closure and topology uniqueness");
}

static void checkLinearRecursion(void) {
  // Compare every length-seven push/pop/peek trace with a plain sequence.
  for(int id=57;id<=59;++id) for(int cap=1;cap<=4;++cap)
    for(int mask=0;mask<2187;++mask) {
      int data[4],used=0,code=mask,valid[7]={0},answer[7]={0};
      for(int j=0;j<7;++j) {
        int op=r[0][j]=1+code%3;
        code/=3;
        r[1][j]=j-3;
        if(op==1) {
          if(used==cap) continue;
          data[used++]=j-3;
        } else {
          if(used==0) continue;
          answer[j]=data[id==58?0:used-1];
          if(op==2) {
            --used;
            if(id==58) for(int k=0;k<used;++k) data[k]=data[k+1];
          }
        }
        valid[j]=1;
      }
      assert(run(id,7,cap,0)==used);
      for(int j=0;j<7;++j) {
        assert(r[7][j]==valid[j]);
        if(valid[j] && r[0][j]!=1) assert(r[6][j]==answer[j]);
      }
    }
  clearRows();
  int ops[]={5,1,6,4,5,6,2};
  for(int j=0;j<7;++j) r[0][j]=ops[j];
  assert(run(57,7,1,0)==0 && r[6][0] && r[6][2] && r[6][4] && !r[6][5] && !r[7][6]);
  assert(run(57,7,0,0)<0 && run(59,7,13,0)<0);
  // Check both operand orders including truncation, zero and signed overflow.
  const int values[]={-2147483647-1,-999,-1,0,1,2,7,2147483647};
  for(int ia=0;ia<8;++ia) for(int ib=0;ib<8;++ib) for(int k=0;k<4;++k) {
    int a=values[ia],b=values[ib];
    int op="+-*/"[k];
    long long x=a,y=b;
    long long z=k==0?x+y:k==1?x-y:k==2?x*y:y?x/y:0;
    int good=(k!=3 || b!=0) && z>=-2147483648LL && z<=2147483647LL;
    for(int id=60;id<=61;++id) {
      clearRows();
      r[1][id==60?0:1]=op;
      r[0][id==60?1:0]=a;
      r[0][2]=b;
      assert(run(id,3,0,0)==good);
      if(good) assert(r[2][0]==z);
    }
  }
  clearRows();
  int expr[]={'(',0,'-',0,')','*',0,'/',0,'+',0};
  int operands[]={0,20,0,5,0,0,3,0,2,0,1};
  for(int i=0;i<11;++i) {r[1][i]=expr[i]; r[0][i]=operands[i];}
  assert(run(61,11,0,0) && r[2][0]==23);
  assert(!run(61,4,0,0) && !run(61,10,0,0));
  r[1][0]=0;
  assert(!run(61,11,0,0));
  clearRows();
  assert(!run(60,2,0,0));
  r[1][0]='/';
  assert(!run(60,2,0,0));
  for(int n=1;n<=8;++n) {
    assert(run(62,n,0,0)==(1<<n)-1);
    for(int d=1;d<=n;++d) assert(r[0][d]==2);
  }
  assert(run(62,0,0,0)<0 && run(62,9,0,0)<0);
  const int fib[]={0,1,1,2,3,5,8,13,21,34,55};
  int fact=1;
  for(int n=0;n<=12;++n) {
    if(n) fact*=n;
    assert(run(63,n,0,0)==fact && r[0][1]==fact);
    if(n<=10) assert(run(63,n,0,1)==fib[n] && r[0][1]==fib[n]);
  }
  assert(run(63,13,0,0)<0 && run(63,11,0,1)<0);
  clearRows();
  puts("OK: 26244 stack/queue traces, prefix and infix, Hanoi and recursive/iterative comparisons");
}

static void checkExpressions(void) {
  // A - (B - C), using the original token positions as node identities.
  const char forms[3][8]={"-A-BC","A-(B-C)","ABC--"};
  for (int order=0;order<3;++order) {
    clearRows();
    const char *s=forms[order];
    int n=0;
    while (s[n]) {
      int c=s[n];
      r[0][++n]=c>='A' ? -1 : c;
    }
    assert(run(64,n,order,0)>0);
    for (int j=0;j<3;++j) {
      assert(r[10][j]==(j==1?7:5));
      for (int i=0;i<r[10][j];++i) {
        int p=r[7+j][i];
        assert((p==-1?'(':p==-2?')':s[p-1])==forms[j][i]);
      }
    }
  }
  assert(run(64,4,2,0)==-1);
  assert(run(64,5,0,0)==-1);
  assert(run(64,5,1,0)==-1);
}

int main(void) {
  checkExpressions();
  checkLinearRecursion();
  checkGraphExtensions();
  checkPointerLessons();
  checkStrings();
  checkSparseOps();
  checkTreeApps();
  checkAnalysis();
  checkGraphStorage();
  checkTreeLessons();
  checkQueueLessons();
  checkMatrixLessons();
  checkTables();
  checkSharedStack();
  checkExpressionTree();
  check_linkedList();
  check_queue();
  check_evaluate();
  checkStacks();
  checkMergePlans();
  checkExternal();
  checkUnionFind();
  checkThreads();
  int weights[] = {0,5,9,12,13,16,45};
  for (int i=1;i<=6;i++) r[0][i]=weights[i];
  for (int i=0;i<6;i++) r[6][i]=i+1;
  assert(run(0,6,6,0)==224);
  for (int i=0;i<6;i++) assert(r[8][i]==i+1);
  clearRows();
  for (int i=1;i<=12;i++) r[0][i]=1;
  for (int i=0;i<20;i++) r[6][i]=i%12+1;
  assert(run(0,12,20,0)==44);
  for (int i=0;i<20;i++) assert(r[8][i]==i%12+1);
  clearRows();
  for(int i=1;i<=5;i++) r[1][i]=" ABABC"[i];
  for(int i=1;i<=9;i++) r[0][i]=" ABABABCAB"[i];
  for(int mode=0;mode<=2;mode++) assert(run(1,9,5,mode)==3);
  assert(r[2][5]==3 && r[3][3]==0 && r[3][4]==1);
  for (int n=1;n<=7;n++) for (int m=1;m<=5;m++)
    for (int s=0;s<(1<<n);s++) for (int t=0;t<(1<<m);t++) {
      for(int i=1;i<=n;i++) r[0][i]=(s>>(i-1))&1;
      for(int j=1;j<=m;j++) r[1][j]=(t>>(j-1))&1;
      int expected=run(1,n,m,0);
      assert(run(1,n,m,1)==expected && run(1,n,m,2)==expected);
    }
  clearRows();
  for (int mask=0;mask<4096;mask++) {
    int bit=0;
    for(int u=0;u<4;u++) for(int v=0;v<4;v++)
      if(u!=v) r[0][4*u+v]=(mask>>bit++)&1;
    int ok=run(2,4,0,0);
    for (int mode=0;mode<3;mode++) {
      assert(run(2,4,0,mode)==ok);
      if(!ok) continue;
      int pos[4]={0};
      for(int i=0;i<4;i++) pos[r[3][i]]=i;
      for(int u=0;u<4;u++) for(int v=0;v<4;v++) if(r[0][4*u+v])
        assert(mode==2 ? pos[u]>pos[v] : pos[u]<pos[v]);
    }
  }
  clearRows();
  for(int i=0;i<256;i++) r[0][i]=-1;
  r[0][1]=3; r[0][2]=2; r[0][7]=4; r[0][11]=5;
  assert(run(3,4,0,0)==7 && r[7][0]==2);
  r[0][11]=3;
  assert(run(3,4,0,0)==7 && r[7][0]==1 && r[4][11]==2);
  r[0][12]=1;
  assert(run(3,4,0,0)==-1 && r[7][0]==0);
  for(int mask=0;mask<1024;mask++){
    for(int i=0;i<25;i++) r[0][i]=-1;
    int bit=0;
    for(int u=0;u<5;u++) for(int v=u+1;v<5;v++){
      if(mask&(1<<bit)) r[0][u*5+v]=(bit+mask)%7;
      ++bit;
    }
    int best=0,paths=0;
    for(int set=1;set<32;set++){
      int first=-1,last=-1,sum=0,ok=1;
      for(int i=0;i<5;i++) if(set&(1<<i)){
        if(first<0) first=i;
        if(last>=0){
          int w=r[0][last*5+i];
          if(w<0) ok=0;
          sum+=w;
        }
        last=i;
      }
      for(int i=0;i<5;i++)
        if(r[0][i*5+first]>=0 || r[0][last*5+i]>=0) ok=0;
      if(!ok || first==last) continue;
      if(sum>best){ best=sum;paths=0; }
      if(sum==best) ++paths;
    }
    assert(run(3,5,0,0)==best && r[7][0]==paths);
  }
  puts("OK: graph storage, iterative trees, forest conversions and traversals, linked stack, linked queue, deque, stack order, matrix, tables, shared stack, linkedList, queue, evaluate, brackets, postfix, huff, kmp, topo, critical, threaded, unionFind, replacement, loser tree, optimal merge and multi-pass");
  return 0;
}
#endif

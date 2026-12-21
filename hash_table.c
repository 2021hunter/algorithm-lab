// 散列表。head 存输入序号，-1 为空。开放定址每槽一项，拉链法使用 next。
#include <stdbool.h>
enum { Max = 31, Deleted = -2 };
enum { Linear, Square, DoubleHash, Random, Chain };
enum { Address, Remainder, Analysis, Middle };
static int keys[Max], m, p, base, method, strategy, places, seed;
static int offsets[Max], count, diversity[4], domain;
typedef struct {
  int head[Max], next[Max], cost[Max], failure[Max];
  int n, successSum, failureSum, cases, skipped;
} Table;
static Table T;

#ifdef __wasm__
extern void report(int line, int turn, int home, int addr, int id,
                   int length, int delta, int aux, const Table *table);
#define TRACE(tag,addr,id,delta,aux) report(__LINE__, turn, h, addr, id, length, delta, aux, &T)
#define RESIZE(tag) report(__LINE__, -3, -1, -1, -1, 0, 0, 0, &T)
#else
#define TRACE(...) ((void)0)
#define RESIZE(...) ((void)0)
#endif

static int mod(int k, int n) { return (k % n + n) % n; }

static int digit(int x, int pos) {
  if (x < 0) x = -x;
  while (--pos) x /= 10;
  return x % 10;
}

// @core direct
int DirectHash(int key) {
  return key - base;
}
// @end

// @core remainder
int ModHash(int key) {
  return (key % p + p) % p;
}
// @end

// @core analysis
int DigitHash(int key, int positions) {
  int value = 0, factor = 1;
  while (positions) {
    int pos = positions % 10;  // 个位为第 1 位
    value += digit(key, pos) * factor;
    factor *= 10;
    positions /= 10;
  }
  return value % m;
}
// @end

// @core middle
int MidSquare(int key) {
  int x = key * key, scale = 10;
  while (scale < m) scale *= 10;
  for (int t = x / scale; t >= 10; t /= 100)
    x /= 10;  // 多余位为奇数时偏右
  return (x % scale) % m;
}
// @end

static int home(int key) {
  if (method == Address) return DirectHash(key);
  if (method == Remainder) return ModHash(key);
  if (method == Analysis) return DigitHash(key, places);
  return MidSquare(key);
}

// @core linear
int LinearOffset(int i) {
  return i;
}
// @end

// @core square
int SquareOffset(int i) {
  int j = (i + 1) / 2;
  return i % 2 ? j * j : -j * j;
}
// @end

static int gcd(int a, int b) {
  while (b) {
    int t = a % b;
    a = b;
    b = t;
  }
  return a;
}

// @core double
int SecondHash(int key) {
  int d = 1 + mod(key, m - 1);
  while (gcd(d, m) != 1)
    d = d % (m - 1) + 1;
  return d;
}
// @end

// @core random
void Shuffle(unsigned state) {
  for (int i = 0; i < m; ++i) offsets[i] = i;
  for (int i = m - 1; i > 1; --i) {
    state = state * 1664525u + 1013904223u;
    int j = 1 + (int)((state >> 8) % (unsigned)i);
    int t = offsets[i];
    offsets[i] = offsets[j];
    offsets[j] = t;
  }
}
// @end

static void prepare(void) {
  count = m;
  if (strategy == Random) Shuffle((unsigned)seed);
  else if (strategy == Square) {
    bool seen[Max] = {false};
    count = 0;
    for (int i = 0; i <= 2 * (m / 2); ++i) {
      int d = SquareOffset(i), index = mod(d, m);
      if (!seen[index]) offsets[count++] = d;
      seen[index] = true;
    }
  } else {
    for (int i = 0; i < m; ++i) offsets[i] = LinearOffset(i);
  }
}

// @core asl
void Measure(void) {
  T.successSum = T.failureSum = T.cases = 0;
  for (int h = 0; h < m; ++h) {
    int depth = 0;
    for (int j = T.head[h]; j >= 0; j = T.next[j]) {
      if (strategy == Chain) T.cost[j] = ++depth;
      T.successSum += T.cost[j];
    }
    T.failure[h] = 0;
    if (h >= domain || (method == Address && T.head[h] >= 0))
      continue;
    int limit = strategy == DoubleHash ? m - 1 : 1;
    for (int d = 1; d <= limit; ++d) {
      if (gcd(d, m) != 1) continue;
      int length = depth;
      if (strategy != Chain) {
        for (int i = 0; i < count; ++i) {
          ++length;
          if (T.head[mod(h + offsets[i] * d, m)] == -1) break;
        }
      }
      T.failure[h] += length;
      T.failureSum += length;
      ++T.cases;
    }
  }
}
// @end

// @core open
// turn ≥ 0 为插入，-1 为查询，-2 为删除。Deleted 标记已删槽。
int Probe(int key, int turn) {
  int h = home(key), length = 0;
  int vacant = -1, distance = 0;
  int d = strategy == DoubleHash ? SecondHash(key) : 1;
  if (h < 0 || h >= m) {
    TRACE(RANGE,-1,-1,0,0);
    return -1;
  }
  for (int i = 0; i < count; ++i) {
    int delta = offsets[i] * d;
    int a = mod(h + delta, m);
    int j = T.head[a];
    ++length;
    TRACE(PROBE,a,j,delta,d);
    if (j == Deleted) {
      if (vacant < 0) { vacant = a; distance = length; }
      TRACE(TOMB,a,j,delta,d);
      continue;
    }
    if (j == -1) {
      if (turn < 0) {
        TRACE(EMPTY,a,j,delta,d);
        return -1;
      }
      if (vacant < 0) { vacant = a; distance = length; }
      break;
    }
    if (keys[j] == key) {
      if (turn == -2) {
        T.head[a] = Deleted;
        T.cost[j] = 0;
        --T.n;
        Measure();
        TRACE(MARK,a,j,delta,d);
      } else {
        TRACE(HIT,a,j,delta,d);
      }
      return a;
    }
  }
  if (turn >= 0 && vacant >= 0) {
    T.cost[turn] = distance;
    T.head[vacant] = turn;
    ++T.n;
    Measure();
    TRACE(WRITE,vacant,turn,0,d);
    return vacant;
  }
  if (turn >= 0) ++T.skipped;
  TRACE(EXHAUST,-1,-1,0,d);
  return -1;
}
// @end

// @core chain
// turn ≥ 0 为插入，-1 为查询，-2 为删除。
int ChainSearch(int key, int turn) {
  int h = home(key), length = 0;
  if (h < 0 || h >= m) {
    TRACE(RANGE,-1,-1,0,0);
    return -1;
  }
  int prev = -1;
  for (int j = T.head[h]; j != -1 && length < T.n; j = T.next[j]) {
    ++length;
    TRACE(COMPARE,h,j,0,0);
    if (keys[j] == key) {
      if (turn == -2) {
        if (prev == -1) T.head[h] = T.next[j];
        else T.next[prev] = T.next[j];
        T.cost[j] = 0;
        --T.n;
        Measure();
        TRACE(UNLINK,h,j,prev,0);
      } else {
        TRACE(HIT,h,j,0,0);
      }
      return h;
    }
    prev = j;
  }
  if (turn < 0) {
    TRACE(END,h,-1,0,0);
    return -1;
  }
  T.next[turn] = T.head[h];
  T.head[h] = turn;
  ++T.n;
  Measure();
  TRACE(LINK,h,turn,0,0);
  return h;
}
// @end

static int accessKey(int key, int turn) {
#ifdef __wasm__
  int h = home(key);
  report(0, turn, h, h, -1, 0, 0, places, &T);
#endif
  return strategy == Chain ? ChainSearch(key, turn) : Probe(key, turn);
}

int *values(void) { return keys; }
int *digits(void) { return diversity; }
int *sequence(void) { return offsets; }
int capacity(void) { return count; }
int start(void) { return base; }
int buckets(void) { return domain; }

int build(int n, int size, int fn, int mode, int divisor, int pos, int randomSeed) {
  m = size;
  method = fn;
  strategy = mode;
  p = divisor;
  seed = randomSeed;
  base = keys[0];
  int largest = base;
  for (int i = 0; i < n; ++i) {
    if (keys[i] < base) base = keys[i];
    if (keys[i] > largest) largest = keys[i];
    T.head[i] = T.next[i] = -1;
    T.cost[i] = 0;
  }
  for (int i = n; i < m; ++i) T.head[i] = -1;
  if (fn == Address && largest - base >= m) return -2;
  places = pos;
  domain = fn == Remainder ? p : m;
  if (fn == Analysis) {
    int first = 0, second = 0;
    for (int k = 0; k < 4; ++k) {
      int seen = 0;
      diversity[k] = 0;
      for (int i = 0; i < n; ++i) {
        int bit = 1 << digit(keys[i], k + 1);
        if (!(seen & bit)) ++diversity[k];
        seen |= bit;
      }
      if (diversity[k] > diversity[first]) {
        second = first;
        first = k;
      } else if (second == first || diversity[k] > diversity[second]) second = k;
    }
    if (!pos) places = m <= 10 ? first + 1 :
      (first > second ? 10 * (first + 1) + second + 1 : 10 * (second + 1) + first + 1);
    if (places < 10 && m > 10) domain = 10;
  }
  T.n = T.skipped = 0;
  prepare();
  Measure();
  for (int i = 0; i < n; ++i) {
    accessKey(keys[i], i);
  }
  return 0;
}

int query(int key) { return accessKey(key, -1); }
int removeKey(int key) { return accessKey(key, -2); }
int appendKey(int i, int key) {
  if (i >= Max || i < 0) return -1;
  keys[i] = key;
  T.next[i] = -1;
  T.cost[i] = 0;
  return accessKey(key, i);
}
int divisor(void) { return p; }
int sizeNow(void) { return m; }

// @core rehash
int Rehash(int size, int n) {
  if (size < m || size > Max) return -1;
  int live[Max], total = 0;
  for (int i = 0; i < n; ++i)
    if (T.cost[i]) live[total++] = i;
  RESIZE(OLD);
  if (method == Remainder && size > m) {
    p = size;
    for (int d = 2; d * d <= p; ++d)
      if (p % d == 0) { --p; d = 1; }
  }
  m = size;
  domain = method == Remainder ? p :
           method == Analysis && places < 10 && m > 10 ? 10 : m;
  for (int i = 0; i < Max; ++i) {
    T.head[i] = T.next[i] = -1;
    T.cost[i] = 0;
  }
  T.n = 0;
  prepare();
  Measure();
  RESIZE(NEW);
  for (int i = 0; i < total; ++i) {
    int j = live[i];
    if (accessKey(keys[j], j) < 0) return -1;
  }
  RESIZE(MIGRATED);
  return total;
}
// @end

int run(int n, int key, int size, int fn, int mode, int divisor, int pos, int randomSeed) {
  if (build(n, size, fn, mode, divisor, pos, randomSeed) == -2) return -2;
  return query(key);
}

#ifndef __wasm__
#include <assert.h>
#include <stdio.h>

static void verify(int n) {
  int seen[Max] = {0}, total = 0, sum = 0;
  for (int h = 0; h < m; ++h) {
    int depth = 0;
    for (int j = T.head[h]; j >= 0; j = T.next[j]) {
      assert(j >= 0 && j < n && !seen[j]);
      seen[j] = 1;
      ++total;
      ++depth;
      assert(accessKey(keys[j], -1) == h);
      if (strategy == Chain) {
        assert(home(keys[j]) == h && depth == T.cost[j]);
      } else {
        int d = strategy == DoubleHash ? SecondHash(keys[j]) : 1;
        assert(T.cost[j] > 0 && T.cost[j] <= count && depth == 1);
        assert(mod(home(keys[j]) + offsets[T.cost[j] - 1] * d, m) == h);
      }
      sum += T.cost[j];
    }
  }
  assert(total == T.n && sum == T.successSum && T.n + T.skipped == n);
  assert(T.failureSum >= 0 && T.failureSum <= T.cases * Max);
  for (int i = 0; i < count; ++i)
    for (int j = 0; j < i; ++j) assert(mod(offsets[i] - offsets[j], m));
  if (strategy != Square) assert(count == m);
}

int main(void) {
  for (int i = 0; i < Max; ++i) keys[i] = 1 + 5 * i;
  assert(run(3, 16, 5, Remainder, Linear, 5, 0, 7) == -1);
  assert(T.successSum == 6 && T.failureSum == 11 && T.cases == 5);
  assert(run(3, 1, 5, Remainder, Chain, 5, 0, 7) == 1);
  assert(T.successSum == 6 && T.cost[0] == 3 && T.failureSum == 3);
  assert(run(4, 16, 4, Remainder, Square, 2, 0, 7) >= 0);
  for (int i = 0; i < 4; ++i) keys[i] = 4 * i;
  assert(run(4, 12, 4, Remainder, Square, 4, 0, 7) == -1);
  assert(T.n == 3 && T.skipped == 1 && T.cases == 4);
  assert(run(2, -1, 4, Address, Linear, 4, 0, 7) == -2);
  keys[0] = keys[1] = 0;
  assert(run(2, 0, 11, Analysis, Chain, 11, 31, 7) == 0 && T.n == 1);
  assert(DigitHash(-1234, 31) == 24 % 11);
  assert(MidSquare(123) == 12 % 11 && MidSquare(12) == 44 % 11);
  int tests = 0;
  for (int a = 0; a < 4; ++a)
    for (int b = 0; b < 5; ++b)
      for (int size = 2; size <= Max; ++size) {
        int n = a == Address ? size : Max;
        for (int i = 0; i < n; ++i)
          keys[i] = a == Address ? i - 16 : (i - 14) * size;
        run(n, -9999, size, a, b, size, 0, 19);
        verify(n);
        if (a == Address) assert(T.cases == 0 && T.n == n);
        if (b == Chain) assert(T.n == n);
        if (a == Remainder && b != Square && b != Chain)
          assert(T.n == m && T.failureSum == m * T.cases);
        ++tests;
      }
  for (int b = 0; b <= Chain; ++b) {
    keys[0] = 1; keys[1] = 6; keys[2] = 11;
    run(3, 1, 7, Remainder, b, 5, 0, 19);
    assert(removeKey(6) >= 0 && T.n == 2 && !T.cost[1]);
    assert(query(11) >= 0 && removeKey(6) == -1);
    assert(appendKey(3, 11) >= 0 && T.n == 2);
    assert(appendKey(4, 16) >= 0 && T.n == 3);
    assert(Rehash(13, 5) == 3 && m == 13 && p == 13);
    assert(query(1) >= 0 && query(16) >= 0 && query(11) >= 0 && query(6) < 0);
    assert(Rehash(13, 5) == 3);
  }
  assert(run(3, 11, 5, Remainder, Linear, 5, 0, 7) == 3);
  assert(removeKey(1) == 1 && T.head[1] == Deleted && T.successSum == 5);
  assert(appendKey(3, 16) == 1 && T.cost[3] == 1);
  assert(run(3, 1, 7, Remainder, Linear, 5, 0, 7) == 1);
  assert(removeKey(1) == 1 && Rehash(7, 3) == 2 && p == 5);
  assert(T.head[1] != Deleted && T.successSum == 3);
  for (int i = 0; i < 3; ++i) assert(removeKey(keys[i]) >= 0 || !i);
  assert(T.n == 0 && Rehash(9, 3) == 0 && p == 7);
  printf("OK: %d hash configurations, probes, chains and ASL\n", tests);
  return 0;
}
#endif

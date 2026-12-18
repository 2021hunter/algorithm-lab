#include <iostream>
#include <iomanip>
#include <utility>

using ElemType = double;

void BubbleSort(ElemType A[], int n) {
  for (int i = 0; i < n - 1; ++i) {
    bool flag = false;
    for (int j = 0; j < n - 1 - i; ++j) {
      if (A[j] > A[j + 1]) {
        std::swap(A[j], A[j + 1]);
        flag = true;
      }
    }
    if (!flag) return;
  }
}

void BubbleSortRightToLeft(ElemType A[], int n) {
  for (int i = 0; i < n - 1; ++i) {
    bool flag = false;
    for (int j = n - 1; j > i; --j) {
      if (A[j - 1] > A[j]) {
        std::swap(A[j - 1], A[j]);
        flag = true;
      }
    }
    if (!flag) return;
  }
}

int Partition(ElemType A[], int low, int high) {
  ElemType pivot = A[low];
  while (low < high) {
    while (low < high && A[high] >= pivot) --high;
    A[low] = A[high];
    while (low < high && A[low] <= pivot) ++low;
    A[high] = A[low];
  }
  A[low] = pivot;
  return low;
}

void QuickSort(ElemType A[], int low, int high) {
  if (low < high) {
    int pivotpos = Partition(A, low, high);
    QuickSort(A, low, pivotpos - 1);
    QuickSort(A, pivotpos + 1, high);
  }
}

void SelectSort(ElemType A[], int n) {
  for (int i = 0; i < n - 1; ++i) {
    int min = i;
    for (int j = i + 1; j < n; ++j) {
      if (A[j] < A[min]) min = j;
    }
    if (min != i) {
      std::swap(A[i], A[min]);
    }
  }
}

void SelectSortMax(ElemType A[], int n) {
  for (int i = n - 1; i > 0; --i) {
    int max = i;
    for (int j = i - 1; j >= 0; --j) {
      if (A[j] > A[max]) max = j;
    }
    if (max != i) {
      std::swap(A[i], A[max]);
    }
  }
}

void InsertSort(ElemType A[], int n) {
  for (int i = 2; i <= n; ++i) {
    if (A[i] < A[i - 1]) {
      A[0] = A[i];  // 哨兵
      int j = i - 1;
      while (A[0] < A[j]) {
        A[j + 1] = A[j];
        --j;
      }
      A[j + 1] = A[0];
    }
  }
}

void BinaryInsertSort(ElemType A[], int n) {
  for (int i = 2; i <= n; ++i) {
    A[0] = A[i];
    int low = 1, high = i - 1;
    while (low <= high) {
      const auto mid = low + (high - low) / 2;
      if (A[0] < A[mid])
        high = mid - 1;
      else
        low = mid + 1;  // 相等时向右找
    }
    for (int j = i - 1; j >= low; --j) {
      A[j + 1] = A[j];
    }
    A[low] = A[0];
  }
}

void ShellSort(ElemType A[], int n, int fixed) {
  const int gaps[] = {5, 3, 1, 0};  // 0 表示增量序列结束
  int k = 0;
  for (int dk = fixed ? gaps[0] : n / 2; dk >= 1;
       dk = fixed ? gaps[++k] : dk / 2) {
    for (int i = dk + 1; i <= n; ++i) {
      if (A[i] < A[i - dk]) {
        A[0] = A[i];
        int j = i - dk;
        do {
          A[j + dk] = A[j];
          j -= dk;
        } while (j > 0 && A[0] < A[j]);
        A[j + dk] = A[0];
      }
    }
  }
}

void Merge(ElemType A[], ElemType B[],
           int low, int mid, int high) {
  int i = low, j = mid + 1, k = low;
  for (int p = low; p <= high; ++p)
    B[p] = A[p];
  while (i <= mid && j <= high) {
    if (B[i] <= B[j]) {
      A[k++] = B[i++];
    } else {
      A[k++] = B[j++];
    }
  }
  while (i <= mid) {
    A[k++] = B[i++];
  }
  while (j <= high) {
    A[k++] = B[j++];
  }
}

void MergeSort(ElemType A[], ElemType B[],
               int low, int high) {
  if (low < high) {
    int mid = low + (high - low) / 2;
    MergeSort(A, B, low, mid);
    MergeSort(A, B, mid + 1, high);
    Merge(A, B, low, mid, high);
  }
}

void HeapAdjust(ElemType A[], int k, int len) {
  A[0] = A[k];  // 暂存待调整的结点
  for (int i = 2 * k; i <= len; i *= 2) {
    if (i < len && A[i] < A[i + 1]) ++i;
    if (A[0] >= A[i]) break;
    A[k] = A[i];
    k = i;
  }
  A[k] = A[0];
}

void BuildMaxHeap(ElemType A[], int len) {
  for (int k = len / 2; k >= 1; --k)
    HeapAdjust(A, k, len);
}

void HeapSort(ElemType A[], int len) {
  BuildMaxHeap(A, len);
  for (int i = len; i > 1; --i) {
    std::swap(A[1], A[i]);
    if (i > 2) HeapAdjust(A, 1, i - 1);
  }
}

void MinHeapAdjust(ElemType A[], int k, int len) {
  A[0] = A[k];  // 暂存待调整的结点
  for (int i = 2 * k; i <= len; i *= 2) {
    if (i < len && A[i] > A[i + 1]) ++i;
    if (A[0] <= A[i]) break;
    A[k] = A[i];
    k = i;
  }
  A[k] = A[0];
}

void BuildMinHeap(ElemType A[], int len) {
  for (int k = len / 2; k >= 1; --k)
    MinHeapAdjust(A, k, len);
}

void MinHeapSort(ElemType A[], int len) {
  BuildMinHeap(A, len);
  for (int i = len; i > 1; --i) {
    std::swap(A[1], A[i]);
    if (i > 2) MinHeapAdjust(A, 1, i - 1);
  }
}

// 最多 64 个整数，绝对值不超过 999999。
void RadixSort(int A[], int n) {
  int B[64], next[64], head[10], tail[10];
  int base = 0, cap = A[0];
  for (int i = 0; i < n; ++i) {
    if (A[i] < base) base = A[i];
    if (A[i] > cap) cap = A[i];
  }
  // 负数整体平移，用非负键从低位到高位排序。
  int place = 1;
  do {
    for (int d = 0; d < 10; ++d)
      head[d] = tail[d] = -1;
    for (int i = 0; i < n; ++i) {
      B[i] = A[i];
      int d = (B[i] - base) / place % 10;
      next[i] = -1;
      if (head[d] == -1) head[d] = i;
      else next[tail[d]] = i;
      tail[d] = i;
    }
    int k = 0;
    for (int d = 0; d < 10; ++d)
      for (int p = head[d]; p != -1; p = next[p]) {
        A[k++] = B[p];
      }
    place *= 10;
  } while ((cap - base) / place > 0);
}

// 最多 64 个整数，绝对值不超过 999999。
static int SplitMSD(int A[], int B[], int next[], int end[],
                    int lo, int hi, int place, int base) {
  int head[10], tail[10];
  // 当前区间为 [lo, hi)，同桶保持入队顺序。
  for (int d = 0; d < 10; ++d)
    head[d] = tail[d] = -1;
  for (int i = lo; i < hi; ++i) {
    B[i] = A[i];
    int d = (B[i] - base) / place % 10;
    next[i] = -1;
    if (head[d] == -1) head[d] = i;
    else next[tail[d]] = i;
    tail[d] = i;
  }
  int k = lo, groups = 0;
  for (int d = 0; d < 10; ++d) {
    if (head[d] == -1) continue;
    int first = k;
    for (int p = head[d]; p != -1; p = next[p]) {
      A[k++] = B[p];
    }
    end[first] = k;
    if (place > 1 && k - first > 1) ++groups;
  }
  return groups;
}

void RadixSortMSD(int A[], int n) {
  if (n < 2) return;
  int B[64], next[64], base = 0, cap = A[0];
  for (int i = 0; i < n; ++i) {
    if (A[i] < base) base = A[i];
    if (A[i] > cap) cap = A[i];
  }
  int place = 1;
  while ((cap - base) / place >= 10) place *= 10;
  // end[lo] 是分组右端点（不含）。同一数位的所有组共用一轮。
  int end[64], groups = 1;
  end[0] = n;
  while (place > 0 && groups > 0) {
    int pending = 0;
    for (int lo = 0; lo < n; ) {
      int hi = end[lo];  // 分桶前记住原组的边界
      if (hi - lo > 1) {
        pending += SplitMSD(A, B, next, end, lo, hi, place, base);
      }
      lo = hi;
    }
    groups = pending;
    place /= 10;
  }
}

// 最多 64 个整数，最大值与最小值之差不超过 255。
void CountingSort(int A[], int n) {
  int C[256], B[64];
  int lo = A[0], hi = A[0];
  for (int i = 1; i < n; ++i) {
    if (A[i] < lo) lo = A[i];
    if (A[i] > hi) hi = A[i];
  }
  int range = hi - lo + 1;
  for (int d = 0; d < range; ++d) C[d] = 0;
  for (int i = 0; i < n; ++i) {
    int d = A[i] - lo;
    ++C[d];
  }
  for (int d = 1; d < range; ++d) {
    C[d] += C[d - 1];
  }
  // 从后往前放置，相等元素保持原有次序。
  for (int i = n - 1; i >= 0; --i) {
    int d = A[i] - lo;
    int p = --C[d];
    B[p] = A[i];
  }
  for (int i = 0; i < n; ++i) {
    A[i] = B[i];
  }
}

int main() {
  std::cout << std::setprecision(15);
  {
    std::cout << "RadixSort  ";
    int A[] = {42, 18, 67, 35, 82, 54, 26, 73, 48, 91, 31, 60};
    const int n = (int)(sizeof A / sizeof A[0]);
    RadixSort(A, n);
    for (int i = 0; i < n; ++i)
      std::cout << A[i] << ' ';
    std::cout << '\n';
  }
  {
    std::cout << "RadixSortMSD  ";
    int A[] = {42, 18, 67, 35, 82, 54, 26, 73, 48, 91, 31, 60};
    const int n = (int)(sizeof A / sizeof A[0]);
    RadixSortMSD(A, n);
    for (int i = 0; i < n; ++i)
      std::cout << A[i] << ' ';
    std::cout << '\n';
  }
  {
    std::cout << "CountingSort  ";
    int A[] = {42, 18, 67, 35, 82, 54, 26, 73, 48, 91, 31, 60};
    const int n = (int)(sizeof A / sizeof A[0]);
    CountingSort(A, n);
    for (int i = 0; i < n; ++i)
      std::cout << A[i] << ' ';
    std::cout << '\n';
  }
  {
    std::cout << "BubbleSort  ";
    ElemType A[] = {42, 18, 67, 35, 82, 54, 26, 73, 48, 91, 31, 60};
    const int n = (int)(sizeof A / sizeof A[0]);
    BubbleSort(A, n);
    for (int i = 0; i < n; ++i)
      std::cout << A[i] << ' ';
    std::cout << '\n';
  }
  {
    std::cout << "BubbleSortRightToLeft  ";
    ElemType A[] = {42, 18, 67, 35, 82, 54, 26, 73, 48, 91, 31, 60};
    const int n = (int)(sizeof A / sizeof A[0]);
    BubbleSortRightToLeft(A, n);
    for (int i = 0; i < n; ++i)
      std::cout << A[i] << ' ';
    std::cout << '\n';
  }
  {
    std::cout << "QuickSort  ";
    ElemType A[] = {42, 18, 67, 35, 82, 54, 26, 73, 48, 91, 31, 60};
    const int n = (int)(sizeof A / sizeof A[0]);
    QuickSort(A, 0, n - 1);
    for (int i = 0; i < n; ++i)
      std::cout << A[i] << ' ';
    std::cout << '\n';
  }
  {
    std::cout << "SelectSort  ";
    ElemType A[] = {42, 18, 67, 35, 82, 54, 26, 73, 48, 91, 31, 60};
    const int n = (int)(sizeof A / sizeof A[0]);
    SelectSort(A, n);
    for (int i = 0; i < n; ++i)
      std::cout << A[i] << ' ';
    std::cout << '\n';
  }
  {
    std::cout << "SelectSortMax  ";
    ElemType A[] = {42, 18, 67, 35, 82, 54, 26, 73, 48, 91, 31, 60};
    const int n = (int)(sizeof A / sizeof A[0]);
    SelectSortMax(A, n);
    for (int i = 0; i < n; ++i)
      std::cout << A[i] << ' ';
    std::cout << '\n';
  }
  {
    std::cout << "InsertSort  ";
    ElemType A[] = {0, 49, 38, 65, 97, 76, 13, 27, 49};
    const int n = (int)(sizeof A / sizeof A[0]) - 1;
    InsertSort(A, n);
    for (int i = 1; i <= n; ++i)
      std::cout << A[i] << ' ';
    std::cout << '\n';
  }
  {
    std::cout << "BinaryInsertSort  ";
    ElemType A[] = {0, 49, 38, 65, 97, 76, 13, 27, 49};
    const int n = (int)(sizeof A / sizeof A[0]) - 1;
    BinaryInsertSort(A, n);
    for (int i = 1; i <= n; ++i)
      std::cout << A[i] << ' ';
    std::cout << '\n';
  }
  {
    std::cout << "ShellSort  ";
    ElemType A[] = {0, 49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
    const int n = (int)(sizeof A / sizeof A[0]) - 1;
    ShellSort(A, n, 1);
    for (int i = 1; i <= n; ++i)
      std::cout << A[i] << ' ';
    std::cout << '\n';
  }
  {
    std::cout << "MergeSort  ";
    ElemType A[] = {42, 18, 67, 35, 82, 54, 26, 73, 48, 91, 31, 60};
    const int n = (int)(sizeof A / sizeof A[0]);
    ElemType B[sizeof A / sizeof A[0]];
    MergeSort(A, B, 0, n - 1);
    for (int i = 0; i < n; ++i)
      std::cout << A[i] << ' ';
    std::cout << '\n';
  }
  {
    std::cout << "HeapSort  ";
    ElemType A[] = {0, 42, 18, 67, 35, 82, 54, 26, 73, 48, 91, 31, 60};
    const int n = (int)(sizeof A / sizeof A[0]) - 1;
    HeapSort(A, n);
    for (int i = 1; i <= n; ++i)
      std::cout << A[i] << ' ';
    std::cout << '\n';
  }
  {
    std::cout << "MinHeapSort  ";
    ElemType A[] = {0, 42, 18, 67, 35, 82, 54, 26, 73, 48, 91, 31, 60};
    const int n = (int)(sizeof A / sizeof A[0]) - 1;
    MinHeapSort(A, n);
    for (int i = 1; i <= n; ++i)
      std::cout << A[i] << ' ';
    std::cout << '\n';
  }
  return 0;
}

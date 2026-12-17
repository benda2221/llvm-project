#define N 100

#ifndef MATMUL_UNROLL_COUNT
#define MATMUL_UNROLL_COUNT 1
#endif

#define PRAGMA_IMPL(x) _Pragma(#x)
#define PRAGMA(x) PRAGMA_IMPL(x)

int a[N][N];
int b[N][N];
int c[N][N];

int main(void) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      c[i][j] = 0;
      a[i][j] = i + j;
      b[i][j] = i - j;
    }
  }

  // Keep the original full-matrix traversal of b.
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      int temp = b[i][j];
      b[i][j] = b[j][i];
      b[j][i] = temp;
    }
  }

  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      PRAGMA(clang loop unroll_count(MATMUL_UNROLL_COUNT))
      for (int k = 0; k < N; k++) {
        c[i][j] += a[i][k] * b[j][k];
      }
    }
  }
  return 0;
}

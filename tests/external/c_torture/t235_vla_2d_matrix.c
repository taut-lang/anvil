#include <stdio.h>
static int trace_vla(int n) {
    int m[n][n];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) m[i][j] = (i + 1) * (j + 2);
    int tr = 0;
    for (int i = 0; i < n; ++i) tr += m[i][i];
    return tr;
}
int main(void) {
    printf("t235:%d,%d\n", trace_vla(4), trace_vla(6));
    return 0;
}

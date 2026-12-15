// std-parity: lang=c std=c99 diff=1
#include <stdio.h>
static int trace_mat(int n, int m[n][n]) {
    int s = 0;
    for (int i = 0; i < n; i++) s += m[i][i];
    return s;
}
int main(void) {
    int side = 0;
    size_t sz_total = 0;
    int sum = 0;
    for (int n = 2; n <= 5; n++) {
        int a[n][n];
        sz_total += sizeof(a) + sizeof(int[++side]);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                a[i][j] = i * 10 + j + n;
        sum += trace_mat(n, a);
    }
    printf("vla:%d,%zu,%d\n", side, sz_total, sum);
    return 0;
}

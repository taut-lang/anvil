#include <stdio.h>
static int work(int n) {
    int *p = (int *)__builtin_alloca((size_t)n * sizeof(int));
    int s = 0;
    for (int i = 0; i < n; ++i) p[i] = n - i;
    for (int i = 0; i < n; ++i) s += p[i];
    return s;
}
int main(void) {
    int r = work(12) + work(7);
    printf("t60:%d\n", r);
    return (r == 106) ? 0 : 1;
}

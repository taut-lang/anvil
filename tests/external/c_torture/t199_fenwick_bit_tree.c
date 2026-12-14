#include <stdio.h>
static int bit[17];
static void add(int i, int d) { for (; i <= 16; i += i & -i) bit[i] += d; }
static int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }
int main(void) {
    for (int i = 1; i <= 16; ++i) add(i, i * 2);
    add(5, 100); add(12, -30);
    printf("t199:%d,%d,%d\n", sum(4), sum(8), sum(16) - sum(5));
    return 0;
}

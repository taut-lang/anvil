#include <stdio.h>
static int g = 0;
static int step(int d) { g += d; return g; }
int main(void) {
    int r = (step(3), step(5), step(7) * 2);
    int a = 1, b = 2;
    int c = (a += 4, b += a, a + b);
    printf("t80:%d,%d,%d\n", r, g, c);
    return 0;
}

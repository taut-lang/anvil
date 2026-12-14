#include <stdio.h>
static int egcd(int a, int b, int *x, int *y) {
    if (b == 0) { *x = 1; *y = 0; return a; }
    int x1, y1, g = egcd(b, a % b, &x1, &y1);
    *x = y1; *y = x1 - (a / b) * y1;
    return g;
}
int main(void) {
    int x, y, g = egcd(37, 1000, &x, &y);
    int inv = (x % 1000 + 1000) % 1000;
    printf("t190:%d,%d,%d\n", g, inv, (37 * inv) % 1000);
    return 0;
}

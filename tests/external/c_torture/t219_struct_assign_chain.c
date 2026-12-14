#include <stdio.h>
struct Pair { int a; long long b; };
int main(void) {
    struct Pair x = { 7, 100000000000LL }, y, z;
    z = y = x;
    y.a += 1; z.b -= 5;
    printf("t219:%d,%lld|%d,%lld|%d,%lld\n", x.a, x.b, y.a, y.b, z.a, z.b);
    return 0;
}

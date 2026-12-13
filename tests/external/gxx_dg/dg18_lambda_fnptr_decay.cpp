// carve-dg: exec std=c++17 diff=1 expect=dg18:49
#include <stdio.h>
int apply(int (*fn)(int), int x) { return fn(x); }
int main(void) {
    auto sq = [](int v) -> int { return v * v; };
    int (*fp)(int) = sq;
    printf("dg18:%d\n", apply(fp, 7));
    return 0;
}

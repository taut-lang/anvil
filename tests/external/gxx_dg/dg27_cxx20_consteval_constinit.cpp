// carve-dg: exec std=c++20 diff=1 expect=dg27:120,42
#include <stdio.h>
consteval int fact(int n) {
    int r = 1;
    for (int i = 2; i <= n; ++i) r *= i;
    return r;
}
constinit int g_seed = fact(4) + 18;
int main(void) {
    constexpr int f5 = fact(5);
    printf("dg27:%d,%d\n", f5, g_seed);
    return 0;
}

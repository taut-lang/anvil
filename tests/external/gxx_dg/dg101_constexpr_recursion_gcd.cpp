// carve-dg: exec std=c++20 diff=1 expect=dg101:12,21
#include <stdio.h>
constexpr int cgcd(int a, int b) { return b == 0 ? a : cgcd(b, a % b); }
static_assert(cgcd(48, 36) == 12);
int main() {
    constexpr int g1 = cgcd(48, 36);
    int g2 = cgcd(105, 42);
    printf("dg101:%d,%d\n", g1, g2);
    return 0;
}

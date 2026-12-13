// carve-dg: exec std=c++23 diff=1 expect=dg112:100,200
#include <stdio.h>
constexpr int pick_mode(int x) {
    if consteval { return x + 100; } else { return x + 200; }
}
int main() {
    constexpr int c = pick_mode(0);
    volatile int z = 0;
    int r = pick_mode(z);
    printf("dg112:%d,%d\n", c, r);
    return 0;
}

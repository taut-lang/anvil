// carve-dg: exec std=c++23 diff=1 expect=dg186:100,200
#include <stdio.h>
constexpr int pick(int x) {
    if consteval { return x + 100; }
    else { return x + 200; }
}
int main() {
    constexpr int a = pick(0);
    volatile int z = 0;
    int b = pick(z);
    printf("dg186:%d,%d\n", a, b);
    return 0;
}

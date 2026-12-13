// anvil-dg: exec std=c++23 diff=1 expect=dg46:100,1,2,200
#include <stdio.h>
constexpr int f1(int x) { if consteval { return x * 100; } else { return x; } }
constexpr int f2(int x) { if !consteval { return x * 100; } else { return x; } }
int main(void) {
    constexpr int a = f1(1);
    int x = 1;
    int b = f1(x);
    constexpr int c = f2(2);
    int y = 2;
    int d = f2(y);
    printf("dg46:%d,%d,%d,%d\n", a, b, c, d);
    return 0;
}

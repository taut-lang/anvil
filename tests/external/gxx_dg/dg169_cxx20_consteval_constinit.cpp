// carve-dg: exec std=c++20 diff=1 expect=dg169:64,65
#include <stdio.h>
consteval int cube(int x) { return x * x * x; }
constinit int g_val = cube(4);
int main() {
    int a = g_val;
    g_val += 1;
    printf("dg169:%d,%d\n", a, g_val);
    return 0;
}

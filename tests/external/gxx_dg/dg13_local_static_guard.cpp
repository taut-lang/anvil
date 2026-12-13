// anvil-dg: exec std=c++17 diff=1 expect=dg13:1,42,42
#include <stdio.h>
static int g_inits = 0;
int get_singleton(int seed) {
    static int val = (g_inits += 1, seed * 2);
    return val;
}
int main(void) {
    int a = get_singleton(21);
    int b = get_singleton(99);
    printf("dg13:%d,%d,%d\n", g_inits, a, b);
    return 0;
}

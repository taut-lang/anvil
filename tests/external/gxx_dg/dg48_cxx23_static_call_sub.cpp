// carve-dg: exec std=c++23 diff=1 expect=dg48:25,37
#include <stdio.h>
struct FnObj {
    static int operator()(int a, int b) { return a + b; }
    static int operator[](int a, int b) { return a * 10 + b; }
};
int main(void) {
    FnObj f{};
    printf("dg48:%d,%d\n", f(12, 13), f[3, 7]);
    return 0;
}

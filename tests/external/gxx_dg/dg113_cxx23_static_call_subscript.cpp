// carve-dg: exec std=c++23 diff=1 expect=dg113:17,29
#include <stdio.h>
struct Ops {
    static int operator()(int a, int b) { return a + b; }
    static int operator[](int a, int b) { return a * 10 + b; }
};
int main() {
    Ops o;
    printf("dg113:%d,%d\n", o(8, 9), o[2, 9]);
    return 0;
}

// anvil-dg: exec std=c++17 diff=1 expect=dg22:10,20,30,100
#include <stdio.h>
struct Triple { int a; int b; int c; };
int main(void) {
    Triple t{10, 20, 30};
    auto [x, y, z] = t;
    auto& [rx, ry, rz] = t;
    rx = 100;
    printf("dg22:%d,%d,%d,%d\n", x, y, z, t.a);
    return 0;
}

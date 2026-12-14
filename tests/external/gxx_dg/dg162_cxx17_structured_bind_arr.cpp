// carve-dg: exec std=c++17 diff=1 expect=dg162:60,6
#include <stdio.h>
int main() {
    int a[3] = {10, 20, 30};
    auto [x, y, z] = a;
    struct P { int u, v; };
    P p{2, 4};
    auto [u, v] = p;
    printf("dg162:%d,%d\n", x + y + z, u + v);
    return 0;
}

// anvil-dg: exec std=c++23 diff=1 expect=dg47:11,99,22
#include <stdio.h>
struct Cube {
    int a[8];
    int& operator[](int x, int y, int z) { return a[(x * 2 + y) * 2 + z]; }
};
int main(void) {
    Cube c{};
    c[0, 0, 1] = 11;
    c[1, 0, 1] = 99;
    c[1, 1, 0] = 22;
    printf("dg47:%d,%d,%d\n", c[0, 0, 1], c[1, 0, 1], c[1, 1, 0]);
    return 0;
}

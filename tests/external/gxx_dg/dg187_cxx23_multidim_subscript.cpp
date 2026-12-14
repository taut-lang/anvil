// carve-dg: exec std=c++23 diff=1 expect=dg187:14,29
#include <stdio.h>
struct Grid3 {
    int d[27];
    int& operator[](int i, int j, int k) { return d[i * 9 + j * 3 + k]; }
};
int main() {
    Grid3 g{};
    g[1, 1, 2] = 14;
    g[2, 2, 1] = 29;
    printf("dg187:%d,%d\n", g[1, 1, 2], g[2, 2, 1]);
    return 0;
}

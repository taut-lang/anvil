// std-parity: lang=c std=c17 diff=1
#include <stdio.h>
#include <stddef.h>
struct S12 { int a, b, c; };
struct S24 { long long x, y, z; };
struct S20 { int v[5]; };
static int inc1(int x) { return x + 1; }
static int dbl(int x) { return x * 2; }
static int (*choose(int k))(int) { return k ? inc1 : dbl; }
static int sum2d(int (*m)[4], int rows) {
    int s = 0;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < 4; j++) s += m[i][j];
    return s;
}
int main(void) {
    struct S12 a[7];
    struct S24 b[5];
    struct S20 c[9];
    int grid[3][4] = {{1,2,3,4},{5,6,7,8},{9,10,11,12}};
    printf("ptr:%td,%td,%td,%td|%d|%d,%d\n",
           &a[6] - &a[1], &a[1] - &a[6], &b[4] - &b[0], &c[8] - &c[2],
           sum2d(grid, 3), choose(1)(10), choose(0)(10));
    return 0;
}

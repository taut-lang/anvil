#include <stdio.h>
static int sum3x4(int (*m)[4], int rows) {
    int s = 0;
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < 4; c++)
            s += m[r][c] * (r + 1);
    return s;
}
int main(void) {
    int a[3][4] = { {1,2,3,4}, {5,6,7,8}, {9,10,11,12} };
    printf("t83:%d,%d\n", sum3x4(a, 3), (int)sizeof(a[0]));
    return 0;
}

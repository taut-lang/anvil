#include <stdio.h>
static int sum3d(int a[2][3][4]) {
    int s = 0;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 3; ++j)
            for (int k = 0; k < 4; ++k)
                s += a[i][j][k] * (i + 1);
    return s;
}
int main(void) {
    int m[2][3][4];
    int v = 1;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 3; ++j)
            for (int k = 0; k < 4; ++k)
                m[i][j][k] = v++;
    int r = sum3d(m);
    printf("t43:%d\n", r);
    return (r == 522) ? 0 : 1;
}

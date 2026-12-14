#include <stdio.h>
static int diag(int (*m)[4]) { return m[0][0] + m[1][1] + m[2][2] + m[3][3]; }
int main(void) {
    int m[4][4];
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) m[i][j] = i * 10 + j + 1;
    printf("t221:%d\n", diag(m));
    return 0;
}

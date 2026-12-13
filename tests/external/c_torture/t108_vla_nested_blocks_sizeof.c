#include <stdio.h>
static int vla_sum(int r, int c) {
    int m[r][c];
    int s = 0;
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) { m[i][j] = i * 10 + j; s += m[i][j]; }
    return s + (int)sizeof(m);
}
int main(void) {
    printf("t108:%d,%d\n", vla_sum(3, 4), vla_sum(2, 5));
    return 0;
}

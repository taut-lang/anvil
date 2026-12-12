#include <stdio.h>

static int sum_rows(int (*rows)[4], int nrows) {
    int s = 0;
    for (int r = 0; r < nrows; r++) {
        for (int c = 0; c < 4; c++) {
            s += rows[r][c];
        }
    }
    return s;
}

int main(void) {
    int m[3][4] = {
        { 1, 2, 3, 4 },
        { 5, 6, 7, 8 },
        { 9, 10, 11, 12 }
    };
    int cube[2][2][2] = {
        { { 1, 2 }, { 3, 4 } },
        { { 5, 6 }, { 7, 8 } }
    };
    int (*p)[4] = m;
    p += 2;
    int csum = cube[0][1][1] + cube[1][0][1] + cube[1][1][1];
    printf("mdim:%d,%d,%d,%d,%d\n",
           (int)sizeof(m), (int)sizeof(m[0]), sum_rows(m, 3), p[0][3], csum);
    return 0;
}

#include <stdio.h>
int main(void) {
    int a[8] = {7, 2, 3, 0, 5, 10, 3, 12};
    int st[4][8];
    for (int i = 0; i < 8; ++i) st[0][i] = a[i];
    for (int k = 1; k < 4; ++k)
        for (int i = 0; i + (1 << k) <= 8; ++i) {
            int l = st[k-1][i], r = st[k-1][i + (1 << (k-1))];
            st[k][i] = l < r ? l : r;
        }
    int q1 = st[2][0] < st[2][1] ? st[2][0] : st[2][1]; // [0..4]
    int q2 = st[1][4] < st[1][6] ? st[1][4] : st[1][6]; // [4..7]
    printf("t248:%d,%d\n", q1, q2);
    return 0;
}

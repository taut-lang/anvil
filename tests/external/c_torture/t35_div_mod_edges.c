#include <stdio.h>
#include <stdint.h>
int main(void) {
    int a = -7, b = 3;
    int q1 = a / b, r1 = a % b;
    int q2 = 7 / -3, r2 = 7 % -3;
    int q3 = (-2147483647 - 1) / 2;
    unsigned int uq = 0xFFFFFFFFu / 3u, ur = 0xFFFFFFFFu % 3u;
    printf("t35:%d,%d;%d,%d;%d;%u,%u\n", q1, r1, q2, r2, q3, uq, ur);
    return (q1 == -2 && r1 == -1 && q2 == -2 && r2 == 1 && q3 == -1073741824 && uq == 1431655765u && ur == 0u) ? 0 : 1;
}

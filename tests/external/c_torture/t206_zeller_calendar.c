#include <stdio.h>
static int dow(int y, int m, int d) {
    if (m < 3) { m += 12; y--; }
    int k = y % 100, j = y / 100;
    return (d + (13 * (m + 1)) / 5 + k + k / 4 + j / 4 + 5 * j) % 7;
}
int main(void) {
    printf("t206:%d,%d,%d\n", dow(2000, 1, 1), dow(2024, 2, 29), dow(2026, 12, 14));
    return 0;
}

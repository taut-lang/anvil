#include <stdio.h>
static int sum_centered(const int *mid, int r) {
    int s = 0;
    for (int i = -r; i <= r; ++i) s += mid[i];
    return s;
}
int main(void) {
    int a[9] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    int r = sum_centered(&a[4], 4);
    printf("t42:%d\n", r);
    return (r == 45) ? 0 : 1;
}

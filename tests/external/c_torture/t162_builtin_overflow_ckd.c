#include <stdio.h>
#include <limits.h>
int main(void) {
    int r1 = 0, r2 = 0, r3 = 0, r4 = 0;
    int o1 = __builtin_add_overflow(INT_MAX, 1, &r1);
    int o2 = __builtin_add_overflow(100, 200, &r2);
    int o3 = __builtin_sub_overflow(INT_MIN, 1, &r3);
    int o4 = __builtin_mul_overflow(50000, 50000, &r4);
    printf("t162:%d,%d,%d,%d|%d\n", o1, o2, o3, o4, r2);
    return 0;
}

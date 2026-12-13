#include <stdio.h>
#include <stdint.h>
int main(void) {
    int r1 = 0, r2 = 0, r3 = 0;
    int o1 = __builtin_add_overflow(2147483640, 100, &r1);
    int o2 = __builtin_add_overflow(100, 200, &r2);
    int o3 = __builtin_mul_overflow(50000, 50000, &r3);
    int o4 = __builtin_sub_overflow(10, 3, &r3);
    printf("t100:%d,%d,%d,%d,%d,%d\n", o1, o2, r2, o3, o4, r3);
    return 0;
}

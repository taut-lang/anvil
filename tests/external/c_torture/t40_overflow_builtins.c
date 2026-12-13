#include <stdio.h>
#include <stdbool.h>
int main(void) {
    int r1 = 0, r2 = 0, r3 = 0;
    bool o1 = __builtin_add_overflow(2147483640, 20, &r1);
    bool o2 = __builtin_sub_overflow(-2147483640, 20, &r2);
    bool o3 = __builtin_mul_overflow(50000, 50000, &r3);
    int r4 = 0;
    bool o4 = __builtin_add_overflow(100, 200, &r4);
    printf("t40:%d,%d,%d,%d,%d\n", (int)o1, (int)o2, (int)o3, (int)o4, r4);
    return (o1 && o2 && o3 && !o4 && r4 == 300) ? 0 : 1;
}

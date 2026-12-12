#include <stdio.h>
#include <stdint.h>

int main(void) {
    int32_t s32 = 0;
    int o1 = __builtin_add_overflow((int32_t)2147483647, (int32_t)1, &s32);
    int32_t d32 = 0;
    int o2 = __builtin_sub_overflow((int32_t)-2147483647 - 1, (int32_t)1, &d32);
    int32_t m32 = 0;
    int o3 = __builtin_mul_overflow((int32_t)50000, (int32_t)50000, &m32);

    uint32_t u32 = 0;
    int o4 = __builtin_add_overflow((uint32_t)0xFFFFFFFFU, (uint32_t)2U, &u32);
    uint32_t ud32 = 0;
    int o5 = __builtin_sub_overflow((uint32_t)5U, (uint32_t)10U, &ud32);

    int64_t m64 = 0;
    int o6 = __builtin_mul_overflow((int64_t)1000000000000LL, (int64_t)1000000000000LL, &m64);
    int64_t ok64 = 0;
    int o7 = __builtin_mul_overflow((int64_t)-700000LL, (int64_t)3000LL, &ok64);

    printf("ovf:%d,%d;%d,%d;%d;%d,%u;%d;%d;%d,%lld\n",
           o1, (int)s32, o2, (int)d32, o3, o4, (unsigned)u32, o5, o6, o7, (long long)ok64);
    return 0;
}

#include <stdio.h>
#include <stdint.h>
#include <limits.h>
#include <stdckdint.h>

_Static_assert(sizeof(int32_t) == 4);
static_assert(sizeof(uint64_t) == 8);

int main(void) {
    int32_t r1 = 0;
    bool ov1 = ckd_add(&r1, 2000000000, 1000000000);
    int32_t r2 = 0;
    bool ov2 = ckd_add(&r2, 100, 23);
    int32_t r3 = 0;
    bool ov3 = ckd_sub(&r3, INT_MIN, 1);
    uint64_t r4 = 0;
    bool ov4 = ckd_mul(&r4, (uint64_t)10000000000ULL, (uint64_t)10000000000ULL);
    uint64_t r5 = 0;
    bool ov5 = ckd_mul(&r5, (uint64_t)12345ULL, (uint64_t)100ULL);
    printf("c23ckd:%d,%d,%d,%d,%d,%d,%llu\n",
           (int)ov1, (int)ov2, r2, (int)ov3, (int)ov4, (int)ov5, (unsigned long long)r5);
    return 0;
}

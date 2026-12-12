// 13_integer_promotions.c — ISO C integer promotions, usual arithmetic conversions, signed/unsigned shifts
#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint8_t a = 200;
    uint8_t b = 100;
    int sum = a + b; // promotes to int -> 300 (NOT wrapped to 44!)
    uint8_t wrap = (uint8_t)(a + b); // 44

    int neg = -1;
    unsigned int u = 1U;
    int cmp_u = (neg > u); // usual arith conv: -1 converts to UINT_MAX > 1U => 1!

    int32_t s_shift = (-16) >> 2; // arithmetic right shift: -4
    uint32_t u_shift = 0x80000000U >> 1; // logical right shift: 0x40000000

    printf("promo:%d,%u,%d,%d,%x\n", sum, (unsigned)wrap, cmp_u, s_shift, u_shift);
    if (sum != 300 || wrap != 44) return 1;
    if (cmp_u != 1) return 2;
    if (s_shift != -4 || u_shift != 0x40000000U) return 3;
    return 0;
}

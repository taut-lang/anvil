#include <stdio.h>
#include <stdint.h>

int main(void) {
    int clz32 = __builtin_clz(0x00100000U);
    int ctz32 = __builtin_ctz(0x00100000U);
    int pop32 = __builtin_popcount(0xF0F05555U);
    int clz64 = __builtin_clzll(0x0001000000000000ULL);
    int ctz64 = __builtin_ctzll(0x0001000000000000ULL);
    int pop64 = __builtin_popcountll(0x0F0F0F0F0F0F0F0FULL);

    uint16_t bs16 = __builtin_bswap16((uint16_t)0x1234U);
    uint32_t bs32 = __builtin_bswap32(0x12345678U);
    uint64_t bs64 = __builtin_bswap64(0x0123456789ABCDEFULL);

    char *buf = (char *)__builtin_alloca(16);
    __builtin_memset(buf, 'A', 10);
    buf[10] = 0;
    const char *src = "HELLO";
    __builtin_memcpy(buf, src, 5);
    __builtin_memmove(buf + 2, buf, 5);
    int cmp_eq = __builtin_memcmp(buf, "HEHELLOAAA", 10);
    int cmp_lt = __builtin_memcmp("abc", "abd", 3) < 0 ? 1 : 0;

    int cond = 1;
    int exp_val = __builtin_expect(cond, 1) ? 7 : 0;
    if (exp_val == 0) __builtin_unreachable();

    printf("blt:%d,%d,%d;%d,%d,%d;%x,%x,%llx;%s,%d,%d,%d\n",
           clz32, ctz32, pop32,
           clz64, ctz64, pop64,
           (unsigned)bs16, (unsigned)bs32, (unsigned long long)bs64,
           buf, cmp_eq, cmp_lt, exp_val);
    return 0;
}

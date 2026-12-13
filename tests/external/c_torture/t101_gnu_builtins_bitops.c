#include <stdio.h>
#include <stdint.h>
int main(void) {
    uint32_t x = 0x00102040u;
    uint64_t y = 0x0001000000000080ULL;
    printf("t101:%d,%d,%d,%d,%d,%d,%04x,%08x\n",
           __builtin_clz(x), __builtin_ctz(x), __builtin_popcount(x),
           __builtin_clzll(y), __builtin_ctzll(y), __builtin_popcountll(y),
           (unsigned)__builtin_bswap16(0x1234u), __builtin_bswap32(0x12345678u));
    return 0;
}

#include <stdio.h>
#include <stdint.h>
int main(void) {
    int a = __builtin_clz(0x00100000u);
    int b = __builtin_ctz(0x00100000u);
    int c = __builtin_popcountll(0xF0F0F0F0F0F0F0F0ULL);
    uint32_t d = __builtin_bswap32(0x12345678u);
    uint64_t e = __builtin_bswap64(0x0102030405060708ULL);
    printf("t36:%d,%d,%d,%08x,%016llx\n", a, b, c, d, (unsigned long long)e);
    return (a == 11 && b == 20 && c == 32 && d == 0x78563412u && e == 0x0807060504030201ULL) ? 0 : 1;
}

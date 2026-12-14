#include <stdio.h>
#include <stdint.h>
int main(void) {
    unsigned int x = 0x00108000u;
    unsigned long long y = 0x0102030405060708ULL;
    printf("t163:%d,%d,%d|%04x,%08x,%016llx\n",
           __builtin_clz(x), __builtin_ctz(x), __builtin_popcount(x),
           (unsigned)__builtin_bswap16(0x1234),
           __builtin_bswap32(0x12345678u),
           (unsigned long long)__builtin_bswap64(y));
    return 0;
}

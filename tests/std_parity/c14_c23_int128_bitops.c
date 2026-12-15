// std-parity: lang=c std=gnu17 diff=1
#include <stdio.h>
#include <stdint.h>
int main(void) {
    __int128 a = ((__int128)1000000000000LL) * 1000000000000LL;
    __int128 b = a / 999983LL;
    __int128 r = a % 999983LL;
    unsigned __int128 u = ((unsigned __int128)1 << 80) + 0x12345678u;
    uint64_t hi = (uint64_t)(u >> 64);
    uint64_t lo = (uint64_t)u;
    printf("i128:%lld,%lld|%llx,%llx|%d,%d,%d\n",
           (long long)(b % 1000000007LL), (long long)r,
           (unsigned long long)hi, (unsigned long long)lo,
           __builtin_popcount(0x5555AAAAu),
           __builtin_clz(0x00100000u),
           __builtin_ctz(0x00100000u));
    return 0;
}

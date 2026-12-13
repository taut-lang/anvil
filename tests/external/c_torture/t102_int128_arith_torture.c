#include <stdio.h>
#include <stdint.h>
int main(void) {
    __int128 a = ((__int128)1 << 70) + 12345;
    __int128 b = ((__int128)1 << 70) - 54321;
    __int128 d = a - b;
    unsigned __int128 u = ((unsigned __int128)0x123456789ABCDEF0ULL << 64) | 0xFEDCBA9876543210ULL;
    unsigned __int128 q = u / 1000003ULL;
    unsigned __int128 r = u % 1000003ULL;
    printf("t102:%lld,%llu,%llu\n", (long long)d, (unsigned long long)(q >> 64), (unsigned long long)r);
    return 0;
}

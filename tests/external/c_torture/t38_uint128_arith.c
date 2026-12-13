#include <stdio.h>
#include <stdint.h>
int main(void) {
    unsigned __int128 x = ((unsigned __int128)0x123456789ABCDEF0ULL << 64) | 0xFEDCBA9876543210ULL;
    unsigned __int128 d = 1000000007ULL;
    unsigned __int128 q = x / d;
    unsigned __int128 r = x % d;
    unsigned __int128 check = q * d + r;
    unsigned __int128 sh = (x >> 60) & 0xFFFFULL;
    printf("t38:%d,%llu,%04llx\n", (check == x) ? 1 : 0, (unsigned long long)r, (unsigned long long)sh);
    return (check == x) ? 0 : 1;
}

#include <stdio.h>
#include <stdint.h>
int main(void) {
    unsigned __int128 a = ((unsigned __int128)0x12345678ULL << 64) | 0x9ABCDEF0ULL;
    unsigned __int128 b = 1000000007ULL;
    unsigned __int128 q = a / b;
    unsigned __int128 r = a % b;
    unsigned __int128 chk = q * b + r;
    printf("t169:%d,%llu,%llu\n",
           chk == a ? 1 : 0,
           (unsigned long long)(q >> 32),
           (unsigned long long)r);
    return 0;
}

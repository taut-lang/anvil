#include <stdio.h>
#include <stdint.h>
int main(void) {
    __int128 a = ((__int128)1 << 70) + 12345;
    __int128 b = ((__int128)1 << 65) - 7;
    __int128 sum = a + b;
    __int128 diff = b - a;
    __int128 prod = ((__int128)-1000000000000LL) * ((__int128)1000000000000LL);
    __int128 q = prod / ((__int128)1000000000000LL);
    __int128 r = ((-1000000000000LL * (__int128)1000000LL) - 17) % ((__int128)1000000LL);
    int cmp = (diff < 0 && sum > a && q == -1000000000000LL) ? 1 : 0;
    printf("t37:%lld,%lld,%d,%lld\n", (long long)q, (long long)r, cmp, (long long)(sum >> 65));
    return (cmp && r == -17 && (long long)(sum >> 65) == 33) ? 0 : 1;
}

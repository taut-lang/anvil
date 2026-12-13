#include <stdio.h>
#include <stdint.h>

static __int128 add_scaled(__int128 a, __int128 b) {
    return a * 3 - b;
}

int main(void) {
    __int128 x = ((__int128)1 << 80) + 123456789LL;
    __int128 y = ((__int128)1 << 79) - 987654321LL;
    __int128 r = add_scaled(x, y);
    __int128 q = r / ((__int128)1 << 78);

    unsigned __int128 ux = ((unsigned __int128)0x1122334455667788ULL << 64) | 0x99AABBCCDDEEFF01ULL;
    unsigned __int128 ud = 1000000007ULL;
    unsigned __int128 uq = ux / ud;
    unsigned __int128 ur = ux % ud;
    int div_ok = (uq * ud + ur == ux) ? 1 : 0;

    _BitInt(7) b7 = 60;
    b7 = b7 + 10; /* wraps signed 7-bit: 70 -> -58 */
    unsigned _BitInt(12) u12 = 4090;
    u12 = u12 + 20; /* wraps unsigned 12-bit: 4110 -> 14 */
    _BitInt(73) b73 = ((_BitInt(73))1 << 70) + 77;
    long long b73_hi = (long long)(b73 >> 64);

    printf("i128:%lld,%d,%llu;%d,%u,%lld\n",
           (long long)q, div_ok, (unsigned long long)ur,
           (int)b7, (unsigned)u12, b73_hi);
    return ((long long)q == 10 && div_ok == 1 && (int)b7 == -58 && (unsigned)u12 == 14 && b73_hi == 64) ? 0 : 1;
}

#include <stdio.h>
int main(void) {
    _BitInt(7) a = 60;
    _BitInt(7) b = 10;
    _BitInt(7) s = a + b;
    unsigned _BitInt(12) u = 4090;
    u = u + 20;
    _BitInt(73) wide = ((_BitInt(73))1 << 70) + 99;
    _BitInt(73) w2 = wide / 99;
    printf("t39:%d,%u,%lld\n", (int)s, (unsigned)u, (long long)(w2 >> 60));
    return ((int)s == -58 && (unsigned)u == 14 && (long long)(w2 >> 60) == 10) ? 0 : 1;
}

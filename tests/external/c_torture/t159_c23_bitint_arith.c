#include <stdio.h>
int main(void) {
    _BitInt(24) a = 100000;
    _BitInt(24) b = 23456;
    _BitInt(24) c = a + b - 3456;
    unsigned _BitInt(16) u = 60000u;
    u += 5000u;
    printf("t159:%d,%u\n", (int)c, (unsigned)u);
    return 0;
}

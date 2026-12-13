#include <stdio.h>
#include <stdint.h>
int main(void) {
    _BitInt(24) a = 500000;
    _BitInt(24) b = 123456;
    unsigned _BitInt(48) u = ((unsigned _BitInt(48))0x1234ULL << 24) | 0x56789AULL;
    printf("t103:%d,%llx\n", (int)(a + b), (unsigned long long)(u >> 8));
    return 0;
}

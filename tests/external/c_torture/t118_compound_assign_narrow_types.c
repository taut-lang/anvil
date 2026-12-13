#include <stdio.h>
#include <stdint.h>
int main(void) {
    uint8_t u8 = 250u;
    int8_t s8 = -10;
    uint16_t u16 = 65530u;
    u8 += 10u;
    s8 *= 3;
    u16 += 10u;
    printf("t118:%u,%d,%u\n", (unsigned)u8, (int)s8, (unsigned)u16);
    return 0;
}

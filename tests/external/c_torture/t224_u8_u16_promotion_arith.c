#include <stdio.h>
#include <stdint.h>
int main(void) {
    uint8_t a = 200, b = 150;
    uint16_t c = 50000, d = 40000;
    int s1 = a + b;
    int s2 = c + d;
    uint8_t w1 = (uint8_t)(a + b);
    printf("t224:%d,%d,%u\n", s1, s2, (unsigned)w1);
    return 0;
}

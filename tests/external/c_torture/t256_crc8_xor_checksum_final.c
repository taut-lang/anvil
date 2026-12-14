#include <stdio.h>
#include <stdint.h>
static uint8_t crc8(const uint8_t *p, int n) {
    uint8_t c = 0;
    for (int i = 0; i < n; ++i) {
        c ^= p[i];
        for (int b = 0; b < 8; ++b) c = (c & 0x80) ? (uint8_t)((c << 1) ^ 0x07) : (uint8_t)(c << 1);
    }
    return c;
}
int main(void) {
    uint8_t msg[16];
    for (int i = 0; i < 16; ++i) msg[i] = (uint8_t)(i * 13 + 7);
    printf("t256:%02x\n", (unsigned)crc8(msg, 16));
    return 0;
}

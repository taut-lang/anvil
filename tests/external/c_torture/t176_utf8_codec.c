#include <stdio.h>
#include <stdint.h>
static int enc_utf8(uint32_t cp, uint8_t *o) {
    if (cp < 0x80) { o[0] = (uint8_t)cp; return 1; }
    if (cp < 0x800) { o[0] = (uint8_t)(0xC0 | (cp >> 6)); o[1] = (uint8_t)(0x80 | (cp & 63)); return 2; }
    o[0] = (uint8_t)(0xE0 | (cp >> 12));
    o[1] = (uint8_t)(0x80 | ((cp >> 6) & 63));
    o[2] = (uint8_t)(0x80 | (cp & 63));
    return 3;
}
int main(void) {
    uint8_t b[8];
    int n1 = enc_utf8(0x41, b);
    int n2 = enc_utf8(0x03B1, b + n1);
    int n3 = enc_utf8(0x4E2D, b + n1 + n2);
    printf("t176:%d,%d,%d|%02x,%02x,%02x,%02x\n", n1, n2, n3, b[0], b[1], b[3], b[5]);
    return 0;
}

#include <stdio.h>
#include <stdint.h>
static uint32_t bitrev8(uint32_t x) {
    uint32_t r = 0;
    for (int i = 0; i < 8; ++i) { r = (r << 1) | (x & 1u); x >>= 1; }
    return r;
}
static uint32_t part1by1(uint32_t x) {
    x &= 0xFFFFu;
    x = (x | (x << 8)) & 0x00FF00FFu;
    x = (x | (x << 4)) & 0x0F0F0F0Fu;
    x = (x | (x << 2)) & 0x33333333u;
    return (x | (x << 1)) & 0x55555555u;
}
int main(void) {
    uint32_t g = 13u ^ (13u >> 1);
    uint32_t m = part1by1(5u) | (part1by1(9u) << 1);
    printf("t196:%u,%u,%02x\n", g, m, bitrev8(0xB4u));
    return 0;
}

#include <stdio.h>
#include <stdint.h>
static void xtea_enc(uint32_t v[2], const uint32_t k[4]) {
    uint32_t v0 = v[0], v1 = v[1], sum = 0, delta = 0x9E3779B9u;
    for (int i = 0; i < 32; ++i) {
        v0 += (((v1 << 4) ^ (v1 >> 5)) + v1) ^ (sum + k[sum & 3]);
        sum += delta;
        v1 += (((v0 << 4) ^ (v0 >> 5)) + v0) ^ (sum + k[(sum >> 11) & 3]);
    }
    v[0] = v0; v[1] = v1;
}
static void xtea_dec(uint32_t v[2], const uint32_t k[4]) {
    uint32_t v0 = v[0], v1 = v[1], delta = 0x9E3779B9u, sum = delta * 32u;
    for (int i = 0; i < 32; ++i) {
        v1 -= (((v0 << 4) ^ (v0 >> 5)) + v0) ^ (sum + k[(sum >> 11) & 3]);
        sum -= delta;
        v0 -= (((v1 << 4) ^ (v1 >> 5)) + v1) ^ (sum + k[sum & 3]);
    }
    v[0] = v0; v[1] = v1;
}
int main(void) {
    uint32_t k[4] = { 0x01234567u, 0x89ABCDEFu, 0xFEDCBA98u, 0x76543210u };
    uint32_t v[2] = { 0xCAFEBABEu, 0xDEADBEEFu };
    xtea_enc(v, k);
    uint32_t c0 = v[0], c1 = v[1];
    xtea_dec(v, k);
    printf("t173:%08x,%08x|%08x,%08x\n", c0, c1, v[0], v[1]);
    return 0;
}

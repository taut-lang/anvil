#include <stdio.h>
#include <stdint.h>
static void rc4(const uint8_t *key, int klen, uint8_t *data, int dlen) {
    uint8_t S[256];
    for (int i = 0; i < 256; ++i) S[i] = (uint8_t)i;
    uint8_t j = 0;
    for (int i = 0; i < 256; ++i) {
        j = (uint8_t)(j + S[i] + key[i % klen]);
        uint8_t t = S[i]; S[i] = S[j]; S[j] = t;
    }
    uint8_t ii = 0; j = 0;
    for (int n = 0; n < dlen; ++n) {
        ii++; j = (uint8_t)(j + S[ii]);
        uint8_t t = S[ii]; S[ii] = S[j]; S[j] = t;
        data[n] ^= S[(uint8_t)(S[ii] + S[j])];
    }
}
int main(void) {
    uint8_t key[] = "Key";
    uint8_t msg[] = "Plaintext";
    rc4(key, 3, msg, 9);
    printf("t174:%02x%02x%02x%02x\n", msg[0], msg[1], msg[2], msg[3]);
    return 0;
}

#include <stdio.h>
#include <stdint.h>
static uint32_t crc32(const unsigned char *p, int n) {
    uint32_t c = 0xFFFFFFFFu;
    for (int i = 0; i < n; ++i) {
        c ^= p[i];
        for (int b = 0; b < 8; ++b)
            c = (c >> 1) ^ (0xEDB88320u & (uint32_t)(-(int)(c & 1u)));
    }
    return ~c;
}
int main(void) {
    const unsigned char s[] = "123456789";
    printf("t171:%08x\n", crc32(s, 9));
    return 0;
}

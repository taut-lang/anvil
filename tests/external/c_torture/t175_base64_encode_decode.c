#include <stdio.h>
#include <stdint.h>
static const char B64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static int b64enc(const uint8_t *in, int n, char *out) {
    int j = 0;
    for (int i = 0; i < n; i += 3) {
        uint32_t v = ((uint32_t)in[i] << 16)
                   | (i + 1 < n ? ((uint32_t)in[i + 1] << 8) : 0)
                   | (i + 2 < n ? (uint32_t)in[i + 2] : 0);
        out[j++] = B64[(v >> 18) & 63];
        out[j++] = B64[(v >> 12) & 63];
        out[j++] = (i + 1 < n) ? B64[(v >> 6) & 63] : '=';
        out[j++] = (i + 2 < n) ? B64[v & 63] : '=';
    }
    out[j] = '\0';
    return j;
}
int main(void) {
    char out[32];
    b64enc((const uint8_t *)"foobar", 6, out);
    printf("t175:%s\n", out);
    return 0;
}

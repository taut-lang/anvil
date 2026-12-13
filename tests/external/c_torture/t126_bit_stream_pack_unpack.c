#include <stdio.h>
#include <stdint.h>
int main(void) {
    uint64_t buf = 0;
    int pos = 0;
    int widths[5] = { 5, 7, 11, 13, 9 };
    uint32_t vals[5] = { 19, 93, 1357, 6001, 411 };
    for (int i = 0; i < 5; i++) { buf |= ((uint64_t)vals[i] << pos); pos += widths[i]; }
    int ok = 1; pos = 0;
    for (int i = 0; i < 5; i++) {
        uint32_t got = (uint32_t)((buf >> pos) & ((1ULL << widths[i]) - 1ULL));
        if (got != vals[i]) ok = 0;
        pos += widths[i];
    }
    printf("t126:%d,%012llx\n", ok, (unsigned long long)buf);
    return 0;
}

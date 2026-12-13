#include <stdio.h>
#include <stdint.h>
int main(void) {
    int32_t s = -64;
    uint32_t u = 0x80000000u;
    int32_t sr = s >> 3;
    uint32_t ur = u >> 3;
    uint64_t u64 = 1ULL << 63;
    uint64_t u64r = u64 >> 60;
    int64_t s64 = -1024LL;
    int64_t s64r = s64 >> 5;
    printf("t34:%d,%08x,%llu,%lld\n", sr, ur, (unsigned long long)u64r, (long long)s64r);
    return (sr == -8 && ur == 0x10000000u && u64r == 8ULL && s64r == -32LL) ? 0 : 1;
}

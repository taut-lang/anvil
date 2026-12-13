#include <stdio.h>
#include <stdint.h>
int main(void) {
    uint32_t u32 = 0x80000001u;
    int32_t s32 = -128;
    uint64_t u64 = 0x8000000000000001ULL;
    int64_t s64 = -1024LL;
    printf("t78:%08x,%d,%016llx,%lld\n",
           (u32 >> 31) | (u32 << 1), s32 >> 3,
           (unsigned long long)((u64 >> 63) | (u64 << 1)), (long long)(s64 >> 4));
    return 0;
}

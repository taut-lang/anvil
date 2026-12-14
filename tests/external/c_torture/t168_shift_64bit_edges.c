#include <stdio.h>
#include <stdint.h>
int main(void) {
    uint64_t u = 1ULL;
    int64_t s = -1024LL;
    printf("t168:%llx,%llx,%lld,%lld\n",
           (unsigned long long)(u << 63),
           (unsigned long long)((u << 63) >> 62),
           (long long)(s >> 5),
           (long long)(s << 3));
    return 0;
}

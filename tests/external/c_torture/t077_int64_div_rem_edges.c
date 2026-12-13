#include <stdio.h>
#include <stdint.h>
int main(void) {
    int64_t a = -1000000000003LL;
    int64_t b = 1000003LL;
    uint64_t ua = 0xFFFFFFFFFFFFFFF5ULL;
    uint64_t ub = 17ULL;
    printf("t77:%lld,%lld,%llu,%llu\n",
           (long long)(a / b), (long long)(a % b),
           (unsigned long long)(ua / ub), (unsigned long long)(ua % ub));
    return 0;
}

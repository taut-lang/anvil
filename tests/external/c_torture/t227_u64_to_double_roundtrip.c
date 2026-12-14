#include <stdio.h>
#include <stdint.h>
int main(void) {
    uint64_t a = (1ULL << 52) + 12345ULL;
    double d = (double)a;
    uint64_t b = (uint64_t)d;
    int64_t neg = -987654321012LL;
    double dn = (double)neg;
    printf("t227:%llu,%lld\n", (unsigned long long)b, (long long)dn);
    return 0;
}

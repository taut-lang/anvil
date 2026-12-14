#include <stdio.h>
#include <stdint.h>
static uint64_t modpow(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1;
    b %= m;
    while (e > 0) {
        if (e & 1) r = (r * b) % m;
        b = (b * b) % m;
        e >>= 1;
    }
    return r;
}
int main(void) {
    printf("t189:%llu,%llu\n",
           (unsigned long long)modpow(2, 1000, 1000000007ULL),
           (unsigned long long)modpow(3, 1000000006ULL, 1000000007ULL));
    return 0;
}

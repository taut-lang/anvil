#include <stdio.h>
#include <stdint.h>
int main(void) {
    uint64_t a = 0xFEDCBA9876543210ULL;
    uint64_t b = 1000000007ULL;
    printf("t167:%llu,%llu\n", (unsigned long long)(a / b), (unsigned long long)(a % b));
    return 0;
}

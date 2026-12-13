#include <stdio.h>
#include <stdint.h>
int main(void) {
    double d = -42.75;
    float f = (float)d;
    int i = (int)d;
    uint32_t u = (uint32_t)123.9;
    int64_t l = (int64_t)(-9876543210.0);
    printf("t95:%.2f,%d,%u,%lld\n", (double)f, i, u, (long long)l);
    return 0;
}

#include <stdio.h>
#include <stdint.h>
int main(void) {
    int s = -1;
    unsigned int u = 1u;
    short sh = -2;
    unsigned short ush = 1u;
    int c1 = (s < u) ? 1 : 0;
    int c2 = (sh < ush) ? 1 : 0;
    uint64_t x = (uint64_t)(s + u);
    printf("t79:%d,%d,%llu\n", c1, c2, (unsigned long long)x);
    return 0;
}

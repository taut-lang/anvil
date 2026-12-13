#include <stdio.h>
#include <stdint.h>
int main(void) {
    int64_t a = 9007199254740991LL; /* 2^53 - 1 exact in double */
    double d = (double)a;
    int64_t b = (int64_t)d;
    uint32_t u = 3000000000u;
    double du = (double)u;
    uint32_t u2 = (uint32_t)du;
    printf("t55:%d,%u\n", (a == b) ? 1 : 0, u2);
    return (a == b && u2 == 3000000000u) ? 0 : 1;
}

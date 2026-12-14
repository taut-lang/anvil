#include <stdio.h>
#include <stdint.h>
static int classify(int64_t x) {
    switch (x) {
        case -10000000000LL: return 1;
        case 0: return 2;
        case 42: return 3;
        case 10000000000LL: return 4;
        case 9223372036854775807LL: return 5;
        default: return -1;
    }
}
int main(void) {
    printf("t138:%d,%d,%d,%d,%d,%d\n",
           classify(-10000000000LL), classify(0), classify(42),
           classify(10000000000LL), classify(9223372036854775807LL), classify(7));
    return 0;
}

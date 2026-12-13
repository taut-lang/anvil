#include <stdio.h>
#include <stdint.h>
static int sw64(int64_t v) {
    switch (v) {
        case 0x100000001LL: return 1;
        case 0x200000001LL: return 2;
        case -0x100000001LL: return 3;
        case 1LL: return 4;
        default: return 9;
    }
}
int main(void) {
    printf("t76:%d,%d,%d,%d,%d\n", sw64(1LL), sw64(0x100000001LL), sw64(0x200000001LL), sw64(-0x100000001LL), sw64(42LL));
    return 0;
}

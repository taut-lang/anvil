// 16_flag_fwrapv.c — `-fwrapv` deterministic signed 32-bit two's-complement wrapping
#include <stdio.h>
#include <limits.h>

static int add_wrap(int a, int b) {
    return a + b;
}

int main(void) {
    int x = add_wrap(INT_MAX, 1);
    printf("wrapv:%d\n", x);
    return (x == INT_MIN) ? 0 : 1;
}

// 20_flag_ubsan_trap.c — `-fsanitize=undefined` traps on signed 32-bit overflow!
#include <limits.h>

static int boom(int a, int b) {
    return a + b;
}

int main(void) {
    int x = boom(INT_MAX, 1);
    return x == 0 ? 0 : 0; // Should never reach here under -fsanitize=undefined!
}

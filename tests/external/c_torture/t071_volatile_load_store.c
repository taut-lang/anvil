#include <stdio.h>
static volatile int g_vol = 10;
static int bump(volatile int* p, int n) {
    int acc = 0;
    for (int i = 0; i < n; i++) { *p = *p + i; acc += *p; }
    return acc;
}
int main(void) {
    volatile int local = 5;
    int r1 = bump(&g_vol, 4);
    int r2 = bump(&local, 4);
    printf("t71:%d,%d,%d,%d\n", r1, g_vol, r2, local);
    return 0;
}

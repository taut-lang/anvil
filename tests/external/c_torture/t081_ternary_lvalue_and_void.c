#include <stdio.h>
static int logv = 0;
static void add_a(void) { logv += 10; }
static void add_b(void) { logv += 20; }
int main(void) {
    for (int i = 0; i < 5; i++) (i & 1) ? add_a() : add_b();
    int x = 3, y = 9;
    int* p = (x < y) ? &x : &y;
    *p = 77;
    printf("t81:%d,%d,%d\n", logv, x, y);
    return 0;
}

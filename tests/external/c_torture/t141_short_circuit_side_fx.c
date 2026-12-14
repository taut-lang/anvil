#include <stdio.h>
static int cnt = 0;
static int bump(int v) { cnt += 1; return v; }
int main(void) {
    int a = bump(0) && bump(1);
    int b = bump(1) || bump(0);
    int c = bump(1) && bump(2) && bump(0) && bump(3);
    int d = (bump(0) ? bump(10) : bump(20));
    printf("t141:%d,%d,%d,%d,%d\n", a, b, c, d, cnt);
    return 0;
}

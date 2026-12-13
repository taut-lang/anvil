#include <stdio.h>
static int calls = 0;
static int bump(int v) { calls++; return v; }
int main(void) {
    int a = (bump(0) && bump(1)) ? 1 : 0;
    int b = (bump(1) || bump(0)) ? 1 : 0;
    int c = (bump(1) && bump(2)) ? bump(10) : bump(20);
    printf("t23:%d,%d,%d,%d\n", a, b, c, calls);
    return (a == 0 && b == 1 && c == 10 && calls == 5) ? 0 : 1;
}

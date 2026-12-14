#include <stdio.h>
#include <stdint.h>
static int f(signed char a, unsigned char b, short c) {
    int x = ((int)a << 2) ^ ((int)b << 1) ^ (int)c;
    return x + (a < 0 ? 100 : 0) + (b > 200 ? 50 : 0);
}
int main(void) {
    printf("t129:%d,%d\n", f(-17, 250, -300), f(127, 1, 32767));
    return 0;
}

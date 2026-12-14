#include <stdio.h>
#define MAX2(a, b) ({ __typeof__(a) _a = (a); __typeof__(b) _b = (b); _a > _b ? _a : _b; })
int main(void) {
    int x = 3;
    int m = MAX2(++x, 2) + MAX2(10, 25);
    printf("t144:%d,%d\n", x, m);
    return 0;
}

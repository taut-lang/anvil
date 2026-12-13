#include <stdio.h>
#define MAX2(a, b) ({ __typeof__(a) _a = (a); __typeof__(b) _b = (b); _a > _b ? _a : _b; })
int main(void) {
    int x = 5, y = 9;
    int r = MAX2(x++, y++) + MAX2(10, ({ int t = 3; t * t + 4; }));
    printf("t97:%d,%d,%d\n", r, x, y);
    return 0;
}

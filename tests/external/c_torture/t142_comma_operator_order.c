#include <stdio.h>
int main(void) {
    int x = 1, y = 2;
    int r = (x += 3, y *= x, x + y);
    printf("t142:%d,%d,%d\n", x, y, r);
    return 0;
}

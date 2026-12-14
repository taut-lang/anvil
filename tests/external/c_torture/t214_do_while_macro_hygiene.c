#include <stdio.h>
#define SWAP(a, b) do { int _t = (a); (a) = (b); (b) = _t; } while (0)
int main(void) {
    int x = 11, y = 22;
    if (x < y) SWAP(x, y);
    else x = 0;
    printf("t214:%d,%d\n", x, y);
    return 0;
}

#include <stdio.h>
struct BF { signed int a : 5; unsigned int b : 6; signed int c : 7; };
int main(void) {
    struct BF x = { -16, 63, -64 };
    struct BF y = { 15, 0, 63 };
    x.a += 1; x.b -= 3; x.c += 10;
    printf("t130:%d,%u,%d,%d,%u,%d\n", x.a, x.b, x.c, y.a, y.b, y.c);
    return 0;
}

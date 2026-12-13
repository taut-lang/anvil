#include <stdio.h>
struct BF { signed int a : 5; unsigned int b : 5; signed int c : 3; unsigned int d : 1; };
int main(void) {
    struct BF x;
    x.a = -13; x.b = 29; x.c = -4; x.d = 1;
    printf("t65:%d,%u,%d,%u\n", x.a, x.b, x.c, x.d);
    return 0;
}

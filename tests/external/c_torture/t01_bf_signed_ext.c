#include <stdio.h>
struct BF { signed int a : 3; unsigned int b : 5; signed int c : 7; int d : 1; };
int main(void) {
    struct BF x = { -3, 29, -42, -1 };
    int s = x.a + (int)x.b + x.c + x.d;
    x.a += 2; x.b -= 10; x.c += 50;
    printf("t01:%d,%d,%u,%d,%d\n", s, x.a, x.b, x.c, (int)sizeof(x));
    return (s == -17 && x.a == -1 && x.b == 19 && x.c == 8) ? 0 : 1;
}

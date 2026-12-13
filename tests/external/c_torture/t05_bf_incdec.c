#include <stdio.h>
struct Cnt { unsigned int x : 4; signed int y : 4; };
int main(void) {
    struct Cnt c = { 14, 6 };
    unsigned a = c.x++;
    unsigned b = ++c.x;
    int d = c.y++;
    int e = ++c.y;
    printf("t05:%u,%u,%u,%d,%d,%d\n", a, b, c.x, d, e, c.y);
    return (a == 14 && b == 0 && c.x == 0 && d == 6 && e == -8) ? 0 : 1;
}

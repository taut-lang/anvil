#include <stdio.h>
struct Cross { unsigned int f0 : 5; unsigned int f1 : 11; unsigned int f2 : 13; unsigned int f3 : 3; };
int main(void) {
    struct Cross c = { 27, 1777, 5432, 6 };
    unsigned int h = c.f0 * 100000u + c.f1 * 100u + c.f2 + c.f3;
    c.f1 ^= 0x355u;
    c.f2 = (c.f2 + 123u) & 0x1fffu;
    printf("t02:%u,%u,%u,%u,%u\n", h, c.f0, c.f1, c.f2, c.f3);
    return (c.f0 == 27 && c.f3 == 6 && sizeof(c) == 4) ? 0 : 1;
}

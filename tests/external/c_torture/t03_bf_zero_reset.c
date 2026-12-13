#include <stdio.h>
struct ZeroBF { unsigned int a : 4; unsigned int : 0; unsigned int b : 4; };
int main(void) {
    struct ZeroBF z = { 13, 9 };
    printf("t03:%u,%u,%zu\n", z.a, z.b, sizeof(z));
    return (z.a == 13 && z.b == 9 && sizeof(z) == 8) ? 0 : 1;
}

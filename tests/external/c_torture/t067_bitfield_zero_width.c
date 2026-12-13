#include <stdio.h>
struct ZW { unsigned a : 3; unsigned : 0; unsigned b : 3; };
int main(void) {
    struct ZW z;
    z.a = 5; z.b = 6;
    printf("t67:%u,%u,%d\n", z.a, z.b, (int)sizeof(struct ZW));
    return 0;
}

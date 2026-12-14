#include <stdio.h>
struct ZBF { unsigned a : 3; unsigned : 0; unsigned b : 5; };
int main(void) {
    struct ZBF z = { 5, 19 };
    printf("t233:%zu,%u,%u\n", sizeof(struct ZBF), z.a, z.b);
    return 0;
}

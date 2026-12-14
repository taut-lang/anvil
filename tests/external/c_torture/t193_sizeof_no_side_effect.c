#include <stdio.h>
int main(void) {
    int x = 10;
    size_t s1 = sizeof(++x);
    size_t s2 = sizeof(x = 999);
    printf("t193:%d,%zu,%zu\n", x, s1, s2);
    return 0;
}

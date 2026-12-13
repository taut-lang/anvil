#include <stdio.h>
struct Vec { int a, b, c, d, e; };
int main(void) {
    struct Vec v1 = {1,2,3,4,5}, v2 = {0}, v3 = {0};
    v3 = v2 = v1;
    v2.c = 99;
    printf("t15:%d,%d,%d\n", v1.c, v2.c, v3.c);
    return (v1.c == 3 && v2.c == 99 && v3.c == 3) ? 0 : 1;
}

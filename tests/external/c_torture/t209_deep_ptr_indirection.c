#include <stdio.h>
int main(void) {
    int x = 123;
    int *p1 = &x;
    int **p2 = &p1;
    int ***p3 = &p2;
    ***p3 += 77;
    printf("t209:%d,%d\n", x, ***p3);
    return 0;
}

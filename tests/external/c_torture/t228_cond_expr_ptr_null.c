#include <stdio.h>
int main(void) {
    int x = 42;
    int *p1 = 1 ? &x : 0;
    int *p2 = 0 ? &x : (void *)0;
    printf("t228:%d,%d\n", p1 ? *p1 : -1, p2 == 0);
    return 0;
}

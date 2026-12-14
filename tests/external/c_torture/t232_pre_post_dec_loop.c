#include <stdio.h>
int main(void) {
    int a[6] = {3, 1, 4, 1, 5, 9};
    int *p = a + 6;
    int acc = 0;
    while (p > a) acc = acc * 10 + *--p;
    printf("t232:%d\n", acc);
    return 0;
}

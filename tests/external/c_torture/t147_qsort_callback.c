#include <stdio.h>
#include <stdlib.h>
static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}
int main(void) {
    int a[8] = { 42, -5, 17, 0, 99, -12, 17, 3 };
    qsort(a, 8, sizeof(int), cmp_int);
    printf("t147:%d,%d,%d,%d,%d,%d,%d,%d\n",
           a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]);
    return 0;
}

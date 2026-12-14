#include <stdio.h>
static int hits = 0;
static int *slot(int *arr, int idx) { hits++; return &arr[idx]; }
int main(void) {
    int a[4] = {10, 20, 30, 40};
    *slot(a, 1) += 5;
    *slot(a, 2) *= 3;
    printf("t230:%d,%d,%d\n", a[1], a[2], hits);
    return 0;
}

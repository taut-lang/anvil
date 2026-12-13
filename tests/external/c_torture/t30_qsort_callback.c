#include <stdio.h>
#include <stdlib.h>
static int cmp_desc(const void *a, const void *b) {
    int ia = *(const int *)a, ib = *(const int *)b;
    return (ib > ia) - (ib < ia);
}
int main(void) {
    int arr[8] = { 7, -3, 42, 0, 15, -9, 42, 8 };
    qsort(arr, 8, sizeof(int), cmp_desc);
    printf("t30:%d,%d,%d,%d\n", arr[0], arr[1], arr[6], arr[7]);
    return (arr[0] == 42 && arr[1] == 42 && arr[6] == -3 && arr[7] == -9) ? 0 : 1;
}

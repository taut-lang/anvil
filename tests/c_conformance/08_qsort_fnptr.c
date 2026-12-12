// 08_qsort_fnptr.c — Real libc `qsort` function-pointer callback + array of function pointers
#include <stdio.h>
#include <stdlib.h>

static int cmp_int_asc(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    return (a > b) - (a < b);
}

static int op_add(int a, int b) { return a + b; }
static int op_sub(int a, int b) { return a - b; }
static int op_mul(int a, int b) { return a * b; }

int main(void) {
    int arr[6] = { 42, -5, 17, 0, 99, 3 };
    qsort(arr, 6, sizeof(int), cmp_int_asc);

    int (*ops[3])(int, int) = { op_add, op_sub, op_mul };
    int r0 = ops[0](10, 5);
    int r1 = ops[1](10, 5);
    int r2 = ops[2](10, 5);

    printf("qsort:%d,%d,%d,%d,%d,%d;ops=%d,%d,%d\n",
        arr[0], arr[1], arr[2], arr[3], arr[4], arr[5], r0, r1, r2);
    if (arr[0] != -5 || arr[1] != 0 || arr[2] != 3 || arr[3] != 17 || arr[4] != 42 || arr[5] != 99) return 1;
    if (r0 != 15 || r1 != 5 || r2 != 50) return 2;
    return 0;
}

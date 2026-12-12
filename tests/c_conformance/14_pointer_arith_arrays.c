// 14_pointer_arith_arrays.c — Pointer scaling, p - q, 2D arrays, malloc/free/memcpy/memcmp
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    int mat[3][4] = {
        { 1, 2, 3, 4 },
        { 5, 6, 7, 8 },
        { 9, 10, 11, 12 }
    };
    int *p0 = &mat[0][0];
    int *p1 = p0 + 6; // mat[1][2] == 7
    long diff = (long)(p1 - p0); // 6

    int *heap = (int *)malloc(4 * sizeof(int));
    if (!heap) return 1;
    memcpy(heap, mat[2], 4 * sizeof(int));
    int eq = (memcmp(heap, mat[2], 4 * sizeof(int)) == 0);
    int hsum = heap[0] + heap[1] + heap[2] + heap[3]; // 42
    free(heap);

    printf("ptr:%d,%ld,%d,%d\n", *p1, diff, eq, hsum);
    return (*p1 == 7 && diff == 6 && eq && hsum == 42) ? 0 : 1;
}

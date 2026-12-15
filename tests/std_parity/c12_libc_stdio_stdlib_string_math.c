// std-parity: lang=c std=c17 diff=1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int cmp_int(const void *a, const void *b) {
    int x = *(const int*)a, y = *(const int*)b;
    return (x > y) - (x < y);
}
int main(void) {
    int arr[6] = {42, -7, 19, 0, 100, -3};
    qsort(arr, 6, sizeof(int), cmp_int);
    int key = 19;
    int *found = (int*)bsearch(&key, arr, 6, sizeof(int), cmp_int);
    char buf[32] = "abcdefghij";
    memmove(buf + 2, buf, 6);
    buf[8] = '\0';
    char out[96];
    int n = snprintf(out, sizeof(out), "%.3f:%.3f:%.3f:%.3f:%ld",
                     sqrt(2.0), floor(-2.3), fma(2.0, 3.5, 1.25), hypot(3.0, 4.0),
                     strtol("0x2a", NULL, 0));
    printf("libc:%d,%d,%d|%d|%s|%d:%s\n",
           arr[0], arr[3], arr[5], found ? (int)(found - arr) : -1, buf, n, out);
    return 0;
}

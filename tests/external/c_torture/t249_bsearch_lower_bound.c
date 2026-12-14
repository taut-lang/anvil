#include <stdio.h>
static int lb(const int *a, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}
int main(void) {
    int a[8] = {2, 5, 5, 5, 9, 14, 20, 33};
    printf("t249:%d,%d,%d,%d\n", lb(a, 8, 1), lb(a, 8, 5), lb(a, 8, 15), lb(a, 8, 99));
    return 0;
}

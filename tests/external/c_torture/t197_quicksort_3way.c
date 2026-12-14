#include <stdio.h>
static void qs(int *a, int lo, int hi) {
    if (lo >= hi) return;
    int piv = a[lo], lt = lo, gt = hi, i = lo + 1;
    while (i <= gt) {
        if (a[i] < piv) { int t = a[lt]; a[lt++] = a[i]; a[i++] = t; }
        else if (a[i] > piv) { int t = a[i]; a[i] = a[gt]; a[gt--] = t; }
        else i++;
    }
    qs(a, lo, lt - 1);
    qs(a, gt + 1, hi);
}
int main(void) {
    int a[12] = {3,1,4,1,5,9,2,6,5,3,5,8};
    qs(a, 0, 11);
    printf("t197:%d,%d,%d,%d,%d,%d\n", a[0], a[2], a[4], a[6], a[8], a[11]);
    return 0;
}

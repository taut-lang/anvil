#include <stdio.h>
static void sift(int *a, int n, int i) {
    while (1) {
        int l = 2*i + 1, r = 2*i + 2, best = i;
        if (l < n && a[l] > a[best]) best = l;
        if (r < n && a[r] > a[best]) best = r;
        if (best == i) break;
        int t = a[i]; a[i] = a[best]; a[best] = t;
        i = best;
    }
}
int main(void) {
    int a[9] = { 9, 1, 8, 2, 7, 3, 6, 4, 5 };
    for (int i = 4; i >= 0; --i) sift(a, 9, i);
    for (int i = 8; i > 0; --i) {
        int t = a[0]; a[0] = a[i]; a[i] = t;
        sift(a, i, 0);
    }
    printf("t178:%d,%d,%d,%d,%d\n", a[0], a[2], a[4], a[6], a[8]);
    return 0;
}

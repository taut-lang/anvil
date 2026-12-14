#include <stdio.h>
int main(void) {
    int f[6] = {5, 9, 12, 13, 16, 45};
    int n = 6, total = 0;
    while (n > 1) {
        int i1 = 0, i2 = 1;
        if (f[i2] < f[i1]) { int t = i1; i1 = i2; i2 = t; }
        for (int i = 2; i < n; ++i) {
            if (f[i] < f[i1]) { i2 = i1; i1 = i; }
            else if (f[i] < f[i2]) { i2 = i; }
        }
        int merged = f[i1] + f[i2];
        total += merged;
        if (i1 < i2) { f[i1] = merged; f[i2] = f[n - 1]; }
        else { f[i2] = merged; f[i1] = f[n - 1]; }
        n--;
    }
    printf("t250:%d\n", total);
    return 0;
}

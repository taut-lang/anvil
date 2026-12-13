#include <stdio.h>
int main(void) {
    double a[6] = { 3.25, -1.5, 9.0, 0.5, -4.25, 2.0 };
    for (int i = 0; i < 6; ++i)
        for (int j = i + 1; j < 6; ++j)
            if (a[j] < a[i]) { double t = a[i]; a[i] = a[j]; a[j] = t; }
    double s = 0.0;
    for (int i = 0; i < 6; ++i) s += a[i] * (i + 1);
    printf("t52:%.2f,%.2f,%.2f\n", a[0], a[5], s);
    return (a[0] == -4.25 && a[5] == 9.0 && s == 72.5) ? 0 : 1;
}

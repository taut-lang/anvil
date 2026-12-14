#include <stdio.h>
static void saxpy(int n, double a, const double * restrict x, double * restrict y) {
    for (int i = 0; i < n; ++i) y[i] = a * x[i] + y[i];
}
int main(void) {
    double x[4] = {1.0, 2.0, 3.0, 4.0};
    double y[4] = {0.5, 1.5, 2.5, 3.5};
    saxpy(4, 2.0, x, y);
    printf("t210:%.1f,%.1f,%.1f,%.1f\n", y[0], y[1], y[2], y[3]);
    return 0;
}

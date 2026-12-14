#include <stdio.h>
#include <stdarg.h>
static double mix_va(int n, ...) {
    va_list ap;
    va_start(ap, n);
    double s = 0.0;
    for (int i = 0; i < n; ++i) {
        if ((i & 1) == 0) s += (double)va_arg(ap, int);
        else s += va_arg(ap, double);
    }
    va_end(ap);
    return s;
}
int main(void) {
    double r = mix_va(6, 10, 1.5, 20, 2.25, 30, 3.75);
    printf("t148:%.2f\n", r);
    return 0;
}

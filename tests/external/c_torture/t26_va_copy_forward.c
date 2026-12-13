#include <stdio.h>
#include <stdarg.h>
static int vsum(int n, va_list ap) {
    int s = 0;
    for (int i = 0; i < n; ++i) s += va_arg(ap, int);
    return s;
}
static int sum_twice(int n, ...) {
    va_list a, b;
    va_start(a, n);
    va_copy(b, a);
    int r1 = vsum(n, a);
    int r2 = vsum(n, b);
    va_end(b);
    va_end(a);
    return r1 * 100 + r2;
}
int main(void) {
    int r = sum_twice(5, 1, 2, 3, 4, 5);
    printf("t26:%d\n", r);
    return (r == 1515) ? 0 : 1;
}

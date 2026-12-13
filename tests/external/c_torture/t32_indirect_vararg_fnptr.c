#include <stdio.h>
#include <stdarg.h>
static int sum_v(int n, ...) {
    va_list ap; va_start(ap, n);
    int s = 0;
    for (int i = 0; i < n; ++i) s += va_arg(ap, int);
    va_end(ap);
    return s;
}
int main(void) {
    int (*fp)(int, ...) = sum_v;
    int r = fp(4, 10, 20, 30, 40);
    printf("t32:%d\n", r);
    return (r == 100) ? 0 : 1;
}

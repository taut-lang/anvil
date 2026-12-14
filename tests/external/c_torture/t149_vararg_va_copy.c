#include <stdio.h>
#include <stdarg.h>
static int sum_twice(int n, ...) {
    va_list a, b;
    va_start(a, n);
    va_copy(b, a);
    int s1 = 0, s2 = 0;
    for (int i = 0; i < n; ++i) s1 += va_arg(a, int);
    for (int i = 0; i < n; ++i) s2 += va_arg(b, int) * 2;
    va_end(b);
    va_end(a);
    return s1 + s2;
}
int main(void) {
    printf("t149:%d\n", sum_twice(5, 1, 2, 3, 4, 5));
    return 0;
}

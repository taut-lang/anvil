// 09_variadic_va_arg.c — User-defined variadic functions (va_start/va_arg/va_copy/va_end) + libc snprintf
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

static int sum_ints(int count, ...) {
    va_list ap;
    va_list ap2;
    va_start(ap, count);
    va_copy(ap2, ap);
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += va_arg(ap, int);
    }
    int first_again = va_arg(ap2, int);
    va_end(ap2);
    va_end(ap);
    return total + first_again;
}

static double sum_doubles(int count, ...) {
    va_list ap;
    va_start(ap, count);
    double s = 0.0;
    for (int i = 0; i < count; i++) {
        s += va_arg(ap, double);
    }
    va_end(ap);
    return s;
}

int main(void) {
    int si = sum_ints(4, 10, 20, 30, 40); // 100 + 10 = 110
    double sd = sum_doubles(3, 1.5, 2.5, 3.0); // 7.0
    char buf[64];
    snprintf(buf, sizeof(buf), "va:%d,%.1f", si, sd);
    printf("%s\n", buf);
    return (si == 110 && sd == 7.0 && strcmp(buf, "va:110,7.0") == 0) ? 0 : 1;
}

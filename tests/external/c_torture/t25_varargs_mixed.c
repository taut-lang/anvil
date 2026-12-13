#include <stdio.h>
#include <stdarg.h>
static double mix_sum(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    double total = 0.0;
    for (const char *p = fmt; *p; ++p) {
        if (*p == 'i') total += (double)va_arg(ap, int);
        else if (*p == 'l') total += (double)va_arg(ap, long long);
        else if (*p == 'd') total += va_arg(ap, double);
    }
    va_end(ap);
    return total;
}
int main(void) {
    double r = mix_sum("ildild", 10, 20LL, 3.5, -5, 100LL, 1.25);
    printf("t25:%.2f\n", r);
    return (r == 129.75) ? 0 : 1;
}

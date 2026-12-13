#include <stdio.h>
#include <stdarg.h>
static long long mix_va(int n, ...) {
    va_list ap;
    va_start(ap, n);
    long long s = 0;
    for (int i = 0; i < n; i++) {
        if ((i % 3) == 0) s += va_arg(ap, int);
        else if ((i % 3) == 1) s += (long long)(va_arg(ap, double) * 10.0);
        else s += va_arg(ap, long long);
    }
    va_end(ap);
    return s;
}
int main(void) {
    long long r = mix_va(6, 10, 1.5, 100LL, 20, 2.5, 200LL);
    printf("t92:%lld\n", r);
    return 0;
}

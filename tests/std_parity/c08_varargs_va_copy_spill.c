// std-parity: lang=c std=c17 diff=1
#include <stdio.h>
#include <stdarg.h>
static long long mix_va(int n, ...) {
    va_list ap, ap2;
    va_start(ap, n);
    va_copy(ap2, ap);
    long long s = 0;
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0) s += va_arg(ap, long long);
        else s += (long long)(va_arg(ap, double) * 10.0);
    }
    long long first = va_arg(ap2, long long);
    va_end(ap2);
    va_end(ap);
    return s * 10 + first;
}
int main(void) {
    long long r = mix_va(12, 1LL, 1.5, 2LL, 2.5, 3LL, 3.5, 4LL, 4.5, 5LL, 5.5, 6LL, 6.5);
    printf("va:%lld\n", r);
    return 0;
}

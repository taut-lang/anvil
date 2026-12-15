// std-parity: lang=c std=c99 diff=1
#include <stdio.h>
#include <complex.h>
static _Complex double cmul_add(_Complex double a, _Complex double b, _Complex double c) {
    return a * b + c;
}
static _Complex float cdiv_f(_Complex float a, _Complex float b) {
    return a / b;
}
int main(void) {
    _Complex double a = 3.0 + 4.0i;
    _Complex double b = 1.0 + 2.0i;
    _Complex double c = cmul_add(a, b, -2.0 + 1.0i);
    _Complex double d = conj(c);
    _Complex double q = (10.0 + 5.0i) / (1.0 + 2.0i);
    _Complex float f = cdiv_f(5.0f + 5.0fi, 1.0f + 2.0fi);
    _Complex double acc = 1.0 + 1.0i;
    acc *= (2.0 - 1.0i);
    int eq = (a == (3.0 + 4.0i)) && (a != b);
    printf("cplx:%.1f,%.1f|%.1f,%.1f|%.1f,%.1f|%.1f,%.1f|%.1f,%.1f|%d\n",
           creal(c), cimag(c), creal(d), cimag(d),
           creal(q), cimag(q), crealf(f), cimagf(f),
           creal(acc), cimag(acc), eq);
    return 0;
}

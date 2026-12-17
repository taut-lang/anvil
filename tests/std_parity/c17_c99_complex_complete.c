// std-parity: lang=c std=c11 diff=1
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include <complex.h>

#ifdef __STDC_NO_COMPLEX__
#error "__STDC_NO_COMPLEX__ must not be defined when _Complex is supported"
#endif

static _Complex double g_add = 3.0 + 4.0i;
static _Complex float g_brace = { 1.5f, -2.25f };
static _Complex double g_cmplx = CMPLX(-0.0, 2.5);
static _Complex double g_mul = (1.0 + 2.0i) * (3.0 - 4.0i);
static _Complex double g_arr[2] = { 1.0 + 1.0i, { 2.0, -3.0 } };

struct CplxPair {
    _Complex double a;
    _Complex float b;
};

static _Complex double c_pass_ret_d(_Complex double x, _Complex double y) {
    return (x + y) * conj(y);
}

static _Complex float c_pass_ret_f(_Complex float x, _Complex float y) {
    return (x - y) + __builtin_conjf(x);
}

static struct CplxPair c_pair_fn(struct CplxPair p) {
    struct CplxPair r;
    r.a = p.a + CMPLX(1.0, -1.0);
    r.b = p.b * CMPLXF(2.0f, 0.0f);
    return r;
}

int main(void) {
    // 1. Global/static constant complex initialization + signed zero preservation
    int negz_re = (copysign(1.0, creal(g_cmplx)) < 0.0) ? 1 : 0;

    // 2. Local brace init, compound literal, suffixes (`if`, `fi`, `i`, `j`)
    _Complex double lb = { 2.5, -3.5 };
    _Complex double cl = (_Complex double){ 5.0, -6.0 };
    _Complex float sf = 1.5f + 2.5if;
    _Complex double sd = 3i + 4.0j;

    // 3. __real__ / __imag__ lvalues & pointers + __builtin_*
    _Complex double lv = CMPLX(10.0, 20.0);
    __real__ lv = 12.5;
    __imag__ lv = -7.5;
    __real__ lv += 2.5;
    double *pr = &__real__ lv;
    double *pi = &__imag__ lv;
    *pi -= 0.5;
    double b_re = __builtin_creal(lv);
    double b_im = __builtin_cimag(lv);
    _Complex double b_cj = __builtin_conj(lv);

    // 4. GNU ++/-- on _Complex
    _Complex double inc = CMPLX(4.0, 9.0);
    _Complex double post = inc++;
    _Complex double pre = ++inc;
    inc--;

    // 5. Smith's overflow/underflow-safe complex division
    _Complex double d_big = (1.0 + 2.0i) / (1e200 + 1e200i);
    _Complex double d_sml = (1.0 + 2.0i) / (1e-200 + 1e-200i);
    int big_ok = (creal(d_big) > 1.49e-200 && creal(d_big) < 1.51e-200
                  && cimag(d_big) > 0.49e-200 && cimag(d_big) < 0.51e-200) ? 1 : 0;
    int sml_ok = (creal(d_sml) > 1.49e200 && creal(d_sml) < 1.51e200
                  && cimag(d_sml) > 0.49e200 && cimag(d_sml) < 0.51e200) ? 1 : 0;

    // 6. <complex.h> math functions
    double ab = cabs(3.0 + 4.0i);
    float abf = cabsf(3.0f + 4.0fi);
    _Complex double ex = cexp(CMPLX(0.0, 0.0));
    _Complex double sq = csqrt(CMPLX(3.0, 4.0));
    _Complex double lg = clog(CMPLX(1.0, 0.0));
    _Complex double pw = cpow(CMPLX(0.0, 1.0), CMPLX(2.0, 0.0));
    _Complex double cs = ccos(CMPLX(0.0, 0.0));

    // 7. Conversions, _Bool truthiness, ternary, _Generic, sizeof/_Alignof
    _Complex double z0 = CMPLX(0.0, 0.0);
    _Complex double zi = CMPLX(0.0, 2.0);
    int b0 = (bool)z0 ? 1 : 0;
    int b1 = (bool)zi ? 1 : 0;
    int nb0 = !z0 ? 1 : 0;
    int nb1 = !zi ? 1 : 0;
    _Complex double tern = b1 ? lb : cl;
    int gkind = _Generic(sf, _Complex float: 1, _Complex double: 2, default: 0) * 10
              + _Generic(lb, _Complex float: 1, _Complex double: 2, default: 0);

    // 8. ABI pass/return
    _Complex double r_d = c_pass_ret_d(1.0 + 2.0i, 3.0 - 1.0i);
    _Complex float r_f = c_pass_ret_f(2.0f + 3.0fi, 1.0f - 1.0fi);
    struct CplxPair pr_in = { 2.0 + 3.0i, CMPLXF(1.5f, -0.5f) };
    struct CplxPair pr_out = c_pair_fn(pr_in);

    printf("g:%.1f,%.1f|%.2f,%.2f|%d,%.1f|%.1f,%.1f|%.1f,%.1f\n",
           creal(g_add), cimag(g_add), crealf(g_brace), cimagf(g_brace),
           negz_re, cimag(g_cmplx), creal(g_mul), cimag(g_mul),
           creal(g_arr[1]), cimag(g_arr[1]));
    printf("l:%.1f,%.1f|%.1f,%.1f|%.1f,%.1f|%.1f,%.1f|%.1f,%.1f,%.1f\n",
           creal(lb), cimag(lb), creal(cl), cimag(cl),
           crealf(sf), cimagf(sf), creal(sd), cimag(sd),
           *pr, b_re, b_im + cimag(b_cj));
    printf("i:%.1f,%.1f|%.1f,%.1f|%.1f,%.1f|%d,%d\n",
           creal(post), cimag(post), creal(pre), cimag(pre),
           creal(inc), cimag(inc), big_ok, sml_ok);
    printf("m:%.1f,%.1f|%.1f,%.1f|%.1f,%.1f|%.1f,%.1f|%.1f,%.1f|%.1f\n",
           ab, abf, creal(ex), cimag(ex), creal(sq), cimag(sq),
           creal(lg), cimag(lg), creal(pw), cimag(pw), creal(cs));
    printf("a:%d,%d,%d,%d|%.1f,%.1f|%d|%d,%d,%d,%d|%.1f,%.1f|%.1f,%.1f|%.1f,%.1f,%.1f,%.1f\n",
           b0, b1, nb0, nb1, creal(tern), cimag(tern), gkind,
           (int)sizeof(_Complex float), (int)_Alignof(_Complex float),
           (int)sizeof(_Complex double), (int)_Alignof(_Complex double),
           creal(r_d), cimag(r_d), crealf(r_f), cimagf(r_f),
           creal(pr_out.a), cimag(pr_out.a), crealf(pr_out.b), cimagf(pr_out.b));
    return 0;
}

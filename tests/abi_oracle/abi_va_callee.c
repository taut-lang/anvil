#include "abi_types.h"
#include <stdarg.h>

int abi_clang_va_sum(int count, ...) {
    va_list ap;
    va_start(ap, count);
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += va_arg(ap, int);
    }
    va_end(ap);
    return total;
}

double abi_clang_va_mixed(int n, ...) {
    va_list ap;
    va_start(ap, n);
    double s = 0.0;
    for (int i = 0; i < n; i++) {
        s += va_arg(ap, double);
    }
    va_end(ap);
    return s;
}

struct S12 abi_clang_invoke_s12(fn_s12_t fn, struct S12 x) {
    return fn(x);
}

struct HfaF4Arr abi_clang_invoke_hfaf4_arr(fn_hfaf4_arr_t fn, struct HfaF4Arr x) {
    return fn(x);
}

uint64_t abi_clang_invoke_s24_sum(fn_s24_sum_t fn, struct S24 x) {
    return fn(x);
}

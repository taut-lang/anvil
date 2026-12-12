// 12_float_ieee754.c — IEEE-754 float & double arithmetic, comparisons, int<->float conversions
#include <stdio.h>
#include <float.h>

_Static_assert(sizeof(float) == 4, "float size");
_Static_assert(sizeof(double) == 8, "double size");

static double poly(double x) {
    return 2.5 * x * x - 1.5 * x + 0.5;
}

int main(void) {
    float f = 3.25f;
    double d = (double)f + poly(2.0); // 3.25 + (10 - 3 + 0.5) = 10.75
    int iv = (int)d; // 10
    double neg = -d;
    int cmp_ok = (d > 10.5 && d < 11.0 && neg < 0.0 && FLT_RADIX == 2);
    printf("fp:%.2f,%d,%d\n", d, iv, cmp_ok);
    return (iv == 10 && cmp_ok && d == 10.75) ? 0 : 1;
}

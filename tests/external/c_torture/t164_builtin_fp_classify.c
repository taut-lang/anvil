#include <stdio.h>
int main(void) {
    double z = 0.0;
    double inf = 1.0 / z;
    double nanv = z / z;
    double neg = -3.25;
    printf("t164:%.2f,%d,%d,%d,%d,%d\n",
           __builtin_fabs(neg),
           __builtin_isnan(nanv) ? 1 : 0,
           __builtin_isinf(inf) ? 1 : 0,
           __builtin_isfinite(neg) ? 1 : 0,
           __builtin_isfinite(inf) ? 1 : 0,
           __builtin_signbit(neg) ? 1 : 0);
    return 0;
}

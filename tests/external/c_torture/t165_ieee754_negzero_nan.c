#include <stdio.h>
int main(void) {
    double pz = 0.0, nz = -0.0;
    double nanv = pz / pz;
    int eq0 = (pz == nz);
    int neq_nan = (nanv != nanv);
    int lt_nan = (nanv < 1.0);
    int gt_nan = (nanv > 1.0);
    printf("t165:%d,%d,%d,%d\n", eq0, neq_nan, lt_nan, gt_nan);
    return 0;
}

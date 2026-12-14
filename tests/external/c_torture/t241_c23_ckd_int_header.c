#include <stdio.h>
#include <stdckdint.h>
#include <limits.h>
int main(void) {
    int out1 = 0, out2 = 0, out3 = 0;
    bool ov1 = ckd_add(&out1, INT_MAX, 10);
    bool ov2 = ckd_sub(&out2, 50, 18);
    bool ov3 = ckd_mul(&out3, 12, 11);
    printf("t241:%d,%d,%d|%d,%d\n", (int)ov1, (int)ov2, (int)ov3, out2, out3);
    return 0;
}

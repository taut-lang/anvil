#include <stdio.h>
#include <stdint.h>
int main(void) {
    volatile double z = 0.0;
    volatile double nz = -0.0;
    volatile double inf = 1.0 / z;
    volatile double nanv = z / z;
    int c1 = (nz == z) ? 1 : 0;
    int c2 = (nanv != nanv) ? 1 : 0;
    int c3 = (nanv == nanv) ? 1 : 0;
    int c4 = (nanv < 0.0 || nanv > 0.0) ? 1 : 0;
    int c5 = (inf > 1e300) ? 1 : 0;
    printf("t94:%d,%d,%d,%d,%d\n", c1, c2, c3, c4, c5);
    return 0;
}

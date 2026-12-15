// std-parity: lang=c std=c17 diff=1
#include <stdio.h>
#include <stdint.h>
union U32 { uint32_t u; uint8_t b[4]; float f; };
int main(void) {
    double z = 0.0;
    double nz = -0.0;
    double inf = 1.0 / z;
    double nanv = z / z;
    union U32 x;
    x.f = -2.5f;
    printf("fp:%d,%d,%d,%d,%d,%d|%08x|%02x,%02x,%02x,%02x\n",
           z == nz, nanv == nanv, nanv != nanv,
           !(nanv < 1.0), !(nanv > 1.0), inf > 1e300,
           x.u, x.b[0], x.b[1], x.b[2], x.b[3]);
    return 0;
}

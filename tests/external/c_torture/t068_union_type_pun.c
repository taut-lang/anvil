#include <stdio.h>
#include <stdint.h>
union U { float f; uint32_t u; unsigned char b[4]; };
int main(void) {
    union U x;
    x.f = -2.5f;
    printf("t68:%08x,%02x,%02x\n", x.u, x.b[0], x.b[3]);
    return 0;
}

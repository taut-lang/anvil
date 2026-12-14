#include <stdio.h>
#include <stdint.h>
union F32U { float f; uint32_t u; };
union F64U { double d; uint64_t u; };
int main(void) {
    union F32U a; a.f = -13.5f;
    union F64U b; b.d = 42.25;
    printf("t132:%08x,%016llx\n", a.u, (unsigned long long)b.u);
    return 0;
}

#include <stdio.h>
#include <stdint.h>
#include <string.h>
int main(void) {
    float f = -12.5f;
    uint32_t u32 = 0;
    memcpy(&u32, &f, 4);
    union { double d; uint64_t u; } du;
    du.d = 3.5;
    printf("t48:%08x,%016llx\n", u32, (unsigned long long)du.u);
    return (u32 == 0xC1480000u && du.u == 0x400C000000000000ULL) ? 0 : 1;
}

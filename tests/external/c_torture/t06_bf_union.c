#include <stdio.h>
#include <stdint.h>
union Reg {
    uint32_t raw;
    struct { uint32_t lo : 8; uint32_t mid : 16; uint32_t hi : 8; } f;
};
int main(void) {
    union Reg r;
    r.raw = 0xAB1234CDu;
    printf("t06:%02x,%04x,%02x\n", r.f.lo, r.f.mid, r.f.hi);
    return (r.f.lo == 0xCDu && r.f.mid == 0x1234u && r.f.hi == 0xABu) ? 0 : 1;
}

#include <stdio.h>
#include <stdint.h>
struct Pack64 { uint64_t lo : 20; uint64_t mid : 24; uint64_t hi : 20; };
int main(void) {
    struct Pack64 p = { 0xABCDEu, 0x123456u, 0xFEDCBULL };
    printf("t131:%llx,%llx,%llx,%zu\n",
           (unsigned long long)p.lo, (unsigned long long)p.mid,
           (unsigned long long)p.hi, sizeof(p));
    return 0;
}

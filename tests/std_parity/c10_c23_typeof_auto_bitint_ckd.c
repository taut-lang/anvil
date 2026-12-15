// std-parity: lang=c std=c23 diff=1
#include <stdio.h>
#include <stdint.h>
#include <stdckdint.h>
enum Small : uint16_t { S_A = 1, S_B = 60000 };
int main(void) {
    const int x = 42;
    typeof_unqual(x) y = x;
    y += 8;
    auto z = y + 100;
    enum Small e = S_B;
    unsigned _BitInt(12) u12 = 4090uwb;
    u12 += 10uwb;
    signed _BitInt(7) s7 = -64wb;
    int ovf_res = 0;
    bool ovf1 = ckd_add(&ovf_res, 2147483647, 1);
    bool ovf2 = ckd_mul(&ovf_res, 100, 200);
    printf("c23:%d,%d|%zu,%u|%u,%d|%d,%d,%d\n",
           y, z, sizeof(e), (unsigned)e, (unsigned)u12, (int)s7,
           (int)ovf1, (int)ovf2, ovf_res);
    return 0;
}

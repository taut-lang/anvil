// anvil-dg: exec std=c++23 diff=1 expect=dg65:3fc00000,1,0,3,24,1,8,8,16,00000008,3412
#include <bit>
#include <stdint.h>
#include <stdio.h>
int main() {
    uint32_t bc = std::bit_cast<uint32_t>(1.5f);
    printf("dg65:%08x,%d,%d,%d,%d,%d,%d,%u,%u,%08x,%04x\n",
           bc, (int)std::has_single_bit(16u), (int)std::has_single_bit(18u),
           std::popcount(0xB0u), std::countl_zero(0x80u), std::countr_zero(0x02u),
           std::bit_width(0x80u), std::bit_floor(13u), std::bit_ceil(13u),
           std::rotl(1u, 3), (unsigned)std::byteswap((uint16_t)0x1234u));
    return 0;
}

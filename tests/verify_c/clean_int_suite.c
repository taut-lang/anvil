#include <stdint.h>

int c_min(int a, int b) {
    return a <= b ? a : b;
}

int c_max(int a, int b) {
    return a >= b ? a : b;
}

int c_clamp(int x, int lo, int hi) {
    if (lo > hi) return lo;
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

int c_abs_safe(int x) {
    if (x == (-2147483647 - 1)) return 2147483647;
    return x < 0 ? -x : x;
}

int c_midpoint_safe(int a, int b) {
    return (a & b) + ((a ^ b) >> 1);
}

uint32_t c_is_pow2(uint32_t x) {
    return (x != 0u && (x & (x - 1u)) == 0u) ? 1u : 0u;
}

uint32_t c_align_up_8(uint32_t x) {
    if (x > 0xfffffff8u) return 0xfffffff8u;
    return (x + 7u) & (~7u);
}

uint32_t c_pack_u16(uint16_t hi, uint16_t lo) {
    return (((uint32_t)hi) << 16) | ((uint32_t)lo);
}

uint16_t c_unpack_hi(uint32_t packed) {
    return (uint16_t)(packed >> 16);
}

uint16_t c_unpack_lo(uint32_t packed) {
    return (uint16_t)(packed & 0xffffu);
}

int c_signum(int x) {
    if (x > 0) return 1;
    if (x < 0) return -1;
    return 0;
}

uint32_t c_sat_add_u32(uint32_t a, uint32_t b) {
    uint32_t s = a + b;
    return s < a ? 0xffffffffu : s;
}

uint32_t c_sat_sub_u32(uint32_t a, uint32_t b) {
    return a < b ? 0u : (a - b);
}

uint32_t c_wrap_inc_mod16(uint32_t x) {
    return (x + 1u) & 15u;
}

int c_select_max3(int a, int b, int c) {
    int m = a >= b ? a : b;
    return m >= c ? m : c;
}

int c_safe_div(int a, int b) {
    if (b == 0) return 0;
    if (a == (-2147483647 - 1) && b == -1) return 2147483647;
    return a / b;
}

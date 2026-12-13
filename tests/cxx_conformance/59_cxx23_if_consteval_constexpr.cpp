#include <stdio.h>
#include <cmath>

constexpr int dual_mode(int x) {
    if consteval {
        return x * 100 + 7;
    } else {
        return x * 2 + 1;
    }
}

constexpr int dual_neg(int x) {
    if !consteval {
        return x + 50;
    } else {
        return x + 5;
    }
}

constexpr int c_abs = std::abs(-19);
constexpr int c_pow = std::ipow(3, 4);
constexpr int c_sq = std::isqrt(144);
static_assert(dual_mode(3) == 307);
static_assert(dual_neg(10) == 15);
static_assert(c_abs == 19 && c_pow == 81 && c_sq == 12);

int main(void) {
    constexpr int ct1 = dual_mode(3);
    int x = 3;
    int rt1 = dual_mode(x);
    constexpr int ct2 = dual_neg(10);
    int y = 10;
    int rt2 = dual_neg(y);
    printf("ifc:%d,%d,%d,%d,%d,%d,%d\n", ct1, rt1, ct2, rt2, c_abs, c_pow, c_sq);
    return 0;
}

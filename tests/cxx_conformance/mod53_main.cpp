#include <cstdio>
import math;

int main() {
    Vec2 u{3, 4};
    Vec2 v{5, 6};
    int r1 = compute_norm2(3, 4);
    int r2 = add_bias(triple(10));
    int r3 = u.dot(v);
    std::printf("mod:%d,%d,%d,%d\n", r1, r2, r3, MOD_CONST);
    return (r1 == 25 && r2 == 37 && r3 == 39 && MOD_CONST == 42) ? 0 : 1;
}

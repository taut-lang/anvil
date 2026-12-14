// carve-dg: exec std=c++23 diff=0 expect=dg191:12,99
#include <stdio.h>
#include <expected>
static std::expected<int, int> parse(int x) {
    if (x > 0) return x * 2;
    return std::unexpected<int>(-1);
}
int main() {
    auto a = parse(6);
    auto b = parse(-3);
    printf("dg191:%d,%d\n", a.value_or(0), b.value_or(99));
    return 0;
}

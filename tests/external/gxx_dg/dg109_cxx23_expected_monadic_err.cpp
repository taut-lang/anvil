// carve-dg: exec std=c++23 diff=1 expect=dg109:20,-7
#include <expected>
#include <stdio.h>
static std::expected<int, int> parse_pos(int x) {
    if (x <= 0) return std::unexpected<int>(-7);
    return x;
}
int main() {
    auto ok = parse_pos(10).transform([](int v) { return v * 2; });
    auto bad = parse_pos(-3).transform([](int v) { return v * 2; });
    printf("dg109:%d,%d\n", ok.value(), bad.error());
    return 0;
}

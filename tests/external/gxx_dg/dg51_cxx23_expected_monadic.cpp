// anvil-dg: exec std=c++23 diff=0 expect=dg51:15,99
#include <stdio.h>
#include <expected>
std::expected<int, int> half_even(int x) {
    if (x % 2 != 0) return std::unexpected<int>(-1);
    return x / 2;
}
int main(void) {
    auto a = half_even(20).transform([](int v) { return v + 5; });
    auto b = half_even(7).or_else([](int) { return std::expected<int, int>(99); });
    printf("dg51:%d,%d\n", a.value_or(0), b.value_or(0));
    return 0;
}

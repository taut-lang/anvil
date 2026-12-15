// std-parity: lang=cxx std=c++26 diff=0 expect=c26:42,15|4,1
#include <cstdio>
#include <meta>
template <typename... Ts>
auto pick_second(Ts... args) {
    return args...[1];
}
int add_pos(int a, int b) pre(a > 0) pre(b > 0) post(r: r > a) {
    contract_assert(a + b > 0);
    return a + b;
}
int main() {
    int _ = 1;
    int _ = 2;
    constexpr auto r_int = ^^int;
    using IntAlias = [: r_int :];
    IntAlias s = (int)sizeof(IntAlias);
    int same = std::meta::is_same_type(r_int, ^^int) ? 1 : 0;
    std::printf("c26:%d,%d|%d,%d\n", pick_second(10, 42, 99), add_pos(7, 8), s, same);
    return 0;
}

// std-parity: lang=cxx std=c++20 diff=1
#include <cstdio>
#include <concepts>
#include <compare>
template <typename T> concept Num = std::integral<T> || std::floating_point<T>;
template <typename T> concept SignedInt = std::integral<T> && std::signed_integral<T>;
int pick(Num auto x) { return 1; }
int pick(SignedInt auto x) { return 2; }
struct Ver {
    int maj;
    int min;
    auto operator<=>(const Ver&) const = default;
};
int main() {
    Ver a{1, 2}, b{1, 9}, c{1, 2};
    std::printf("c20:%d,%d,%d|%d,%d,%d\n",
                pick(3.14), pick(5u), pick(-5),
                (a < b) ? 1 : 0, (a == c) ? 1 : 0, (b > a) ? 1 : 0);
    return 0;
}

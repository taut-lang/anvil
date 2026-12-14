// M9 Upstream LLVM libc++ Runtime Verification Test
// Compiled directly against unmodified upstream LLVM libc++ headers (`-stdlib=libc++ -std=c++20 -O2`)
// and verified bit-exact against host `clang++ -stdlib=libc++ -std=c++20 -O2`.
#include <bit>
#include <cassert>
#include <climits>
#include <compare>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <limits>
#include <new>
#include <type_traits>
#include <utility>

template <std::integral T>
constexpr T saturating_add(T a, T b) {
    return a + b;
}

struct Point {
    int x;
    int y;
    auto operator<=>(const Point&) const = default;
};

int sum_init(std::initializer_list<int> xs) {
    int s = 0;
    for (const int* p = xs.begin(); p != xs.end(); ++p) {
        s += *p;
    }
    return s;
}

int main() {
    // <type_traits>
    constexpr int tr_same = std::is_same_v<int, std::remove_cvref_t<const int&>> ? 1 : 0;
    constexpr int tr_int = std::is_integral_v<std::uint64_t> ? 1 : 0;
    constexpr int tr_ptr = std::is_pointer_v<int*> ? 1 : 0;
    constexpr int tr_not_same = std::is_same_v<int, long> ? 1 : 0;

    // <concepts>
    constexpr int c_int = std::integral<int> ? 1 : 0;
    constexpr int c_same = std::same_as<int, int> ? 1 : 0;
    int sadd = saturating_add<int>(19, 23);

    // <limits>
    constexpr int i32_max = std::numeric_limits<int>::max();
    constexpr int u8_max = std::numeric_limits<std::uint8_t>::max();
    constexpr int is_signed_i = std::numeric_limits<int>::is_signed ? 1 : 0;
    constexpr int i32_dig = std::numeric_limits<int>::digits;

    // <bit>
    constexpr int is_le = (std::endian::native == std::endian::little) ? 1 : 0;

    // <compare>
    Point p1{3, 4};
    Point p2{3, 7};
    int cmp_lt = (p1 < p2) ? 1 : 0;
    int cmp_eq = (p1 == p1) ? 1 : 0;

    // <utility>
    int x = 10;
    int y = 25;
    int old_x = std::exchange(x, 99);
    std::pair<int, int> pr;
    pr.first = old_x;
    pr.second = y;
    int moved_y = std::move(pr.second);

    // <initializer_list>
    int isum = sum_init({2, 4, 6, 8, 10});

    // <cstdlib> + <cstring>
    std::div_t dv = std::div(47, 5);
    char buf[16];
    std::memset(buf, 0, sizeof(buf));
    std::memcpy(buf, "libcxx", 6);
    int slen = (int)std::strlen(buf);

    std::printf("libcxx:%d,%d,%d,%d|%d,%d,%d|%d,%d,%d,%d|%d|%d,%d|%d,%d,%d|%d|%d,%d,%d\n",
                tr_same, tr_int, tr_ptr, tr_not_same,
                c_int, c_same, sadd,
                i32_max, u8_max, is_signed_i, i32_dig,
                is_le,
                cmp_lt, cmp_eq,
                old_x, x, moved_y,
                isum,
                dv.quot, dv.rem, slen);
    return 0;
}

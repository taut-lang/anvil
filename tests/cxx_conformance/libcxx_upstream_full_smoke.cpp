// Upstream LLVM libc++ Full 33-Header Compatibility & Native Runtime Parity Test
// Includes all 31 tracked M10 headers + <cmath> & <ratio> unmodified (`-stdlib=libc++ -std=c++20 -O2`)
// and verifies native execution bit-exact against host `clang++ -stdlib=libc++ -std=c++20 -O2`.
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cfloat>
#include <climits>
#include <cmath>
#include <compare>
#include <concepts>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <limits>
#include <memory>
#include <new>
#include <numeric>
#include <optional>
#include <ranges>
#include <ratio>
#include <span>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

int main() {
    // 1. <ratio>: integer variable-template reduction (__static_abs / __static_gcd)
    constexpr long long r_num = std::ratio<2, 6>::num;
    constexpr long long r_den = std::ratio<2, 6>::den;

    // 2. <cmath>: GCC/Clang math builtins dispatched to libm
    double sq = std::sqrt(25.0);
    double pw = std::pow(2.0, 5.0);
    double fl = std::floor(3.75);
    double cs = std::copysign(4.0, -1.0);

    // 3. <array>: fixed-size container aggregate init + size() + operator[]
    std::array<int, 4> a4 = {10, 20, 30, 40};
    int a4_sum = 0;
    for (std::size_t i = 0; i < a4.size(); ++i) a4_sum += a4[i];

    // 4. <numeric>: accumulate, inner_product, iota, midpoint
    int raw[5] = {2, 4, 6, 8, 10};
    int ones[5] = {1, 1, 1, 1, 1};
    int acc = std::accumulate(&raw[0], &raw[5], 0);
    int ip = std::inner_product(&raw[0], &raw[5], &ones[0], 0);
    int iot[4];
    std::iota(&iot[0], &iot[4], 10);
    int mp = std::midpoint(10, 20);

    // 5. <algorithm>: transparent __less<> functor + min/max/clamp
    int mn = std::min(7, 3);
    int mx = std::max(7, 3);
    int cl = std::clamp(15, 0, 10);

    // 6. <memory>: std::addressof
    int target = 77;
    int* tp = std::addressof(target);

    // 7. <functional>: std::plus<int>, std::multiplies<int>
    std::plus<int> add_op;
    std::multiplies<int> mul_op;
    int f_res = add_op(mul_op(6, 7), 1);

    // 8. <span>: static-extent span<int, 5> construction + size() + operator[]
    std::span<int, 5> sp(raw);

    // 9. <string_view>: basic_string_view<char> construction + size() + comma-lvalue operator[]
    std::basic_string_view<char> sv("carve", 5);

    // 10. <optional>, <variant>, <tuple>, <iterator>
    std::optional<int> empty_opt;
    constexpr int tup_sz = static_cast<int>(std::tuple_size_v<std::tuple<int, double, char>>);
    constexpr int var_sz = static_cast<int>(std::variant_size_v<std::variant<int, double>>);
    constexpr int iter_ok = std::is_same_v<std::iterator_traits<int*>::value_type, int> ? 1 : 0;

    std::printf(
        "libcxx33:%lld/%lld|%.0f,%.0f,%.0f,%.0f|%d|%d,%d,%d,%d|%d,%d,%d|%d|%d|%zu,%d,%d|%zu,%c,%c|%d,%d,%d,%d\n",
        r_num, r_den,
        sq, pw, fl, cs,
        a4_sum,
        acc, ip, iot[0] + iot[3], mp,
        mn, mx, cl,
        *tp,
        f_res,
        sp.size(), sp[0], sp[4],
        sv.size(), sv[0], sv[4],
        empty_opt.has_value() ? 1 : 0, tup_sz, var_sz, iter_ok
    );
    return 0;
}

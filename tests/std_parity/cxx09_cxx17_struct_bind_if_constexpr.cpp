// std-parity: lang=cxx std=c++17 diff=1
#include <cstdio>
#include <tuple>
namespace app::math::v2 {
template <typename T>
struct Box {
    T val;
    Box(T v) : val(v) {}
};
template <typename T>
int dispatch(T x) {
    if constexpr (sizeof(T) >= 8) return (int)(x * 2);
    else return (int)(x + 1);
}
}
struct Pt { int x; double y; };
int main() {
    Pt p{7, 3.5};
    auto [px, py] = p;
    int arr[3] = {10, 20, 30};
    auto& [a0, a1, a2] = arr;
    a1 += 5;
    auto t = std::make_tuple(1, 20, 300);
    auto [t0, t1, t2] = t;
    app::math::v2::Box bx(42);
    std::printf("cxx17:%d,%.1f|%d,%d,%d|%d,%d,%d|%d,%d,%d\n",
                px, py, arr[0], arr[1], arr[2], t0, t1, t2,
                bx.val, app::math::v2::dispatch(10), app::math::v2::dispatch(10LL));
    return 0;
}

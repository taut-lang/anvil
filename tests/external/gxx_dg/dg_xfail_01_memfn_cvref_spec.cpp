// carve-dg: exec std=c++20 diff=1 expect=cvref:1,2
// Tracked in `tests/external/xfail.yaml` (M10: member-function-pointer cv-ref partial specialization).
#include <cstdio>

template <typename T> struct MemFnKind { static constexpr int val = 0; };
template <typename R, typename C> struct MemFnKind<R (C::*)() const &> { static constexpr int val = 1; };
template <typename R, typename C> struct MemFnKind<R (C::*)() const &&> { static constexpr int val = 2; };

struct S {
    int f() const & { return 1; }
    int g() const && { return 2; }
};

int main() {
    std::printf("cvref:%d,%d\n", MemFnKind<decltype(&S::f)>::val, MemFnKind<decltype(&S::g)>::val);
    return 0;
}

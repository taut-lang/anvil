// std-parity: lang=cxx std=c++20 diff=1
#include <cstdio>
#include <type_traits>
template <typename T> struct MemFnKind { static constexpr int val = 0; };
template <typename R, typename C> struct MemFnKind<R (C::*)() const &> { static constexpr int val = 1; };
template <typename R, typename C> struct MemFnKind<R (C::*)() const &&> { static constexpr int val = 2; };
struct S {
    int f() const & { return 1; }
    int g() const && { return 2; }
};
template <typename... Ts>
constexpr int fold_sum(Ts... xs) { return (0 + ... + xs); }
template <typename T>
struct StripPtr { using type = T; static constexpr int depth = 0; };
template <typename T>
struct StripPtr<T*> { using type = typename StripPtr<T>::type; static constexpr int depth = 1 + StripPtr<T>::depth; };
int main() {
    std::printf("tpl:%d,%d|%d|%d,%d\n",
                MemFnKind<decltype(&S::f)>::val,
                MemFnKind<decltype(&S::g)>::val,
                fold_sum(1, 2, 3, 4, 5),
                StripPtr<int***>::depth,
                std::is_same_v<StripPtr<int***>::type, int> ? 1 : 0);
    return 0;
}

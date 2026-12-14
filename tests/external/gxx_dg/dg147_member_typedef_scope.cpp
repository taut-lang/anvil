// carve-dg: exec std=c++20 diff=1 expect=dg147:42,84
#include <stdio.h>
template <typename T>
struct BaseBox {
    static constexpr T val = 42;
    static constexpr T dbl() { return val * 2; }
};
template <typename T>
struct Wrapper : BaseBox<T> {
    typedef BaseBox<T> __base;
    static constexpr T v = __base::val;
    static constexpr T get_dbl() { return __base::dbl(); }
};
int main() {
    printf("dg147:%d,%d\n", Wrapper<int>::v, Wrapper<int>::get_dbl());
    return 0;
}

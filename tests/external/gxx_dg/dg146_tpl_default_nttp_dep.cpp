// carve-dg: exec std=c++20 diff=1 expect=dg146:100,200
#include <stdio.h>
template <typename T> struct IsInt { static constexpr bool value = false; };
template <> struct IsInt<int> { static constexpr bool value = true; };
template <typename T, bool = IsInt<T>::value> struct Select { static constexpr int v = 100; };
template <typename T> struct Select<T, true> { static constexpr int v = 200; };
int main() {
    printf("dg146:%d,%d\n", Select<double>::v, Select<int>::v);
    return 0;
}

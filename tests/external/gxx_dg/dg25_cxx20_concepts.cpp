// carve-dg: exec std=c++20 diff=1 expect=dg25:20,40
#include <stdio.h>
#include <concepts>
template<typename T>
concept Addable = requires(T a, T b) { a + b; };
template<std::integral T> T doubled(T x) { return x * 2; }
template<Addable T> T twice_add(T x) { return x + x; }
int main(void) {
    printf("dg25:%d,%d\n", doubled(10), twice_add(20));
    return 0;
}

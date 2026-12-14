// carve-dg: exec std=c++20 diff=1 expect=dg151:1,0,1
#include <stdio.h>
template <typename A, typename B> struct Same { static constexpr int v = 0; };
template <typename T> struct Same<T, T> { static constexpr int v = 1; };
int main() {
    printf("dg151:%d,%d,%d\n", Same<int, int>::v, Same<int, long>::v, Same<double*, double*>::v);
    return 0;
}

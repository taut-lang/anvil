// carve-dg: exec std=c++17 diff=1 expect=dg161:100,200
#include <stdio.h>
template <int N>
int pick() {
    if constexpr (N > 5) return 200;
    else return 100;
}
int main() {
    printf("dg161:%d,%d\n", pick<3>(), pick<9>());
    return 0;
}

// carve-dg: exec std=c++17 diff=1 expect=dg153:15,120,1,0
#include <stdio.h>
template <typename... Ts> constexpr int fsum(Ts... xs) { return (xs + ...); }
template <typename... Ts> constexpr int fmul(Ts... xs) { return (xs * ...); }
template <typename... Ts> constexpr bool fall(Ts... xs) { return (xs && ...); }
int main() {
    printf("dg153:%d,%d,%d,%d\n",
           fsum(1, 2, 3, 4, 5), fmul(1, 2, 3, 4, 5),
           fall(true, true, true) ? 1 : 0, fall(true, false, true) ? 1 : 0);
    return 0;
}

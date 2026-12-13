// carve-dg: exec std=c++20 diff=1 expect=dg89:15,120,1,0
#include <stdio.h>
template<typename... Ts> int f_add(Ts... xs) { return (xs + ...); }
template<typename... Ts> int f_mul(Ts... xs) { return (xs * ...); }
template<typename... Ts> bool f_all(Ts... xs) { return (xs && ...); }
int main() {
    printf("dg89:%d,%d,%d,%d\n", f_add(1,2,3,4,5), f_mul(1,2,3,4,5), (int)f_all(true, true, true), (int)f_all(true, false));
    return 0;
}

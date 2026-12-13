// anvil-dg: exec std=c++20 diff=1 expect=dg88:0,4,10
#include <stdio.h>
template<typename... Ts>
int count_args(Ts... args) { return (int)sizeof...(Ts); }
template<typename... Ts>
int sum_args(Ts... args) { return (0 + ... + args); }
int main() {
    printf("dg88:%d,%d,%d\n", count_args(), count_args(1, 2, 3, 4), sum_args(1, 2, 3, 4));
    return 0;
}

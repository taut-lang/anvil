// carve-dg: exec std=c++17 diff=1 expect=dg05:15,120,5
#include <stdio.h>
template<typename... Args> int sum_all(Args... xs) { return (xs + ...); }
template<typename... Args> int mul_all(Args... xs) { return (1 * ... * xs); }
template<typename... Args> int count_args(Args...) { return (int)sizeof...(Args); }
int main(void) {
    printf("dg05:%d,%d,%d\n", sum_all(1, 2, 3, 4, 5), mul_all(1, 2, 3, 4, 5), count_args(1, 2, 3, 4, 5));
    return 0;
}

// carve-dg: exec std=c++17 diff=1 expect=dg158:10,20
#include <stdio.h>
template <bool B, typename T = int> struct EnableIf {};
template <typename T> struct EnableIf<true, T> { using type = T; };
template <typename T>
typename EnableIf<sizeof(T) == 4, int>::type dispatch(T x) { return (int)x + 10; }
template <typename T>
typename EnableIf<sizeof(T) == 8, int>::type dispatch(T x) { return (int)x + 20; }
int main() {
    int a = 0; double b = 0.0;
    printf("dg158:%d,%d\n", dispatch(a), dispatch(b));
    return 0;
}

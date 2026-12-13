// anvil-dg: exec std=c++20 diff=1 expect=dg86:1,2,3
#include <stdio.h>
template<typename T> struct Kind { static constexpr int v = 1; };
template<typename T> struct Kind<T*> { static constexpr int v = 2; };
template<typename T> struct Kind<T&> { static constexpr int v = 3; };
int main() {
    printf("dg86:%d,%d,%d\n", Kind<int>::v, Kind<int*>::v, Kind<int&>::v);
    return 0;
}

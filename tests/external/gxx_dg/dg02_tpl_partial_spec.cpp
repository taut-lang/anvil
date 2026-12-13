// carve-dg: exec std=c++17 diff=1 expect=dg02:1,2,3,4
#include <stdio.h>
template<typename T> struct Kind { static constexpr int val = 1; };
template<typename T> struct Kind<T*> { static constexpr int val = 2; };
template<typename T> struct Kind<const T*> { static constexpr int val = 3; };
template<> struct Kind<int> { static constexpr int val = 4; };
int main(void) {
    printf("dg02:%d,%d,%d,%d\n", Kind<double>::val, Kind<int*>::val, Kind<const int*>::val, Kind<int>::val);
    return 0;
}

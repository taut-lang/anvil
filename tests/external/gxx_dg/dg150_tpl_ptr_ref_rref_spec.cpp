// carve-dg: exec std=c++20 diff=1 expect=dg150:0,1,2,3
#include <stdio.h>
template <typename T> struct Cat { static constexpr int v = 0; };
template <typename T> struct Cat<T*> { static constexpr int v = 1; };
template <typename T> struct Cat<T&> { static constexpr int v = 2; };
template <typename T> struct Cat<T&&> { static constexpr int v = 3; };
int main() {
    printf("dg150:%d,%d,%d,%d\n", Cat<int>::v, Cat<int*>::v, Cat<int&>::v, Cat<int&&>::v);
    return 0;
}

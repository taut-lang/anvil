// carve-dg: exec std=c++17 diff=1 expect=dg155:10,20
#include <stdio.h>
template <typename T>
struct Box {
    T v;
    Box(T x) : v(x) {}
};
template <typename T> Box(T) -> Box<T>;
int main() {
    Box b1(10);
    Box b2(20);
    printf("dg155:%d,%d\n", b1.v, b2.v);
    return 0;
}

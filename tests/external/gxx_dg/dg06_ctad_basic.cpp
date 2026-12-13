// anvil-dg: exec std=c++17 diff=1 expect=dg06:10,20,30
#include <stdio.h>
template<typename T>
struct Wrapper {
    T a;
    T b;
    Wrapper(T x, T y) : a(x), b(y) {}
};
int main(void) {
    Wrapper w(10, 20);
    printf("dg06:%d,%d,%d\n", w.a, w.b, w.a + w.b);
    return 0;
}

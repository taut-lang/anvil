// carve-dg: exec std=c++17 diff=1 expect=dg157:88
#include <stdio.h>
template <typename T> struct Holder { T x; };
template <template <typename> class Box, typename T>
struct Wrap {
    Box<T> inner;
    int get() const { return (int)inner.x; }
};
int main() {
    Wrap<Holder, int> w{{88}};
    printf("dg157:%d\n", w.get());
    return 0;
}

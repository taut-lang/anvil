// anvil-dg: exec std=c++20 diff=1 expect=dg91:42,15
#include <stdio.h>
struct Adder {
    int base;
    template<typename T> T add(T x) const { return x + (T)base; }
};
int main() {
    Adder a{12};
    printf("dg91:%d,%d\n", a.add(30), (int)a.add(3.5));
    return 0;
}

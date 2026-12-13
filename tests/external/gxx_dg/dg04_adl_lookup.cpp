// anvil-dg: exec std=c++17 diff=1 expect=dg04:84,11
#include <stdio.h>
namespace geom {
struct Vec { int x; };
int norm(const Vec& v) { return v.x * 2; }
}
template<typename T> int adl_call(const T& x) { return norm(x); }
int main(void) {
    geom::Vec v{42};
    geom::Vec w{5};
    printf("dg04:%d,%d\n", adl_call(v), norm(w) + 1);
    return 0;
}

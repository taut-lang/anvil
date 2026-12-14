// carve-dg: exec std=c++17 diff=1 expect=dg160:123
#include <stdio.h>
namespace a::b::c {
constexpr int val = 123;
}
int main() {
    printf("dg160:%d\n", a::b::c::val);
    return 0;
}

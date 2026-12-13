// anvil-dg: exec std=c++17 diff=1 expect=dg23:77,100
#include <stdio.h>
namespace a::b::c {
inline int g_val = 77;
int bump(int d) { g_val += d; return g_val; }
}
int main(void) {
    int before = a::b::c::g_val;
    int after = a::b::c::bump(23);
    printf("dg23:%d,%d\n", before, after);
    return 0;
}

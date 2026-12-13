// carve-dg: exec std=c++26 diff=0 expect=dg56:45,2,50,2030
#include <stdio.h>
struct Pair { int a; int b; };
struct Four { int w; int x; int y; int z; };
int main(void) {
    constexpr Pair p{15, 30};
    constexpr auto [pa, pb] = p;
    static_assert(pa + pb == 45);
    Four f{10, 20, 30, 40};
    auto [h, ...m, t] = f;
    printf("dg56:%d,%d,%d,%d\n", pa + pb, (int)sizeof...(m), (m + ...), m...[0] * 100 + m...[1]);
    return 0;
}

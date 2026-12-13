// anvil-dg: exec std=c++20 diff=1 expect=dg81:100,100,1
#include <stdio.h>
struct V { int x; V(int v = 10) : x(v) {} };
struct L : virtual V { int l = 1; };
struct R : virtual V { int r = 2; };
struct D : L, R { D() : V(100) {} };
int main() {
    D d;
    L* lp = &d; R* rp = &d;
    printf("dg81:%d,%d,%d\n", lp->x, rp->x, (int)(&lp->x == &rp->x));
    return 0;
}

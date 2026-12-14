// carve-dg: exec std=c++17 diff=1 expect=dg179:77,77,1
#include <stdio.h>
struct Top { int x; Top(int v = 0) : x(v) {} };
struct Left : virtual Top { int l = 1; };
struct Right : virtual Top { int r = 2; };
struct Bot : Left, Right {
    Bot() : Top(77) {}
};
int main() {
    Bot b;
    Left* lp = &b;
    Right* rp = &b;
    printf("dg179:%d,%d,%d\n", lp->x, rp->x, (&lp->x == &rp->x) ? 1 : 0);
    return 0;
}

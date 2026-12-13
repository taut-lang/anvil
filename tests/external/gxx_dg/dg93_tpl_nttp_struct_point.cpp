// anvil-dg: exec std=c++20 diff=1 expect=dg93:13
#include <stdio.h>
struct Pt { int x; int y; };
template<Pt P>
int manhattan() { return P.x + P.y; }
int main() {
    printf("dg93:%d\n", manhattan<Pt{5, 8}>());
    return 0;
}

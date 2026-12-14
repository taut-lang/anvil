// carve-dg: exec std=c++20 diff=1 expect=dg173:25,35
#include <stdio.h>
struct Scale { int mul; int add; };
template <Scale S>
int apply(int x) { return x * S.mul + S.add; }
int main() {
    printf("dg173:%d,%d\n", apply<Scale{3, 4}>(7), apply<Scale{5, 0}>(7));
    return 0;
}

// carve-dg: exec std=c++20 diff=1 expect=dg85:1,0
#include <stdio.h>
struct Base { virtual ~Base() {} };
struct D1 : Base { int x = 5; };
struct D2 : Base { int y = 9; };
int main() {
    D1 d1;
    Base* bp = &d1;
    D1* ok = dynamic_cast<D1*>(bp);
    D2* bad = dynamic_cast<D2*>(bp);
    printf("dg85:%d,%d\n", (int)(ok != nullptr), (int)(bad != nullptr));
    return 0;
}

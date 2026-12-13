// anvil-dg: exec std=c++17 diff=1 expect=dg09:10,20,30,1
#include <stdio.h>
struct VBase {
    int tag;
    VBase(int t = 10) : tag(t) {}
    virtual ~VBase() {}
};
struct Left : virtual VBase {
    int l;
    Left() : l(20) {}
};
struct Right : virtual VBase {
    int r;
    Right() : r(30) {}
};
struct Diamond : Left, Right {
    Diamond() : VBase(10) {}
};
int main(void) {
    Diamond d;
    Left* lp = &d;
    Right* rp = &d;
    VBase* vb1 = lp;
    VBase* vb2 = rp;
    printf("dg09:%d,%d,%d,%d\n", d.tag, d.l, d.r, vb1 == vb2 ? 1 : 0);
    return 0;
}

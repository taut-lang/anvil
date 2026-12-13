// carve-dg: exec std=c++17 diff=1 expect=dg16:50,70
#include <stdio.h>
struct Base {
    int base_v;
    Base(int v) : base_v(v) {}
    virtual ~Base() {}
    virtual int eval() const { return base_v; }
};
struct Leaf final : Base {
    int extra;
    Leaf(int v, int e) : Base(v), extra(e) {}
    int eval() const final { return base_v + extra; }
};
int main(void) {
    Base b(50);
    Leaf l(50, 20);
    Base* p = &l;
    printf("dg16:%d,%d\n", b.eval(), p->eval());
    return 0;
}

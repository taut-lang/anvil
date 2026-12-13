// carve-dg: exec std=c++17 diff=1 expect=dg14:10,20,30
#include <stdio.h>
struct A {
    int a;
    virtual ~A() {}
    virtual int fa() const { return a; }
};
struct B {
    int b;
    virtual ~B() {}
    virtual int fb() const { return b; }
};
struct C : A, B {
    int c;
    C(int x, int y, int z) : c(z) { a = x; b = y; }
    int fa() const override { return a; }
    int fb() const override { return b; }
};
int main(void) {
    C obj(10, 20, 30);
    A* pa = &obj;
    B* pb = &obj;
    printf("dg14:%d,%d,%d\n", pa->fa(), pb->fb(), obj.c);
    return 0;
}

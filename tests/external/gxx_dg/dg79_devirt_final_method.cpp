// carve-dg: exec std=c++20 diff=1 expect=dg79:92
#include <stdio.h>
struct A { virtual int f(int x) const { return x + 1; } virtual ~A() {} };
struct B : A { int f(int x) const final { return x * 3 + 1; } };
struct C : B { int g(int x) const { return f(x) + 2; } };
int main() {
    B b; C c;
    B* bp = &c;
    printf("dg79:%d\n", bp->f(10) + b.f(10) + c.g(9));
    return 0;
}

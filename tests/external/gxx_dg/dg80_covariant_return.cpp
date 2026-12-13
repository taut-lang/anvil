// carve-dg: exec std=c++20 diff=1 expect=dg80:77,77
#include <stdio.h>
struct Base { int v; Base(int x) : v(x) {} virtual Base* self_ptr() { return this; } virtual ~Base() {} };
struct Der : Base { Der(int x) : Base(x) {} Der* self_ptr() override { return this; } };
int main() {
    Der d(77);
    Base* bp = &d;
    printf("dg80:%d,%d\n", d.self_ptr()->v, bp->self_ptr()->v);
    return 0;
}

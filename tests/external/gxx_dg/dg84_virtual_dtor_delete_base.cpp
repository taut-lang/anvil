// anvil-dg: exec std=c++20 diff=1 expect=dg84:12
#include <stdio.h>
static int g_dtor_log = 0;
struct B { virtual ~B() { g_dtor_log = g_dtor_log * 10 + 2; } };
struct D : B { ~D() override { g_dtor_log = g_dtor_log * 10 + 1; } };
int main() {
    B* p = new D();
    delete p;
    printf("dg84:%d\n", g_dtor_log);
    return 0;
}

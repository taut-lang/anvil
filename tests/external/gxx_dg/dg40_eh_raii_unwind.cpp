// anvil-dg: exec-unix std=c++20 diff=1 expect=dg40:77,21
#include <stdio.h>
static int g_dtor = 0;
struct Scoped {
    int id;
    Scoped(int i) : id(i) {}
    ~Scoped() { g_dtor = g_dtor * 10 + id; }
};
void inner_throw(void) {
    Scoped s2(2);
    throw 77;
}
void mid_call(void) {
    Scoped s1(1);
    inner_throw();
}
int main(void) {
    int got = 0;
    try { mid_call(); } catch (int x) { got = x; }
    printf("dg40:%d,%d\n", got, g_dtor);
    return 0;
}

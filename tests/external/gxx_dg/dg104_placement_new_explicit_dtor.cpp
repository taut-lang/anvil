// carve-dg: exec std=c++20 diff=1 expect=dg104:55,1
#include <new>
#include <stdio.h>
static int g_dead = 0;
struct Obj {
    int v;
    Obj(int x) : v(x) {}
    ~Obj() { g_dead += 1; }
};
int main() {
    alignas(Obj) unsigned char buf[sizeof(Obj)];
    Obj* p = new (buf) Obj(55);
    int val = p->v;
    p->~Obj();
    printf("dg104:%d,%d\n", val, g_dead);
    return 0;
}

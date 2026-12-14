#include <stdio.h>
struct Hdr { int kind; int id; };
struct A { int kind; int id; int x; };
struct B { int kind; int id; double d; };
union Msg { struct Hdr h; struct A a; struct B b; };
int main(void) {
    union Msg m;
    m.b.kind = 2; m.b.id = 77; m.b.d = 3.5;
    printf("t234:%d,%d,%.1f\n", m.h.kind, m.h.id, m.b.d);
    return 0;
}

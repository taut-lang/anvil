// carve-dg: exec std=c++17 diff=1 expect=dg20:15,50
#include <stdio.h>
struct Node { int v; };
struct PtrWrap {
    Node* p;
    Node* operator->() { return p; }
    Node& operator*() { return *p; }
};
int main(void) {
    Node n{15};
    PtrWrap w{&n};
    int a = w->v;
    (*w).v = 50;
    printf("dg20:%d,%d\n", a, w->v);
    return 0;
}

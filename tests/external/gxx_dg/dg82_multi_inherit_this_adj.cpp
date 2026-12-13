// carve-dg: exec std=c++20 diff=1 expect=dg82:30,70
#include <stdio.h>
struct A { int a = 10; virtual int ga() { return a; } virtual ~A() {} };
struct B { int b = 20; virtual int gb() { return b; } virtual ~B() {} };
struct C : A, B { int c = 40; int ga() override { return a + b; } int gb() override { return a + b + c; } };
int main() {
    C obj;
    A* ap = &obj; B* bp = &obj;
    printf("dg82:%d,%d\n", ap->ga(), bp->gb());
    return 0;
}

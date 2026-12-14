// carve-dg: exec std=c++17 diff=1 expect=dg180:42,1,1
#include <stdio.h>
#include <typeinfo>
struct Base { virtual ~Base() {} virtual int id() const { return 1; } };
struct Der : Base { int v = 42; int id() const override { return 2; } };
struct Other : Base {};
int main() {
    Der d;
    Base* bp = &d;
    Der* dp = dynamic_cast<Der*>(bp);
    Other* op = dynamic_cast<Other*>(bp);
    printf("dg180:%d,%d,%d\n", dp ? dp->v : -1, op == nullptr ? 1 : 0, (typeid(*bp) == typeid(Der)) ? 1 : 0);
    return 0;
}

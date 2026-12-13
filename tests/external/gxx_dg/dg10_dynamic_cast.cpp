// carve-dg: exec std=c++17 diff=1 expect=dg10:77,1,0
#include <stdio.h>
struct Shape {
    virtual ~Shape() {}
    virtual int area() const { return 0; }
};
struct Rect : Shape {
    int a;
    Rect(int v) : a(v) {}
    int area() const override { return a; }
};
struct Circle : Shape {
    int r;
    Circle(int v) : r(v) {}
    int area() const override { return r * r; }
};
int main(void) {
    Rect rect(77);
    Shape* sp = &rect;
    Rect* rp = dynamic_cast<Rect*>(sp);
    Circle* cp = dynamic_cast<Circle*>(sp);
    printf("dg10:%d,%d,%d\n", rp ? rp->area() : -1, rp != nullptr ? 1 : 0, cp != nullptr ? 1 : 0);
    return 0;
}

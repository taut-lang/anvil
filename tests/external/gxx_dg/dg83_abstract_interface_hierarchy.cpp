// carve-dg: exec std=c++20 diff=1 expect=dg83:26
#include <stdio.h>
struct Shape { virtual int area() const = 0; virtual ~Shape() {} };
struct Rect : Shape { int w, h; Rect(int a, int b) : w(a), h(b) {} int area() const override { return w * h; } };
struct Sq : Shape { int s; Sq(int x) : s(x) {} int area() const override { return s * s; } };
int main() {
    Rect r(3, 4); Sq q(4);
    Shape* arr[2] = { &r, &q };
    printf("dg83:%d\n", arr[0]->area() + arr[1]->area() - 2);
    return 0;
}

// carve-dg: exec std=c++17 diff=1 expect=dg19:11,22,33
#include <stdio.h>
struct Vec2 {
    int x;
    int y;
    Vec2 operator+(const Vec2& o) const { return Vec2{x + o.x, y + o.y}; }
    int operator()(int scale) const { return (x + y) * scale; }
};
int main(void) {
    Vec2 a{4, 7}, b{7, 15};
    Vec2 c = a + b;
    printf("dg19:%d,%d,%d\n", c.x, c.y, c(1));
    return 0;
}

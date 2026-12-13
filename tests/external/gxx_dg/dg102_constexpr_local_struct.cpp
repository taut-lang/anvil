// carve-dg: exec std=c++20 diff=1 expect=dg102:35
#include <stdio.h>
struct Vec2 { int x; int y; constexpr int sum() const { return x + y; } };
int main() {
    constexpr Vec2 v{14, 21};
    printf("dg102:%d\n", v.x + v.y);
    return 0;
}

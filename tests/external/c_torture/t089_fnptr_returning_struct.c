#include <stdio.h>
struct Vec2 { int x, y; };
struct Vec5 { int a, b, c, d, e; };
static struct Vec2 make_v2(int k) { struct Vec2 r = { k, k * 2 }; return r; }
static struct Vec5 make_v5(int k) { struct Vec5 r = { k, k + 1, k + 2, k + 3, k + 4 }; return r; }
static struct Vec2 (*get_m2(void))(int) { return make_v2; }
static struct Vec5 (*get_m5(void))(int) { return make_v5; }
int main(void) {
    struct Vec2 v2 = get_m2()(5);
    struct Vec5 v5 = get_m5()(10);
    printf("t89:%d,%d;%d,%d\n", v2.x, v2.y, v5.a, v5.e);
    return 0;
}

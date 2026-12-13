#include <stdio.h>
struct S12 { int a, b, c; };
struct S20 { int a, b, c, d, e; };
struct S32 { long long a, b, c, d; };
static struct S12 f12(struct S12 x) { struct S12 r = { x.a + 1, x.b + 2, x.c + 3 }; return r; }
static struct S20 f20(struct S20 x) { struct S20 r = { x.e, x.d, x.c, x.b, x.a }; return r; }
static struct S32 f32(struct S32 x) { struct S32 r = { x.a + x.b, x.c + x.d, x.a - x.c, x.b - x.d }; return r; }
int main(void) {
    struct S12 r1 = f12((struct S12){ 10, 20, 30 });
    struct S20 r2 = f20((struct S20){ 1, 2, 3, 4, 5 });
    struct S32 r3 = f32((struct S32){ 100, 200, 30, 40 });
    printf("t90:%d,%d,%lld\n", r1.a + r1.b + r1.c, r2.a * 10 + r2.e, r3.a + r3.b + r3.c + r3.d);
    return 0;
}

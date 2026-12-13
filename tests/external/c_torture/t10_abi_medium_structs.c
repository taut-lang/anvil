#include <stdio.h>
struct S9  { unsigned char a[9]; };
struct S12 { int a, b, c; };
struct S16 { long long x, y; };
static struct S9  g9(struct S9 s)  { s.a[8] += s.a[0]; return s; }
static struct S12 g12(struct S12 s){ s.a += s.c; s.b *= 2; return s; }
static struct S16 g16(struct S16 s){ struct S16 r = { s.x + s.y, s.x - s.y }; return r; }
int main(void) {
    struct S9 r9 = g9((struct S9){{5,1,2,3,4,5,6,7,8}});
    struct S12 r12 = g12((struct S12){10, 20, 30});
    struct S16 r16 = g16((struct S16){100, 37});
    printf("t10:%u;%d,%d,%d;%lld,%lld\n", r9.a[8], r12.a, r12.b, r12.c, r16.x, r16.y);
    return (r9.a[8] == 13 && r12.a == 40 && r12.b == 40 && r16.x == 137 && r16.y == 63) ? 0 : 1;
}

#include <stdio.h>
struct D2 { double a, b; };
struct D3 { double a, b, c; };
struct D4 { double a, b, c, d; };
static struct D2 hd2(struct D2 x) { return (struct D2){ x.a + x.b, x.a - x.b }; }
static struct D3 hd3(struct D3 x) { return (struct D3){ x.c, x.b * 2.0, x.a }; }
static struct D4 hd4(struct D4 x) { return (struct D4){ x.a + 1.0, x.b + 2.0, x.c + 3.0, x.d + 4.0 }; }
int main(void) {
    struct D2 r2 = hd2((struct D2){10.5, 3.5});
    struct D3 r3 = hd3((struct D3){1.25, 2.5, 3.75});
    struct D4 r4 = hd4((struct D4){1.0, 2.0, 3.0, 4.0});
    printf("t13:%.2f,%.2f;%.2f,%.2f,%.2f;%.1f,%.1f\n", r2.a, r2.b, r3.a, r3.b, r3.c, r4.a, r4.d);
    return (r2.a == 14.0 && r2.b == 7.0 && r3.a == 3.75 && r3.b == 5.0 && r4.d == 8.0) ? 0 : 1;
}

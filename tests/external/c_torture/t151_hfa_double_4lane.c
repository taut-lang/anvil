#include <stdio.h>
struct D4 { double a, b, c, d; };
static struct D4 scale(struct D4 v, double k) {
    struct D4 r = { v.a * k, v.b * k, v.c * k, v.d * k };
    return r;
}
int main(void) {
    struct D4 x = { 1.25, 2.5, 3.75, 5.0 };
    struct D4 y = scale(x, 2.0);
    printf("t151:%.2f,%.2f,%.2f,%.2f\n", y.a, y.b, y.c, y.d);
    return 0;
}

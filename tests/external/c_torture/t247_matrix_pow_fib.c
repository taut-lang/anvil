#include <stdio.h>
#include <stdint.h>
struct M2 { uint64_t a, b, c, d; };
static struct M2 mmul(struct M2 x, struct M2 y) {
    struct M2 r = { x.a*y.a + x.b*y.c, x.a*y.b + x.b*y.d, x.c*y.a + x.d*y.c, x.c*y.b + x.d*y.d };
    return r;
}
static struct M2 mpow(struct M2 b, int e) {
    struct M2 r = {1, 0, 0, 1};
    while (e > 0) { if (e & 1) r = mmul(r, b); b = mmul(b, b); e >>= 1; }
    return r;
}
int main(void) {
    struct M2 base = {1, 1, 1, 0};
    struct M2 f = mpow(base, 50);
    printf("t247:%llu\n", (unsigned long long)f.b);
    return 0;
}

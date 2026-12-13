#include <stdio.h>
struct F4 { float a, b, c, d; };
struct D3 { double x, y, z; };
static struct F4 add_f4(struct F4 p, struct F4 q) {
    struct F4 r = { p.a + q.a, p.b + q.b, p.c + q.c, p.d + q.d }; return r;
}
static struct D3 scale_d3(struct D3 p, double s) {
    struct D3 r = { p.x * s, p.y * s, p.z * s }; return r;
}
int main(void) {
    struct F4 f = add_f4((struct F4){1.5f, 2.5f, 3.5f, 4.5f}, (struct F4){0.5f, 0.5f, 0.5f, 0.5f});
    struct D3 d = scale_d3((struct D3){1.25, 2.5, 3.75}, 2.0);
    printf("t91:%.1f,%.1f,%.1f,%.1f;%.2f,%.2f,%.2f\n", f.a, f.b, f.c, f.d, d.x, d.y, d.z);
    return 0;
}

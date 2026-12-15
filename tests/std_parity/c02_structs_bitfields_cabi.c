// std-parity: lang=c std=c17 diff=1
#include <stdio.h>
#include <stdint.h>
struct BF {
    signed int a : 5;
    unsigned int b : 5;
    int : 0;
    signed int c : 3;
    unsigned int d : 1;
};
struct PairF { float x, y; };
struct Hfa4 { double a, b, c, d; };
struct Big24 { long long a, b, c; };
struct Odd3 { unsigned char a, b, c; };

struct BF make_bf(int x, unsigned y, int z, unsigned w) {
    struct BF r;
    r.a = x; r.b = y; r.c = z; r.d = w;
    return r;
}
int sum_bf(struct BF v) {
    return v.a * 1000 + (int)v.b * 100 + v.c * 10 + (int)v.d;
}
struct PairF add_pf(struct PairF p, struct PairF q) {
    struct PairF r = { p.x + q.x, p.y + q.y };
    return r;
}
struct Hfa4 scale_hfa(struct Hfa4 h, double s) {
    struct Hfa4 r = { h.a * s, h.b * s, h.c * s, h.d * s };
    return r;
}
struct Big24 add_big(struct Big24 x, struct Big24 y) {
    struct Big24 r = { x.a + y.a, x.b + y.b, x.c + y.c };
    return r;
}
struct Odd3 mix_odd(struct Odd3 o, int k) {
    struct Odd3 r = { (unsigned char)(o.a + k), (unsigned char)(o.b + k), (unsigned char)(o.c + k) };
    return r;
}
int main(void) {
    struct BF x = make_bf(-16, 31u, -4, 1u);
    struct BF y = make_bf(17, 33u, 5, 3u);
    unsigned bf_inc = (x.b += 4u);
    struct PairF pf = add_pf((struct PairF){1.5f, 2.5f}, (struct PairF){3.0f, -0.5f});
    struct Hfa4 h = scale_hfa((struct Hfa4){1.0, 2.0, 3.0, 4.0}, 0.5);
    struct Big24 b = add_big((struct Big24){10, 20, 30}, (struct Big24){1, 2, 3});
    struct Odd3 o = mix_odd((struct Odd3){1, 2, 3}, 10);
    printf("bf:%zu|%d,%u,%d|%u|%.1f,%.1f|%.1f,%.1f,%.1f,%.1f|%lld,%lld,%lld|%u,%u,%u\n",
           sizeof(struct BF), sum_bf(x), x.b, sum_bf(y), bf_inc,
           pf.x, pf.y, h.a, h.b, h.c, h.d, b.a, b.b, b.c, o.a, o.b, o.c);
    return 0;
}

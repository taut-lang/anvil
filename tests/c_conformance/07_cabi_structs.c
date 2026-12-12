// 07_cabi_structs.c — By-value C-ABI struct passing & returning: 8B, 16B reg pair, 24B sret/indirect, HFA
#include <stdio.h>
#include <stdint.h>

struct S8 { int32_t a; int32_t b; };
struct S16 { int64_t x; int64_t y; };
struct S24 { int64_t a; int64_t b; int64_t c; };
struct Vec2 { double x; double y; };

static struct S8 make_s8(struct S8 p, int32_t k) {
    struct S8 r = { p.a + k, p.b * k };
    return r;
}

static struct S16 make_s16(struct S16 p, struct S16 q) {
    struct S16 r = { p.x + q.x, p.y - q.y };
    return r;
}

static struct S24 make_s24(struct S24 v) {
    struct S24 r = { v.a + 1, v.b + 2, v.c + 3 };
    return r;
}

static struct Vec2 add_vec2(struct Vec2 u, struct Vec2 v) {
    struct Vec2 r = { u.x + v.x, u.y + v.y };
    return r;
}

int main(void) {
    struct S8 r8 = make_s8((struct S8){ 5, 7 }, 3);
    struct S16 r16 = make_s16((struct S16){ 100, 50 }, (struct S16){ 23, 8 });
    struct S24 r24 = make_s24((struct S24){ 10, 20, 30 });
    struct Vec2 rv = add_vec2((struct Vec2){ 1.5, 2.25 }, (struct Vec2){ 2.5, 3.75 });
    printf("cabi:%d,%d;%lld,%lld;%lld,%lld,%lld;%.1f,%.1f\n",
        r8.a, r8.b, (long long)r16.x, (long long)r16.y,
        (long long)r24.a, (long long)r24.b, (long long)r24.c, rv.x, rv.y);
    if (r8.a != 8 || r8.b != 21) return 1;
    if (r16.x != 123 || r16.y != 42) return 2;
    if (r24.a != 11 || r24.b != 22 || r24.c != 33) return 3;
    if (rv.x != 4.0 || rv.y != 6.0) return 4;
    return 0;
}

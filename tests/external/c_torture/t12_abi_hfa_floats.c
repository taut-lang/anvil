#include <stdio.h>
struct F2 { float a, b; };
struct F3 { float a, b, c; };
struct F4 { float a, b, c, d; };
static struct F2 hf2(struct F2 x) { return (struct F2){ x.a + 1.0f, x.b * 2.0f }; }
static struct F3 hf3(struct F3 x) { return (struct F3){ x.a + x.c, x.b, x.c * 3.0f }; }
static struct F4 hf4(struct F4 x) { return (struct F4){ x.a, x.b, x.c, x.a + x.b + x.c + x.d }; }
int main(void) {
    struct F2 r2 = hf2((struct F2){1.5f, 2.5f});
    struct F3 r3 = hf3((struct F3){1.0f, 2.0f, 3.0f});
    struct F4 r4 = hf4((struct F4){1.0f, 2.0f, 4.0f, 8.0f});
    printf("t12:%.1f,%.1f;%.1f,%.1f,%.1f;%.1f\n", r2.a, r2.b, r3.a, r3.b, r3.c, r4.d);
    return (r2.a == 2.5f && r2.b == 5.0f && r3.a == 4.0f && r3.c == 9.0f && r4.d == 15.0f) ? 0 : 1;
}

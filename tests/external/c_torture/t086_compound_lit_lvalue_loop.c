#include <stdio.h>
struct Pair { int a, b; };
static int dot(const struct Pair* p, const struct Pair* q) { return p->a * q->a + p->b * q->b; }
int main(void) {
    int s = 0;
    for (int i = 1; i <= 5; i++) {
        struct Pair* p = &(struct Pair){ i, i * 2 };
        p->a += 1;
        s += dot(p, &(struct Pair){ 3, 4 });
    }
    printf("t86:%d\n", s);
    return 0;
}

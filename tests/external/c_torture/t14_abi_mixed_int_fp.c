#include <stdio.h>
struct Mix { int k; double d; };
static struct Mix step(struct Mix m, int delta, double scale) {
    struct Mix r = { m.k + delta, m.d * scale + (double)delta };
    return r;
}
int main(void) {
    struct Mix m = step((struct Mix){5, 2.5}, 3, 4.0);
    printf("t14:%d,%.1f\n", m.k, m.d);
    return (m.k == 8 && m.d == 13.0) ? 0 : 1;
}

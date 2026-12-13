#include <stdio.h>
struct P { int x, y, z; };
static struct P mk(int a, int b, int c) { return (struct P){a, b, c}; }
static int dot(struct P u, struct P v) { return u.x*v.x + u.y*v.y + u.z*v.z; }
int main(void) {
    int r = dot(mk(2, 3, 4), mk(5, 6, 7));
    printf("t16:%d\n", r);
    return (r == 56) ? 0 : 1;
}

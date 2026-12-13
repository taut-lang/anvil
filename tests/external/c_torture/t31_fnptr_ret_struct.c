#include <stdio.h>
struct Pair { int a, b; };
typedef struct Pair (*mk_t)(int);
static struct Pair mk1(int x) { return (struct Pair){ x, x * 2 }; }
static struct Pair mk2(int x) { return (struct Pair){ x + 10, x - 3 }; }
int main(void) {
    mk_t fns[2] = { mk1, mk2 };
    struct Pair p = fns[0](7);
    struct Pair q = fns[1](p.b);
    printf("t31:%d,%d;%d,%d\n", p.a, p.b, q.a, q.b);
    return (p.a == 7 && p.b == 14 && q.a == 24 && q.b == 11) ? 0 : 1;
}

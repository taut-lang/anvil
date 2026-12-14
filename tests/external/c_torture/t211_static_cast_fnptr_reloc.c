#include <stdio.h>
typedef int (*generic_fn)(void *);
struct Entry { const char *name; generic_fn fn; };
static int h1(int *p) { return *p + 10; }
static int h2(int *p) { return *p * 3; }
static struct Entry tbl[2] = {
    { "add", (generic_fn)h1 },
    { "mul", (generic_fn)h2 }
};
int main(void) {
    int v = 7;
    printf("t211:%s=%d,%s=%d\n", tbl[0].name, tbl[0].fn(&v), tbl[1].name, tbl[1].fn(&v));
    return 0;
}

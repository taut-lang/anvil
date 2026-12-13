#include <stdio.h>
typedef int (*GenericFn)(int);
struct MethodDef { const char *name; GenericFn fn; int flags; };
static int inc2(int x) { return x + 2; }
static int mul3(int x) { return x * 3; }
static struct MethodDef tbl[] = {
    { "inc2", (GenericFn)inc2, 1 },
    { "mul3", (GenericFn)mul3, 2 },
    { (const char *)0, (GenericFn)0, 0 }
};
int main(void) {
    int v = 5;
    for (int i = 0; tbl[i].fn; ++i) v = tbl[i].fn(v) + tbl[i].flags;
    printf("t29:%d\n", v);
    return (v == 26) ? 0 : 1;
}

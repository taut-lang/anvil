#include <stdio.h>
typedef int (*unary_fn)(int);
static int inc1(int x) { return x + 1; }
static int dbl(int x) { return x * 2; }
struct Entry { const char* name; unary_fn fn; int arg; };
static struct Entry g_tab[2] = {
    { "inc", (unary_fn)inc1, 10 },
    { "dbl", (unary_fn)dbl, 21 }
};
int main(void) {
    printf("t113:%s=%d,%s=%d\n", g_tab[0].name, g_tab[0].fn(g_tab[0].arg),
           g_tab[1].name, g_tab[1].fn(g_tab[1].arg));
    return 0;
}

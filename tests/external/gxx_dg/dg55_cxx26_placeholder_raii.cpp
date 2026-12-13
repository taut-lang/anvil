// anvil-dg: exec std=c++26 diff=0 expect=dg55:9,21
#include <stdio.h>
static int g_c = 0;
int step(int k) { g_c += k; return g_c; }
struct Tok { int id; int* p; Tok(int i, int* q) : id(i), p(q) {} ~Tok() { *p = *p * 10 + id; } };
int main(void) {
    int log = 0;
    {
        int _ = step(4);
        int _ = step(5);
        Tok _(1, &log);
        Tok _(2, &log);
    }
    printf("dg55:%d,%d\n", g_c, log);
    return 0;
}

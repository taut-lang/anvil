#include <stdio.h>
struct S3 { char a, b, c; };
struct S12 { int a, b, c; };
struct S24 { long long a, b, c; };
static struct S3 mk3(int x) { struct S3 s = { (char)x, (char)(x+1), (char)(x+2) }; return s; }
static struct S12 mk12(int x) { struct S12 s = { x, x*2, x*3 }; return s; }
static struct S24 mk24(long long x) { struct S24 s = { x, x+10, x+20 }; return s; }
int main(void) {
    struct S3 a = mk3(65);
    struct S12 b = mk12(7);
    struct S24 c = mk24(10000000000LL);
    printf("t150:%c%c%c|%d,%d,%d|%lld,%lld,%lld\n",
           a.a, a.b, a.c, b.a, b.b, b.c, c.a, c.b, c.c);
    return 0;
}

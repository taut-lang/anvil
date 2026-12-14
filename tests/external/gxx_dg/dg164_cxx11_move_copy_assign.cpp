// carve-dg: exec std=c++11 diff=1 expect=dg164:42,0,42
#include <stdio.h>
struct Buf {
    int val;
    Buf(int v) : val(v) {}
    Buf(Buf&& o) : val(o.val) { o.val = 0; }
    Buf& operator=(Buf&& o) { val = o.val; o.val = 0; return *this; }
};
int main() {
    Buf a(42);
    Buf b(static_cast<Buf&&>(a));
    Buf c(0);
    c = static_cast<Buf&&>(b);
    printf("dg164:%d,%d,%d\n", c.val, a.val, c.val);
    return 0;
}

// anvil-dg: exec std=c++20 diff=1 expect=dg97:10,20,30
#include <stdio.h>
struct Tri {
    int a, b, c;
    Tri(int x, int y, int z) : a(x), b(y), c(z) {}
    Tri(int x) : Tri(x, x * 2, x * 3) {}
};
int main() {
    Tri t(10);
    printf("dg97:%d,%d,%d\n", t.a, t.b, t.c);
    return 0;
}

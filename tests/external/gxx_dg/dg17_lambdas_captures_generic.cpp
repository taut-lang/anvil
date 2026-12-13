// carve-dg: exec std=c++14 diff=1 expect=dg17:17,25,30
#include <stdio.h>
int main(void) {
    int k = 10;
    auto by_val = [k](int x) { return x + k; };
    auto by_ref = [&k](int x) { k += x; return k; };
    auto gen = [](auto x, auto y) { return x + y; };
    int a = by_val(7);
    int b = by_ref(15);
    int c = gen(12, 18);
    printf("dg17:%d,%d,%d\n", a, b, c);
    return 0;
}

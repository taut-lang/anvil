// carve-dg: exec std=c++20 diff=1 expect=dg165:14,18
#include <stdio.h>
int main() {
    auto twice = []<typename T>(T x) { return x + x; };
    printf("dg165:%d,%d\n", twice(7), twice(9));
    return 0;
}

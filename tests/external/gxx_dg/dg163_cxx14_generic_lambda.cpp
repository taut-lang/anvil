// carve-dg: exec std=c++14 diff=1 expect=dg163:15,5.5
#include <stdio.h>
int main() {
    auto add = [](auto a, auto b) { return a + b; };
    printf("dg163:%d,%.1f\n", add(7, 8), add(2.25, 3.25));
    return 0;
}

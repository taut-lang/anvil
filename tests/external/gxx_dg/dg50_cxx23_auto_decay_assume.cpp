// carve-dg: exec std=c++23 diff=1 expect=dg50:5,88,200
#include <stdio.h>
#include <utility>
int main(void) {
    int x = 5;
    auto y = auto(x);
    y = 88;
    [[assume(x > 0)]];
    int r = (x == 5) ? 200 : (std::unreachable(), 0);
    printf("dg50:%d,%d,%d\n", x, y, r);
    return 0;
}

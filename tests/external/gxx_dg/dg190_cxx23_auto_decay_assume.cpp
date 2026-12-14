// carve-dg: exec std=c++23 diff=1 expect=dg190:7,8,16
#include <stdio.h>
int main() {
    int x = 7;
    auto y = auto(x);
    y += 1;
    [[assume(y > 0)]];
    printf("dg190:%d,%d,%d\n", x, y, y * 2);
    return 0;
}

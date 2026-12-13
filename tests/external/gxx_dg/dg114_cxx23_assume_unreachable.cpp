// anvil-dg: exec std=c++23 diff=1 expect=dg114:30
#include <stdio.h>
#include <utility>
static int sel(int k) {
    [[assume(k >= 0 && k <= 2)]];
    if (k == 0) return 10;
    if (k == 1) return 20;
    if (k == 2) return 30;
    std::unreachable();
}
int main() {
    printf("dg114:%d\n", sel(2));
    return 0;
}

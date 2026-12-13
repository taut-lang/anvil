// carve-dg: exec std=c++20 diff=1 expect=dg103:1,0
#include <stdio.h>
static void safe_fn() noexcept {}
static void may_throw() {}
int main() {
    printf("dg103:%d,%d\n", (int)noexcept(safe_fn()), (int)noexcept(may_throw()));
    return 0;
}

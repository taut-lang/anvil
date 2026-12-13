// carve-dg: exec std=c++20 diff=1 expect=dg42:1,0
#include <stdio.h>
void f_nothrow(void) noexcept {}
void f_maythrow(void) {}
int main(void) {
    printf("dg42:%d,%d\n", (int)noexcept(f_nothrow()), (int)noexcept(f_maythrow()));
    return 0;
}

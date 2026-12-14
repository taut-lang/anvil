// carve-dg: exec std=c++20 diff=0 expect=dg152:1,1,1,1
#include <stdio.h>
int main() {
    int a = __is_same(__remove_cvref(const int&), int) ? 1 : 0;
    int b = __is_same(__remove_pointer(int*), int) ? 1 : 0;
    int c = __is_same(__make_unsigned(int), unsigned int) ? 1 : 0;
    int d = __is_volatile(volatile int) && !__is_volatile(int) ? 1 : 0;
    printf("dg152:%d,%d,%d,%d\n", a, b, c, d);
    return 0;
}
